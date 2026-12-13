"""A differential fuzzer of both provers of data/unflippable_branches.csv (tools/dread/unflippable.py, the first;
tools/dread/branch_ranges.py, the second): random small functions, run concretely on many inputs by an
interpreter of their own (written here from the instruction set's rules, not from either prover), and no outcome
either prover proves impossible may ever be taken.

The review of #1233 found that prover's two false proofs this way; its fuzzer was the reviewer's own, so this is a
smaller one of the same kind. Synthetic code only (instruction words encoded here); no game data.

The functions: integer moves, add and sub, compares (cmp, cmn, tst, subs, adds, ands), and with an immediate,
lsr and ubfx, cset, loads and stores of 1, 4 and 8 bytes, calls out of the function (which write x0-x18, x30, the
flags and memory), cbz, cbnz, tbz, tbnz, b.<cc>, b (forward and back: loops), ret, and Clang's jump table (read by
the real AbiFacts.table_targets from a synthetic image). The interpreter's model is the one both provers state:
an access below the null page ends the run (tools/pcode_emu.py's NULL_PAGE), a callee keeps x19-x29.

Each test run is short (FUNCTIONS functions); for a long run:
    python -m tools.tests.test_unflippable_fuzz 3000 [seed]
"""
import random
import sys
import unittest

from tools.tests import _path  # noqa: F401
from dread import branch_ranges as br
from dread import unflippable as uf

FUNCTIONS = 120          # per test run (seconds); the module's main takes more
INPUTS = 160             # concrete runs per function
STEPS = 400              # instructions per run, at most (a loop runs out: what it took until then still counts)
NULL_PAGE = uf.NULL_PAGE
BASE = 0x7100000000      # asmdiff.BASE: the image's first byte
A = BASE + 0x1000        # each function's address
TABLE = BASE + 0x140000  # its jump table's (more than renaming.NEAR from the function: as rodata is)
COND = ["eq", "ne", "hs", "lo", "mi", "pl", "vs", "vc", "hi", "ls", "ge", "lt", "gt", "le"]
DATA = [0, 1, 2, 3, 4, 5, 7, 8, 9, 15, 16, 255, 256, 0xFFFF, 0x7FFFFFFF, 0x80000000, 0xFFFFFFFE, 0xFFFFFFFF,
        0x100000000, 1 << 63, (1 << 64) - 1, (1 << 64) - 2]
IMMS = [0, 1, 2, 3, 4, 5, 7, 8, 9, 15, 16, 255]
REGS = [0, 1, 2, 19]     # the values tested (x19 is kept across calls)
MEMBASE = 20             # the base register of loads and stores (callee-saved, never written here)


def holds(cond: str, nzcv: int) -> bool:
    n, z, c, v = (nzcv >> 3) & 1, (nzcv >> 2) & 1, (nzcv >> 1) & 1, nzcv & 1
    return {"eq": z, "ne": not z, "hs": c, "lo": not c, "mi": n, "pl": not n, "vs": v, "vc": not v,
            "hi": c and not z, "ls": not (c and not z), "ge": n == v, "lt": n != v, "gt": not z and n == v,
            "le": not (not z and n == v)}[cond]


# --- the functions: specs, their words, and their run ------------------------------------------------------

def encode(spec, here: int, at: dict) -> int:
    """The instruction word of one spec at address `here`; `at` maps a label (spec index) to its address."""
    op = spec[0]
    sf = lambda w: 0x80000000 if w == 64 else 0   # noqa: E731

    def rel(label, bits, scale=4):
        return ((at[label] - here) // scale) & ((1 << bits) - 1)
    if op == "movz":
        _, w, d, imm = spec
        return 0x52800000 | sf(w) | imm << 5 | d
    if op == "movn":
        _, w, d, imm = spec
        return 0x12800000 | sf(w) | imm << 5 | d
    if op == "movr":
        _, w, d, m = spec
        return 0x2A0003E0 | sf(w) | m << 16 | d
    if op in ("add", "sub", "adds", "subs"):
        _, w, d, n, imm = spec
        base = {"add": 0x11000000, "sub": 0x51000000, "adds": 0x31000000, "subs": 0x71000000}[op]
        return base | sf(w) | imm << 10 | n << 5 | d
    if op == "cmpr":
        _, w, n, m = spec
        return 0x6B000000 | sf(w) | m << 16 | n << 5 | 31
    if op in ("and", "ands"):
        _, w, d, n, ones, s = spec
        immr = (w - s) % w
        base = 0x12000000 if op == "and" else 0x72000000
        return base | sf(w) | (1 << 22 if w == 64 else 0) | immr << 16 | (ones - 1) << 10 | n << 5 | d
    if op == "ubfm":   # lsr when last is w - 1, else ubfx
        _, w, d, n, lsb, last = spec
        return 0x53000000 | sf(w) | (1 << 22 if w == 64 else 0) | lsb << 16 | last << 10 | n << 5 | d
    if op == "cset":
        _, w, d, cond = spec
        return 0x1A800400 | sf(w) | 31 << 16 | (COND.index(cond) ^ 1) << 12 | 31 << 5 | d
    if op == "ldr":
        _, size, t, n, off = spec
        base = {1: 0x39400000, 4: 0xB9400000, 8: 0xF9400000}[size]
        return base | (off // size) << 10 | n << 5 | t
    if op == "str":
        _, size, t, n, off = spec
        base = {1: 0x39000000, 4: 0xB9000000, 8: 0xF9000000}[size]
        return base | (off // size) << 10 | n << 5 | t
    if op == "bl":
        return 0x94000000 | ((0x10000 - (here - A)) // 4 & 0x3FFFFFF)   # (a function after this one)
    if op == "b":
        return 0x14000000 | rel(spec[1], 26)
    if op == "bcc":
        return 0x54000000 | rel(spec[2], 19) << 5 | COND.index(spec[1])
    if op in ("cbz", "cbnz"):
        _, w, t, label = spec
        return (0x34000000 if op == "cbz" else 0x35000000) | sf(w) | rel(label, 19) << 5 | t
    if op in ("tbz", "tbnz"):
        _, t, bit, label = spec
        return (0x36000000 if op == "tbz" else 0x37000000) | (bit >> 5) << 31 | (bit & 31) << 19 \
            | rel(label, 14) << 5 | t
    if op == "ret":
        return 0xD65F03C0
    if op == "adrp":
        pages = ((spec[2] & ~0xFFF) - (here & ~0xFFF)) >> 12
        return 0x90000000 | (pages & 3) << 29 | ((pages >> 2) & 0x7FFFF) << 5 | spec[1]
    if op == "addimm64":
        _, d, n, imm = spec
        return 0x91000000 | imm << 10 | n << 5 | d
    if op == "adr":
        off = at[spec[2]] - here
        return 0x10000000 | (off & 3) << 29 | ((off >> 2) & 0x7FFFF) << 5 | spec[1]
    if op == "ldrbx":
        _, t, n, m = spec
        return 0x38606800 | m << 16 | n << 5 | t
    if op == "addlsl2":
        _, d, n, m = spec
        return 0x8B000000 | m << 16 | 2 << 10 | n << 5 | d
    if op == "br":
        return 0xD61F0000 | spec[1] << 5
    raise ValueError(op)


class Fault(Exception):
    pass


def run(specs, at, table: bytes, regs: list, nzcv: int, rnd: random.Random):
    """The outcomes ((branch address, taken)) of one run of the function, by the instruction set's rules."""
    regs = list(regs)
    out = set()
    seed = rnd.getrandbits(32)
    stored: dict[int, int] = {}
    index = {at[k]: k for k in range(len(specs))}
    m64 = (1 << 64) - 1

    def rd(r, w):
        return 0 if r == 31 else regs[r] & ((1 << w) - 1)

    def wr(r, w, v):
        if r != 31:
            regs[r] = v & ((1 << w) - 1)   # (a 32-bit write zeroes the upper half)

    def byte(a):
        if a in stored:
            return stored[a]
        if TABLE <= a < TABLE + len(table):
            return table[a - TABLE]
        return hash((seed, a)) & 0xFF

    def load(a, size):
        if a < NULL_PAGE:
            raise Fault()
        return int.from_bytes(bytes(byte((a + i) & m64) for i in range(size)), "little")

    def flags_sub(a, b, w):
        mask = (1 << w) - 1
        r = (a - b) & mask
        n, z, c = r >> (w - 1), int(r == 0), int(a >= b)
        v = (((a ^ b) & (a ^ r)) >> (w - 1)) & 1
        return r, n << 3 | z << 2 | c << 1 | v

    def flags_add(a, b, w):
        mask = (1 << w) - 1
        r = (a + b) & mask
        n, z, c = r >> (w - 1), int(r == 0), int(a + b > mask)
        v = ((~(a ^ b) & (a ^ r)) >> (w - 1)) & 1
        return r, n << 3 | z << 2 | c << 1 | v

    pc = A
    try:
        for _ in range(STEPS):
            k = index[pc]
            s = specs[k]
            op = s[0]
            nxt = pc + 4
            if op == "movz":
                wr(s[2], s[1], s[3])
            elif op == "movn":
                wr(s[2], s[1], ~s[3])
            elif op == "movr":
                wr(s[2], s[1], rd(s[3], s[1]))
            elif op in ("add", "sub", "adds", "subs"):
                _, w, d, n, imm = s
                a = rd(n, w)
                r, f = flags_add(a, imm, w) if op in ("add", "adds") else flags_sub(a, imm, w)
                if op in ("adds", "subs"):
                    nzcv = f
                wr(d, w, r)
            elif op == "cmpr":
                _, w, n, mm = s
                _, nzcv = flags_sub(rd(n, w), rd(mm, w), w)
            elif op in ("and", "ands"):
                _, w, d, n, ones, sh = s
                r = rd(n, w) & (((1 << ones) - 1) << sh)
                if op == "ands":
                    nzcv = (r >> (w - 1)) << 3 | int(r == 0) << 2
                wr(d, w, r)
            elif op == "ubfm":
                _, w, d, n, lsb, last = s
                wr(d, w, (rd(n, w) >> lsb) & ((1 << (last - lsb + 1)) - 1))
            elif op == "cset":
                wr(s[2], s[1], int(holds(s[3], nzcv)))
            elif op == "ldr":
                _, size, t, n, off = s
                wr(t, 64, load((regs[n] + off) & m64, size))
            elif op == "str":
                _, size, t, n, off = s
                a = (regs[n] + off) & m64
                if a < NULL_PAGE:
                    raise Fault()
                v = regs[t] if t != 31 else 0
                for i in range(size):
                    stored[(a + i) & m64] = (v >> (8 * i)) & 0xFF
            elif op == "bl":
                for r in list(range(19)) + [30]:
                    regs[r] = rnd.choice(DATA) if rnd.random() < 0.7 else rnd.getrandbits(64)
                nzcv = rnd.getrandbits(4)
                seed, stored = rnd.getrandbits(32), {}   # (the callee may write any memory)
            elif op == "b":
                nxt = at[s[1]]
            elif op in ("bcc", "cbz", "cbnz", "tbz", "tbnz"):
                if op == "bcc":
                    taken = holds(s[1], nzcv)
                elif op in ("cbz", "cbnz"):
                    taken = (rd(s[2], s[1]) == 0) == (op == "cbz")
                else:
                    taken = ((regs[s[1]] >> s[2]) & 1 == 0) == (op == "tbz")
                out.add((pc, taken))
                if taken:
                    nxt = at[s[-1]]
            elif op == "ret":
                break
            elif op == "adrp":
                regs[s[1]] = s[2] & ~0xFFF
            elif op == "addimm64":
                regs[s[1]] = (regs[s[2]] + s[3]) & m64
            elif op == "adr":
                regs[s[1]] = at[s[2]]
            elif op == "ldrbx":
                wr(s[1], 32, load((regs[s[2]] + regs[s[3]]) & m64, 1))
            elif op == "addlsl2":
                regs[s[1]] = (regs[s[2]] + (regs[s[3]] << 2)) & m64
            elif op == "br":
                nxt = regs[s[1]]
            pc = nxt
    except Fault:
        pass
    return out


def generate(rnd: random.Random):
    """(specs, table bytes): a random function. Labels are spec indexes; a jump table, when there is one, is a unit
    no branch lands inside."""
    n = rnd.randint(6, 22)
    specs: list = []
    inside: set[int] = set()   # (spec indexes no branch may target: a switch unit's body)
    table = b""
    switch_at = rnd.randrange(n) if rnd.random() < 0.3 else None

    def reg():
        return rnd.choice(REGS)

    def w():
        return rnd.choice((32, 64))
    for i in range(n):
        if i == switch_at:
            cases = rnd.randint(2, 4)
            first = len(specs)
            src = reg()
            # mov w8, w<src>; cmp w8, #cases-1; b.hi <default>; adrp x9; add x9, x9, #lo; adr x10, <base>;
            # ldrb w11, [x9, x8]; add x10, x10, x11, lsl #2; br x10
            specs += [("movr", 32, 8, src), ("subs", 32, 31, 8, cases - 1), ("bcc", "hi", None),
                      ("adrp", 9, TABLE), ("addimm64", 9, 9, TABLE & 0xFFF), ("adr", 10, None),
                      ("ldrbx", 11, 9, 8), ("addlsl2", 10, 10, 11), ("br", 10)]
            inside |= set(range(first + 1, len(specs)))
            specs.append(("switch", first, cases))   # (a marker, resolved below)
            continue
        roll = rnd.random()
        if roll < 0.10:
            specs.append(("movz", w(), reg(), rnd.choice(IMMS)))
        elif roll < 0.13:
            specs.append(("movn", w(), reg(), rnd.choice((0, 1, 0xFFFF, 0x7FFF))))
        elif roll < 0.18:
            specs.append(("movr", w(), reg(), reg()))
        elif roll < 0.24:
            specs.append((rnd.choice(("add", "sub")), w(), reg(), reg(), rnd.choice(IMMS)))
        elif roll < 0.36:
            specs.append((rnd.choice(("subs", "subs", "adds")), w(), rnd.choice((31, 31, reg())), reg(),
                          rnd.choice(IMMS)))
        elif roll < 0.40:
            specs.append(("cmpr", w(), reg(), reg()))
        elif roll < 0.46:
            ww = w()
            ones = rnd.randint(1, 8)
            sh = rnd.choice((0, 0, rnd.randint(0, ww - ones)))
            specs.append((rnd.choice(("and", "ands", "ands")), ww, rnd.choice((31, reg())) if rnd.random() < 0.5
                          else reg(), reg(), ones, sh))
            if specs[-1][0] == "and" and specs[-1][2] == 31:   # (and to the zero register is sp: not this)
                specs[-1] = ("and", ww, reg()) + specs[-1][3:]
        elif roll < 0.50:
            ww = w()
            lsb = rnd.randint(0, ww - 1)
            specs.append(("ubfm", ww, reg(), reg(), lsb, rnd.choice((ww - 1, rnd.randint(lsb, ww - 1)))))
        elif roll < 0.53:
            specs.append(("cset", w(), reg(), rnd.choice(COND)))
        elif roll < 0.58:
            size = rnd.choice((1, 4, 8))
            off = size * rnd.choice((0, 0, 1, 2))
            r = reg()
            specs.append(("ldr", size, r, rnd.choice((MEMBASE, MEMBASE, reg())), off))
            if rnd.random() < 0.5:   # (a field loaded and tested: loaded and tested again later, a store between)
                specs.append(("cbz" if rnd.random() < 0.5 else "cbnz", 64 if size == 8 else 32, r, None))
        elif roll < 0.61:
            size = rnd.choice((4, 8))
            store = ("str", size, rnd.choice((reg(), 31)), MEMBASE, size * rnd.choice((0, 0, 1, 2)))
            if rnd.random() < 0.5:
                specs.append(store)
            else:   # (a field tested, a store that may or may not reach it, the field loaded and tested again)
                lsize, r = rnd.choice((1, 4, 8)), reg()
                load = ("ldr", lsize, r, MEMBASE, lsize * rnd.choice((0, 0, 1, 2)))
                test = ("cbz" if rnd.random() < 0.5 else "cbnz", 64 if lsize == 8 else 32, r, None)
                specs += [load, test, store, load, test]
        elif roll < 0.64:
            specs.append(("bl",))
        elif roll < 0.86:
            kind = rnd.choice(("bcc", "bcc", "cbz", "cbnz", "tbz", "tbnz"))
            if kind == "bcc":
                specs.append(("bcc", rnd.choice(COND), None))
            elif kind in ("cbz", "cbnz"):
                specs.append((kind, w(), reg(), None))
            else:
                specs.append((kind, reg(), rnd.choice((0, 1, 2, 3, 31, 63)), None))
        elif roll < 0.91:
            specs.append(("b", None))
        else:
            specs.append(("ret",))
    specs.append(("ret",))
    specs.append(("ret",))
    # the switch's marker becomes its cases' first block (a ret), the table's base
    out = []
    for s in specs:
        out.append(("ret",) if s[0] == "switch" else s)
    targets_ok = [k for k in range(len(out)) if k not in inside]
    later = lambda k: [t for t in targets_ok if t > k] or [len(out) - 1]   # noqa: E731

    def pick(k):
        # mostly forward; now and then back (a loop)
        return rnd.choice(later(k)) if rnd.random() < 0.85 or k == 0 else rnd.choice([t for t in targets_ok if t <= k])
    base = None
    for k, s in enumerate(specs):
        if s[0] == "switch":
            first, cases = s[1], s[2]
            base = k   # (the marker's place: the first case block)
            out[first + 2] = ("bcc", "hi", pick(first + 2))
            out[first + 5] = ("adr", 10, base)
            choices = [t for t in targets_ok if t >= base]
            entries = [base] + [rnd.choice(choices) for _ in range(cases - 1)]
            rnd.shuffle(entries)
            table = bytes(t - base for t in entries)
        elif s[0] in ("bcc", "cbz", "cbnz", "tbz", "tbnz", "b") and s[-1] is None:
            out[k] = s[:-1] + (pick(k),)
    # Compiled code has no dead code (and the second prover refuses a block its graph does not reach): an
    # instruction nothing reaches after a ret or b becomes reached by turning that ret or b into a conditional
    # branch (to the last ret, or the b's target)
    while True:
        seen = reached(out, table, base)
        dead = [k for k in range(len(out)) if k not in seen and k - 1 in seen and out[k - 1][0] in ("ret", "b")]
        if not dead:
            return out, table
        k = dead[0] - 1
        to = out[k][1] if out[k][0] == "b" else len(out) - 1
        out[k] = ("cbz", 64, reg(), to) if rnd.random() < 0.5 else ("bcc", rnd.choice(COND), to)


def reached(specs, table: bytes, base) -> set[int]:
    """The spec indexes the entry reaches along the function's edges."""
    seen, todo = {0}, [0]
    while todo:
        k = todo.pop()
        s = specs[k]
        op = s[0]
        nxt = [] if op in ("ret", "b", "br") else [k + 1]
        if op in ("b", "bcc", "cbz", "cbnz", "tbz", "tbnz"):
            nxt.append(s[-1])
        if op == "br":
            nxt += [base + e for e in table]
        for t in nxt:
            if t < len(specs) and t not in seen:
                seen.add(t)
                todo.append(t)
    return seen


def assemble(specs):
    at = {k: A + 4 * k for k in range(len(specs))}
    return b"".join(encode(s, at[k], at).to_bytes(4, "little") for k, s in enumerate(specs)), at


class _Image:
    def __init__(self, table: bytes):
        self.data = bytes(TABLE - BASE) + table


class _Orig:
    def __init__(self, table: bytes):
        self.img = _Image(table)


def table_reader(table: bytes):
    """The real AbiFacts.table_targets (strict) over a synthetic image holding the table."""
    import abi_facts
    af = abi_facts.AbiFacts(_Orig(table), rows={})
    return lambda ins, i: af.table_targets(ins, i, strict=True)


def inputs(rnd: random.Random):
    regs = []
    for r in range(31):
        x = rnd.random()
        if r == MEMBASE:
            v = rnd.choice((0, 8, 0x200000 + 8 * rnd.randrange(64))) if x < 0.1 else 0x200000 + 8 * rnd.randrange(64)
        elif x < 0.6:
            v = rnd.choice(DATA)
        elif x < 0.8:
            v = (rnd.choice(DATA) + rnd.choice((-1, 1))) & ((1 << 64) - 1)
        else:
            v = rnd.getrandbits(rnd.choice((8, 32, 64)))
        regs.append(v)
    return regs, rnd.getrandbits(4)


def fuzz(functions: int, seed: int) -> dict:
    """Generate and check `functions` functions; the counts, and every violation found (a proved outcome taken)."""
    rnd = random.Random(seed)
    stats = {"functions": 0, "first proofs": 0, "second proofs": 0, "first refused": 0, "second refused": 0,
             "switches": 0, "violations": []}
    for _ in range(functions):
        specs, table = generate(rnd)
        code, at = assemble(specs)
        tables = table_reader(table)
        stats["functions"] += 1
        stats["switches"] += bool(table)
        proved = {}
        try:
            g = uf._graph(code, A)
            for k, op in enumerate(g.ops):
                if op.kind != "cbranch":
                    continue
                for taken in (True, False):
                    try:
                        uf.prove(code, A, A + 4 * k, taken)
                        proved[(A + 4 * k, taken)] = "first"
                        stats["first proofs"] += 1
                    except uf.Refused:
                        pass
        except uf.Refused:
            stats["first refused"] += 1
        try:
            for b, word in br.analyse(code, A, tables).decided.items():
                proved.setdefault((b, word == "taken"), "second")
                if proved[(b, word == "taken")] == "first":
                    proved[(b, word == "taken")] = "both"
                stats["second proofs"] += 1
        except br.Refused:
            stats["second refused"] += 1
        if not proved:
            continue
        for _ in range(INPUTS):
            regs, nzcv = inputs(rnd)
            for outcome in run(specs, at, table, regs, nzcv, rnd) & proved.keys():
                stats["violations"].append((specs, outcome, proved[outcome], regs, nzcv))
    return stats


class Encodings(unittest.TestCase):
    """The words encode() writes are the instructions meant (capstone reads them back)."""

    def test_encodings(self):
        import capstone
        cs = capstone.Cs(capstone.CS_ARCH_ARM64, capstone.CS_MODE_ARM)
        rnd = random.Random(7)
        want = {"movz": "mov", "movn": ("mov", "movn"), "movr": "mov", "add": ("add", "mov"), "sub": "sub",
                "adds": ("adds", "cmn"), "subs": ("subs", "cmp"), "cmpr": "cmp", "and": "and",
                "ands": ("ands", "tst"), "ubfm": ("lsr", "ubfx"), "cset": "cset", "ldr": ("ldr", "ldrb"),
                "str": "str", "bl": "bl", "b": "b", "bcc": "b.", "cbz": "cbz", "cbnz": "cbnz", "tbz": "tbz",
                "tbnz": "tbnz", "ret": "ret", "adrp": "adrp", "addimm64": "add", "adr": "adr", "ldrbx": "ldrb",
                "addlsl2": "add", "br": "br"}
        seen = set()
        for _ in range(60):
            specs, _ = generate(rnd)
            code, at = assemble(specs)
            got = list(cs.disasm(code, A))
            self.assertEqual(len(got), len(specs))
            for s, i in zip(specs, got):
                names = want[s[0]] if isinstance(want[s[0]], tuple) else (want[s[0]],)
                self.assertTrue(any(i.mnemonic == n or n.endswith(".") and i.mnemonic.startswith(n) for n in names),
                                (s, i.mnemonic, i.op_str))
                if s[0] == "bcc":
                    self.assertEqual(i.mnemonic, "b." + s[1])
                seen.add(s[0])
        self.assertGreater(len(seen), 20)


class Fuzz(unittest.TestCase):
    def test_no_proved_outcome_is_ever_taken(self):
        stats = fuzz(FUNCTIONS, 20261213)
        self.assertEqual(stats["violations"][:1], [])
        # (the fuzzer reaches both provers' proofs, and the jump-table path)
        self.assertGreater(stats["first proofs"], 10)
        self.assertGreater(stats["second proofs"], 10)
        self.assertGreater(stats["switches"], 10)


if __name__ == "__main__":
    n = int(sys.argv[1]) if len(sys.argv) > 1 else 1000
    s = int(sys.argv[2]) if len(sys.argv) > 2 else 1
    got = fuzz(n, s)
    for v in got["violations"][:5]:
        print("VIOLATION", v[1], v[2])
        for k, spec in enumerate(v[0]):
            print(f"  {4 * k:#x} {spec}")
    print({k: (len(v) if k == "violations" else v) for k, v in got.items()})
    sys.exit(1 if got["violations"] else 0)
