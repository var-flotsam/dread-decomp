"""A differential fuzzer of both provers of data/unflippable_branches.csv (tools/dread/unflippable.py, the first;
tools/dread/branch_ranges.py, the second): random small functions, run concretely on many inputs by an
interpreter of their own (written here from the instruction set's rules, not from either prover), and no outcome
either prover proves impossible may ever be taken.

The review of #1233 found that prover's two false proofs this way; its fuzzer was the reviewer's own, so this is a
smaller one of the same kind, extended after the review of #1235 (its reviewer's added instructions and refusal
shapes). Synthetic code only (instruction words encoded here); no game data.

The functions: integer moves, add and sub, compares (cmp, cmn, tst, subs, adds, ands; with an immediate, a
register, or a shifted register), ccmp, and with an immediate, lsr, ubfx and uxtb, cset, csetm and csel, loads and
stores of 1, 2, 4 and 8 bytes, ldp of w registers and post-index loads, calls out of the function (bl and blr,
which write x0-x18, x30, the flags and memory), cbz, cbnz, tbz, tbnz, b.<cc>, b (forward and back: loops), ret,
and Clang's jump tables, up to two in one function (read by the real AbiFacts.table_targets from a synthetic
image). The interpreter's model is the one both provers state: an access below the null page ends the run
(tools/pcode_emu.py's NULL_PAGE), a callee keeps x19-x29.

Some functions are made to be refused (MODES): a block nothing reaches; a reference into the body (a call into
it, a br whose target an adr outside the body and an add put inside it, a case block reached only through its
table passing an address in the body to a callee: the review of #1235's two findings); and some are analysed with
too few passes to settle. The second prover must refuse each of the first kinds, the first prover the references.
The mode "pad" adds a block nothing reaches that jumps back into the function (a landing pad), mostly into a
loop, and half the runs of such a function start there, with any registers: what holds only on the way in from
the entry must not be proved.

Some functions hold a loop made to carry a fact (LOOPS): a test of a register before the loop, a body that may
write the register, store over the field it was loaded from, call out or compare (or none of these), and a test
of the same register (or a bare b.<cc> reading the compare's flags) inside or after the loop; the first prover's
loop summary (its argument names `loop`) proves those the old paths cannot.

Some functions have a known callee (KNOWN): the target of their `bl` is a small function of its own (callee():
a test of an argument, then returns of a constant, a masked or narrow value, a cset, the argument itself, or a
tail call out), given to the first prover as that callee's code, and the interpreter runs it at every `bl` (its
own calls, `blr`, and a tail call give made-up values, as any unknown callee's). Such a function tests x0 after
its calls more often (RESULTS). Without one, a `bl` is an unknown callee as before.

Some functions spill (SPILLS): a frame allocated on sp, a register tested, stored to a slot (str or stp), one or two
calls, the slot loaded back (ldr or ldp) and tested again; and now and then what breaks it: the slot's address
passed to the call or stored away (the frame escapes), the function's own store over the slot, or sp moved above
the slot around the call. The interpreter's callee rewrites the stack below its sp, and all of the frame once an
address in it was passed to a call or stored (a value in the stack's range), the rest as before.

Each test run is short (FUNCTIONS functions); for a long run:
    python -m tools.tests.test_unflippable_fuzz 3000 [seed]
"""
import random
import sys
import unittest

from tools.tests import _path  # noqa: F401
from tools.tests._whole_tree import whole_tree
from dread import branch_ranges as br
from dread import unflippable as uf

FUNCTIONS = 150          # per test run (seconds); the module's main takes more
INPUTS = 160             # concrete runs per function
STEPS = 400              # instructions per run, at most (a loop runs out: what it took until then still counts)
NULL_PAGE = uf.NULL_PAGE
BASE = 0x7100000000      # asmdiff.BASE: the image's first byte
A = BASE + 0x1000        # each function's address
TABLE = BASE + 0x140000  # its jump tables' (more than renaming.NEAR from the function: as rodata is), 0x100 apart
CALLEE = A + 0x10000     # where every `bl` goes (encode): a known callee's address
KNOWN = 0.5              # the share of functions whose callee is known (callee())
RESULTS = 0.12           # in those, the share of items that are a call and a test of what it returned
STACK_LO = 0x7F00000000  # the interpreter's stack (callees rewrite it as the module's docstring says)
STACK_TOP = 0x7F80000000
SP0 = 0x7F40000000       # sp on entry
SPILLS = 0.05            # the share of a function's items that are a spill (spill())
COND = ["eq", "ne", "hs", "lo", "mi", "pl", "vs", "vc", "hi", "ls", "ge", "lt", "gt", "le"]
DATA = [0, 1, 2, 3, 4, 5, 7, 8, 9, 15, 16, 255, 256, 0xFFFF, 0x7FFFFFFF, 0x80000000, 0xFFFFFFFE, 0xFFFFFFFF,
        0x100000000, 1 << 63, (1 << 64) - 1, (1 << 64) - 2]
IMMS = [0, 1, 2, 3, 4, 5, 7, 8, 9, 15, 16, 255]
REGS = [0, 1, 2, 19]     # the values tested (x19 is kept across calls)
MEMBASE = 20             # the base register of loads and stores (callee-saved, never written here)
MODES = ["plain"] * 14 + ["dead", "bl_in", "br_adr", "case_pass", "pad", "pad"]
SHORT = 0.08             # the share of functions the second prover analyses with too few passes to settle
LOOPS = 0.06             # the share of a function's items that are a loop testing again what it tested before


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
    if op == "cmpr":     # cmp n, m, lsl #sh
        _, w, n, m, sh = spec
        return 0x6B000000 | sf(w) | m << 16 | sh << 10 | n << 5 | 31
    if op == "tstr":     # tst n, m, lsl #sh
        _, w, n, m, sh = spec
        return 0x6A000000 | sf(w) | m << 16 | sh << 10 | n << 5 | 31
    if op == "ccmp":     # ccmp n, #imm5, #nzcv, cond
        _, w, n, imm5, nz, cond = spec
        return 0x7A400800 | sf(w) | imm5 << 16 | COND.index(cond) << 12 | n << 5 | nz
    if op in ("and", "ands"):
        _, w, d, n, ones, s = spec
        immr = (w - s) % w
        base = 0x12000000 if op == "and" else 0x72000000
        return base | sf(w) | (1 << 22 if w == 64 else 0) | immr << 16 | (ones - 1) << 10 | n << 5 | d
    if op == "ubfm":   # lsr when last is w - 1, else ubfx
        _, w, d, n, lsb, last = spec
        return 0x53000000 | sf(w) | (1 << 22 if w == 64 else 0) | lsb << 16 | last << 10 | n << 5 | d
    if op == "uxtb":
        _, d, n = spec
        return 0x53001C00 | n << 5 | d
    if op == "cset":
        _, w, d, cond = spec
        return 0x1A800400 | sf(w) | 31 << 16 | (COND.index(cond) ^ 1) << 12 | 31 << 5 | d
    if op == "csetm":
        _, w, d, cond = spec
        return 0x5A800000 | sf(w) | 31 << 16 | (COND.index(cond) ^ 1) << 12 | 31 << 5 | d
    if op == "csel":
        _, w, d, n, m, cond = spec
        return 0x1A800000 | sf(w) | m << 16 | COND.index(cond) << 12 | n << 5 | d
    if op == "ldr":
        _, size, t, n, off = spec
        base = {1: 0x39400000, 2: 0x79400000, 4: 0xB9400000, 8: 0xF9400000}[size]
        return base | (off // size) << 10 | n << 5 | t
    if op == "str":
        _, size, t, n, off = spec
        base = {1: 0x39000000, 4: 0xB9000000, 8: 0xF9000000}[size]
        return base | (off // size) << 10 | n << 5 | t
    if op == "subsp":    # sub sp, sp, #n
        return 0xD1000000 | spec[1] << 10 | 31 << 5 | 31
    if op == "addspsp":  # add sp, sp, #n
        return 0x91000000 | spec[1] << 10 | 31 << 5 | 31
    if op == "addsp":    # add d, sp, #off
        _, d, off = spec
        return 0x91000000 | off << 10 | 31 << 5 | d
    if op in ("stpx", "ldpx"):   # stp/ldp t1, t2, [n, #off] (x registers)
        _, t1, t2, n, off = spec
        return (0xA9000000 if op == "stpx" else 0xA9400000) | ((off // 8) & 0x7F) << 15 | t2 << 10 | n << 5 | t1
    if op == "ldpw":
        _, t1, t2, n, off = spec
        return 0x29400000 | (off // 4) << 15 | t2 << 10 | n << 5 | t1
    if op == "ldrpost":  # ldr t, [n], #imm
        _, t, n, imm = spec
        return 0xF8400400 | (imm & 0x1FF) << 12 | n << 5 | t
    if op == "bl":
        return 0x94000000 | ((0x10000 - (here - A)) // 4 & 0x3FFFFFF)   # (a function after this one)
    if op == "blr":
        return 0xD63F0000 | 16 << 5
    if op == "btail":    # b <a function far away>: a tail call
        return 0x14000000 | (0x20000 // 4)
    if op == "blin":     # a call into the function's own body
        return 0x94000000 | rel(spec[1], 26)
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
    if op == "adrabs":   # adr d, <an address outside the body>
        off = spec[2] - here
        return 0x10000000 | (off & 3) << 29 | ((off >> 2) & 0x7FFFF) << 5 | spec[1]
    if op == "addlab":   # add d, n, #(label - origin): an address formed outside the body moved into it
        _, d, n, label, origin = spec
        return 0x91000000 | (at[label] - origin) << 10 | n << 5 | d
    if op == "ldrbx":
        _, t, n, m = spec
        return 0x38606800 | m << 16 | n << 5 | t
    if op == "addlsl2":
        _, d, n, m = spec
        return 0x8B000000 | m << 16 | 2 << 10 | n << 5 | d
    if op in ("br", "brreg"):
        return 0xD61F0000 | spec[1] << 5
    raise ValueError(op)


class Fault(Exception):
    pass


def run(specs, at, table: bytes, regs: list, nzcv: int, rnd: random.Random, callee=None, final=None,
        start: int = 0):
    """The outcomes ((branch address, taken)) of one run of the function, by the instruction set's rules. `callee`:
    (its specs, their addresses), run at every `bl`; `final`: where the registers go when the function returns
    (a callee's run: left empty when it never does); `start`: the spec it starts at (a landing pad)."""
    regs = list(regs) + [SP0]   # (regs[31]: sp, as a base register; as a data register 31 is the zero register)
    out = set()
    seed = rnd.getrandbits(32)
    stored: dict[int, int] = {}
    frame: dict[int, int] = {}   # (bytes stored in the stack's range)
    fseed = rnd.getrandbits(32)
    escaped = False              # (an address in the stack passed to a call or stored)
    index = {at[k]: k for k in range(len(specs))}
    stack: list[int] = []
    m64 = (1 << 64) - 1

    def rd(r, w):
        return 0 if r == 31 else regs[r] & ((1 << w) - 1)

    def wr(r, w, v):
        if r != 31:
            regs[r] = v & ((1 << w) - 1)   # (a 32-bit write zeroes the upper half)

    def on_stack(v):
        return STACK_LO <= v < STACK_TOP

    def byte(a):
        if on_stack(a):   # (a word the stack holds unwritten, or a callee left: one of DATA, so often 0 or 1)
            return frame[a] if a in frame else (DATA[hash((fseed, a >> 3)) % len(DATA)] >> (8 * (a & 7))) & 0xFF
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

    def put(a, size, v):
        nonlocal escaped
        if a < NULL_PAGE:
            raise Fault()
        if size == 8 and on_stack(v):
            escaped = True
        for i in range(size):
            b = (a + i) & m64
            (frame if on_stack(b) else stored)[b] = (v >> (8 * i)) & 0xFF

    def call(known=False):
        nonlocal nzcv, seed, stored, frame, fseed, escaped
        escaped = escaped or any(on_stack(regs[r]) for r in range(9))
        frame = {} if escaped else {a: v for a, v in frame.items() if a >= regs[31]}
        fseed = rnd.getrandbits(32)
        x0 = None
        if known and callee is not None:   # (the known callee runs; what it returns is its own)
            got: list = []
            run(callee[0], callee[1], table, regs[:31], nzcv, rnd, None, got)
            if not got:
                raise Fault()   # (it never returned: the run ends there)
            x0 = got[0][0]
        for r in list(range(19)) + [30]:
            regs[r] = rnd.choice(DATA) if rnd.random() < 0.7 else rnd.getrandbits(64)
        if x0 is not None:
            regs[0] = x0
        nzcv = rnd.getrandbits(4)
        seed, stored = rnd.getrandbits(32), {}   # (the callee may write any memory)

    pc = at[start]
    try:
        for _ in range(STEPS):
            if pc not in index:
                break   # (a br out of the function: a tail call)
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
                _, w, n, mm, sh = s
                _, nzcv = flags_sub(rd(n, w), (rd(mm, w) << sh) & ((1 << w) - 1), w)
            elif op == "tstr":
                _, w, n, mm, sh = s
                r = rd(n, w) & ((rd(mm, w) << sh) & ((1 << w) - 1))
                nzcv = (r >> (w - 1)) << 3 | int(r == 0) << 2
            elif op == "ccmp":
                _, w, n, imm5, nz, cond = s
                nzcv = flags_sub(rd(n, w), imm5, w)[1] if holds(cond, nzcv) else nz
            elif op in ("and", "ands"):
                _, w, d, n, ones, sh = s
                r = rd(n, w) & (((1 << ones) - 1) << sh)
                if op == "ands":
                    nzcv = (r >> (w - 1)) << 3 | int(r == 0) << 2
                wr(d, w, r)
            elif op == "ubfm":
                _, w, d, n, lsb, last = s
                wr(d, w, (rd(n, w) >> lsb) & ((1 << (last - lsb + 1)) - 1))
            elif op == "uxtb":
                wr(s[1], 32, rd(s[2], 32) & 0xFF)
            elif op == "cset":
                wr(s[2], s[1], int(holds(s[3], nzcv)))
            elif op == "csetm":
                wr(s[2], s[1], -1 if holds(s[3], nzcv) else 0)
            elif op == "csel":
                _, w, d, n, mm, cond = s
                wr(d, w, rd(n, w) if holds(cond, nzcv) else rd(mm, w))
            elif op == "ldr":
                _, size, t, n, off = s
                wr(t, 64, load((regs[n] + off) & m64, size))
            elif op == "ldpw":
                _, t1, t2, n, off = s
                a = (regs[n] + off) & m64
                v1, v2 = load(a, 4), load((a + 4) & m64, 4)
                wr(t1, 32, v1)
                wr(t2, 32, v2)
            elif op == "ldrpost":
                _, t, n, imm = s
                v = load(regs[n], 8)
                regs[n] = (regs[n] + imm) & m64
                wr(t, 64, v)
            elif op == "str":
                _, size, t, n, off = s
                put((regs[n] + off) & m64, size, rd(t, 64))
            elif op == "stpx":
                _, t1, t2, n, off = s
                a = (regs[n] + off) & m64
                put(a, 8, rd(t1, 64))
                put((a + 8) & m64, 8, rd(t2, 64))
            elif op == "ldpx":
                _, t1, t2, n, off = s
                a = (regs[n] + off) & m64
                v1, v2 = load(a, 8), load((a + 8) & m64, 8)
                wr(t1, 64, v1)
                wr(t2, 64, v2)
            elif op == "subsp":
                regs[31] = (regs[31] - s[1]) & m64
            elif op == "addspsp":
                regs[31] = (regs[31] + s[1]) & m64
            elif op == "addsp":
                regs[s[1]] = (regs[31] + s[2]) & m64
            elif op in ("bl", "blr"):
                call(op == "bl")
            elif op == "btail":   # (a tail call: what the other function returns, made up)
                if final is not None:
                    regs[0] = rnd.choice(DATA) if rnd.random() < 0.7 else rnd.getrandbits(64)
                    final.append(list(regs))
                break
            elif op == "blin":
                regs[30] = nxt
                stack.append(nxt)
                nxt = at[s[1]]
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
                if not stack:
                    if final is not None:
                        final.append(list(regs))
                    break
                nxt = stack.pop()
            elif op == "adrp":
                regs[s[1]] = s[2] & ~0xFFF
            elif op == "addimm64":
                regs[s[1]] = (regs[s[2]] + s[3]) & m64
            elif op == "adr":
                regs[s[1]] = at[s[2]]
            elif op == "adrabs":
                regs[s[1]] = s[2]
            elif op == "addlab":
                regs[s[1]] = (regs[s[2]] + at[s[3]] - s[4]) & m64
            elif op == "ldrbx":
                wr(s[1], 32, load((regs[s[2]] + regs[s[3]]) & m64, 1))
            elif op == "addlsl2":
                regs[s[1]] = (regs[s[2]] + (regs[s[3]] << 2)) & m64
            elif op in ("br", "brreg"):
                nxt = regs[s[1]]
            pc = nxt
    except Fault:
        pass
    return out


def callee(rnd: random.Random) -> list:
    """A small known callee: a test of an argument (x1 or x2), then on each way a return of some value in x0, or
    now and then a tail call. Its calls are `blr` (a `bl` would call itself: encode)."""
    def value():
        k = rnd.randrange(9)
        if k == 0:
            return [("movz", rnd.choice((32, 64)), 0, rnd.choice(IMMS))]
        if k == 1:
            return [("movn", 64, 0, rnd.choice((0, 1, 0xFFFF)))]
        if k == 2:
            return [("and", 32, 0, rnd.choice((0, 1, 2)), rnd.randint(1, 4), 0)]
        if k == 3:
            return [("subs", 32, 31, 1, rnd.choice(IMMS)), ("cset", rnd.choice((32, 64)), 0, rnd.choice(COND))]
        if k == 4:
            return [("ldr", 1, 0, MEMBASE, rnd.randrange(8))]
        if k == 5:
            return [("movr", 32, 0, rnd.choice((1, 2)))]
        if k == 6:
            return [("ubfm", 64, 0, rnd.choice((1, 2)), rnd.choice((32, 48, 60)), 63)]
        if k == 7:
            return []   # (x0 as it came)
        return [("blr",)]   # (what another callee returned)

    def tail():
        return [("btail",)] if rnd.random() < 0.15 else [("ret",)]
    kind = rnd.choice(("cbz", "cbnz", "tbz", "cmp"))
    r = rnd.choice((1, 2))
    a = value() + tail()
    b = (a[:-1] if rnd.random() < 0.4 else value()) + tail()   # (now and then the same value both ways)
    if rnd.random() < 0.3:
        b = [("movz", 64, 3, 1)] + b   # (something before it)
    test = {"cbz": [("cbz", 64, r, None)], "cbnz": [("cbnz", 32, r, None)],
            "tbz": [("tbz", r, rnd.choice((0, 5)), None)],
            "cmp": [("subs", 64, 31, r, rnd.choice(IMMS)), ("bcc", rnd.choice(COND), None)]}[kind]
    out = test + a + b
    to = len(test) + len(a)
    return [x[:-1] + (to,) if x[-1] is None else x for x in out]


def loop(rnd: random.Random, at: int) -> list:
    """A loop whose body tests again what was tested before it (a loop-carried fact, the first prover's loop
    summary): a test of r (or a compare and a b.<cc>); the header; a body; the same test again (or a b.<cc> on the
    flags still left from before the loop); more body; a branch back to the header (`subs` and b.<cc>, or `sub` and
    cbnz, which leaves the flags). Half the time the body after the test holds one thing that keeps the fact from
    carrying (a call, a store over r's field, a write of r, a flag setter), so that the summary must forget it.
    `at`: the index of its first spec."""
    r = rnd.choice(REGS)
    w = rnd.choice((32, 64))
    kind = rnd.choice(("cbz", "cbnz", "tbz", "tbnz", "cmp", "cmp"))
    bit = rnd.choice((0, 1, 3, 31))
    field = rnd.random() < 0.5   # (r loaded from memory before the loop and in it: a field the loop may store)
    off = 8 * rnd.randrange(3)
    others = [x for x in REGS if x != r]
    carried = kind == "cmp" and rnd.random() < 0.5   # (the second test reads the flags from before the loop)

    def test(again: bool):
        if kind in ("cbz", "cbnz"):
            return [(kind, w, r, None)]
        if kind in ("tbz", "tbnz"):
            return [(kind, r, bit, None)]
        if again and carried:
            return [("bcc", rnd.choice(COND), None)]
        return [("subs", w, 31, r, rnd.choice(IMMS)), ("bcc", rnd.choice(COND), None)]

    def body(breaker: bool):
        out = []
        for _ in range(rnd.randint(0, 2)):
            k = rnd.randrange(6)
            o = rnd.choice(others)
            if k == 0 and not carried:
                out.append(("bl",))
            elif k == 1:
                out.append(("str", rnd.choice((4, 8)), rnd.choice(others + [31]), MEMBASE, 8 * rnd.randrange(3)))
            elif k == 2:
                out.append(("ldr", 8, o, MEMBASE, 8 * rnd.randrange(3)))
            elif k == 3:
                out.append(("movz", w, o, rnd.choice(IMMS)))
            elif k == 4:
                out.append(("cbz", 64, o, None))   # (a way inside the body)
            elif not carried:
                out.append(("cmpr", 64, o, rnd.choice(others), 0))
        if breaker:
            k = rnd.choice(("call", "store", "write", "flags"))
            if k == "call":
                out.append(("bl",))
            elif k == "store":
                out.append(("str", 8 if w == 64 else 4, rnd.choice((31, rnd.choice(others))), MEMBASE, off))
            elif k == "write":
                out.append(("add", w, r, r, rnd.choice(IMMS[1:])))
            else:
                out.append(("cmpr", 64, rnd.choice(others), rnd.choice(others), 0))
            rnd.shuffle(out)
        return out
    load = [("ldr", 8 if w == 64 else 4, r, MEMBASE, off)] if field else []
    out = list(load) + test(False)
    header = at + len(out)
    out += body(False) + (load if not carried else []) + test(True) + body(rnd.random() < 0.5)
    counter = rnd.choice(others)
    if carried or rnd.random() < 0.5:
        out += [("sub", 64, counter, counter, 1), ("cbnz", 64, counter, header)]
    else:
        out += [("subs", 64, counter, counter, 1), ("bcc", rnd.choice(("ne", "hi", "ge")), header)]
    return out


def generate(rnd: random.Random, mode: str = "plain", results: float = 0.0):
    """(specs, table bytes): a random function of the mode (MODES). Labels are spec indexes; a jump table is a unit
    no branch lands inside but its first instruction."""
    n = rnd.randint(6, 22)
    specs: list = []
    inside: set[int] = set()   # (spec indexes no branch may target: a switch unit's body)
    switches: list = []        # (index of its b.hi, of its adr, of its br, its cases, its case base, its table)
    table = bytearray()
    want = rnd.randint(1, 2) if mode == "case_pass" else (rnd.choice((1, 1, 2)) if rnd.random() < 0.3 else 0)
    at_switch = set(rnd.sample(range(n), min(want, n)))
    special = rnd.randrange(n)  # (where a reference into the body goes; in the mode "pad", a loop)
    looped: list[int] = []      # (the spec indexes of the loops: where a pad mostly jumps)
    spilled: list[int] = []     # (where each spill starts: where a pad that passes the frame to a call jumps)
    pad_spill = mode == "pad" and rnd.random() < 0.5   # (the pad's kind: into a spill, or into a loop)

    def reg():
        return rnd.choice(REGS)

    def w():
        return rnd.choice((32, 64))

    def test():
        kind = rnd.choice(("bcc", "bcc", "cbz", "cbnz", "tbz", "tbnz"))
        if kind == "bcc":
            return ("bcc", rnd.choice(COND), None)
        if kind in ("cbz", "cbnz"):
            return (kind, w(), reg(), None)
        return (kind, reg(), rnd.choice((0, 1, 2, 3, 31, 63)), None)
    for i in range(n):
        if mode == "bl_in" and i == special:
            specs.append(("blin", None))
        if mode == "br_adr" and i == special:
            # adr x16, <8 bytes before the body>; add x16, x16, #(into the body); ...; br x16 (later)
            # (ten more instructions before the br: an adr within ten of a br makes it a jump table's to
            # AbiFacts.jump_table, which then refuses for its unread table instead)
            # (cbz x<r> over the br, so what follows it is reached: only the br's target can refuse it)
            specs += [("adrabs", 16, A - 8), ("addlab", 16, 16, None, A - 8)] + [("movz", 32, 3, 0)] * 10
            specs += [("cbz", 64, reg(), len(specs) + 2), ("brreg", 16)]
        if i in at_switch:
            j = len(switches)
            cases = rnd.randint(2, 4)
            first = len(specs)
            src = reg()
            address = TABLE + 0x100 * j
            # mov w8, w<src>; cmp w8, #cases-1; b.hi <default>; adrp x9; add x9, x9, #lo; adr x10, <base>;
            # ldrb w11, [x9, x8]; add x10, x10, x11, lsl #2; br x10; <the first case block>
            specs += [("movr", 32, 8, src), ("subs", 32, 31, 8, cases - 1), ("bcc", "hi", None),
                      ("adrp", 9, address), ("addimm64", 9, 9, address & 0xFFF), ("adr", 10, None),
                      ("ldrbx", 11, 9, 8), ("addlsl2", 10, 10, 11), ("br", 10, None)]
            inside |= set(range(first + 1, len(specs)))
            base = len(specs)
            if mode == "case_pass" and j == 0:
                # (reached only through the table: forms an address in the body and passes it to a callee)
                specs += [("adrabs", 0, A - 8), ("addlab", 0, 0, base, A - 8), ("bl",)]
            specs.append(("ret",))
            switches.append((first + 2, first + 5, first + 8, cases, base, address))
            continue
        if rnd.random() < results:   # (a call, and a test of what it returned)
            specs.append(("bl",))
            kind = rnd.choice(("cbz", "cbnz", "tbz", "cmp"))
            if kind == "cmp":
                specs += [("subs", rnd.choice((32, 64)), 31, 0, rnd.choice(IMMS)), ("bcc", rnd.choice(COND), None)]
            elif kind == "tbz":
                specs.append((rnd.choice(("tbz", "tbnz")), 0, rnd.choice((0, 1, 5, 31, 32, 40, 63)), None))
            else:
                specs.append((kind, rnd.choice((32, 64)), 0, None))
            continue
        if rnd.random() < LOOPS or mode == "pad" and i == special and not looped and not pad_spill:
            first = len(specs)
            specs += loop(rnd, first)
            looped += range(first, len(specs))
            continue
        if rnd.random() < SPILLS or pad_spill and i == special and not spilled:
            spilled.append(len(specs))
            specs += spill(rnd)
            continue
        roll = rnd.random()
        if roll < 0.18:
            k = rnd.randrange(10)
            ww = w()
            if k == 0:
                specs.append(("ccmp", ww, reg(), rnd.choice(IMMS[:9] + [31]) & 31, rnd.getrandbits(4), rnd.choice(COND)))
            elif k == 1:
                specs.append(("csel", ww, reg(), reg(), reg(), rnd.choice(COND)))
            elif k == 2:
                specs.append(("csetm", ww, reg(), rnd.choice(COND)))
            elif k == 3:
                specs.append(("tstr", ww, reg(), reg(), rnd.choice((0, 0, 1, 3))))
            elif k == 4:
                specs.append(("cmpr", ww, reg(), reg(), rnd.choice((0, 1, 3))))
            elif k == 5:
                specs.append(("ldr", 2, reg(), rnd.choice((MEMBASE, MEMBASE, reg())), 2 * rnd.randrange(4)))
            elif k == 6:
                specs.append(("uxtb", reg(), reg()))
            elif k == 7:
                a, b = rnd.sample(REGS, 2)
                specs.append(("ldpw", a, b, MEMBASE, 4 * rnd.randrange(4)))
            elif k == 8:
                base_r = reg()
                specs.append(("ldrpost", rnd.choice([r for r in REGS if r != base_r]), base_r, rnd.choice((8, -8, 16))))
            else:
                specs.append(("blr",))
            if k in (0, 3, 4) and rnd.random() < 0.6:
                specs.append(test())   # (a flag writer, then a branch on the flags)
        elif roll < 0.26:
            specs.append(("movz", w(), reg(), rnd.choice(IMMS)))
        elif roll < 0.28:
            specs.append(("movn", w(), reg(), rnd.choice((0, 1, 0xFFFF, 0x7FFF))))
        elif roll < 0.32:
            specs.append(("movr", w(), reg(), reg()))
        elif roll < 0.37:
            specs.append((rnd.choice(("add", "sub")), w(), reg(), reg(), rnd.choice(IMMS)))
        elif roll < 0.47:
            specs.append((rnd.choice(("subs", "subs", "adds")), w(), rnd.choice((31, 31, reg())), reg(),
                          rnd.choice(IMMS)))
        elif roll < 0.50:
            specs.append(("cmpr", w(), reg(), reg(), 0))
        elif roll < 0.55:
            ww = w()
            ones = rnd.randint(1, 8)
            sh = rnd.choice((0, 0, rnd.randint(0, ww - ones)))
            op = rnd.choice(("and", "ands", "ands"))
            specs.append((op, ww, rnd.choice((31, reg())) if op == "ands" else reg(), reg(), ones, sh))
        elif roll < 0.58:
            ww = w()
            lsb = rnd.randint(0, ww - 1)
            specs.append(("ubfm", ww, reg(), reg(), lsb, rnd.choice((ww - 1, rnd.randint(lsb, ww - 1)))))
        elif roll < 0.60:
            specs.append(("cset", w(), reg(), rnd.choice(COND)))
        elif roll < 0.64:
            size = rnd.choice((1, 4, 8))
            r = reg()
            specs.append(("ldr", size, r, rnd.choice((MEMBASE, MEMBASE, reg())), size * rnd.choice((0, 0, 1, 2))))
            if rnd.random() < 0.5:   # (a field loaded and tested: loaded and tested again later, a store between)
                specs.append(("cbz" if rnd.random() < 0.5 else "cbnz", 64 if size == 8 else 32, r, None))
        elif roll < 0.67:
            size = rnd.choice((4, 8))
            store = ("str", size, rnd.choice((reg(), 31)), MEMBASE, size * rnd.choice((0, 0, 1, 2)))
            if rnd.random() < 0.5:
                specs.append(store)
            else:   # (a field tested, a store that may or may not reach it, the field loaded and tested again)
                lsize, r = rnd.choice((1, 4, 8)), reg()
                load = ("ldr", lsize, r, MEMBASE, lsize * rnd.choice((0, 0, 1, 2)))
                t = ("cbz" if rnd.random() < 0.5 else "cbnz", 64 if lsize == 8 else 32, r, None)
                specs += [load, t, store, load, t]
        elif roll < 0.69:
            specs.append(("bl",))
        elif roll < 0.88:
            specs.append(test())
        elif roll < 0.92:
            specs.append(("b", None))
        else:
            specs.append(("ret",))
    specs.append(("ret",))
    specs.append(("ret",))
    out = list(specs)
    targets_ok = [k for k in range(len(out)) if k not in inside]
    later = lambda k: [t for t in targets_ok if t > k] or [len(out) - 1]   # noqa: E731

    def pick(k):
        # mostly forward; now and then back (a loop)
        return rnd.choice(later(k)) if rnd.random() < 0.85 or k == 0 else rnd.choice([t for t in targets_ok if t <= k])
    for j, (bhi, adr, brk, cases, base, address) in enumerate(switches):
        out[bhi] = ("bcc", "hi", pick(bhi))
        out[adr] = ("adr", 10, base)
        choices = [t for t in targets_ok if t >= base]
        entries = [base] + [rnd.choice(choices) for _ in range(cases - 1)]
        rnd.shuffle(entries)
        out[brk] = ("br", 10, entries)
        while len(table) < address - TABLE:
            table.append(0)
        table += bytes(t - base for t in entries)
    for k, s in enumerate(out):
        if s[0] == "blin" and s[-1] is None:
            out[k] = ("blin", rnd.choice([t for t in targets_ok if t]))   # (a call of the entry is recursion)
        elif s[0] in ("bcc", "cbz", "cbnz", "tbz", "tbnz", "b") and s[-1] is None:
            out[k] = s[:-1] + (pick(k),)
        elif s[0] == "addlab" and s[3] is None:
            out[k] = (s[0], s[1], s[2], rnd.choice(targets_ok), s[4])
    # Compiled code has no dead code (and the second prover refuses a block its graph does not reach): an
    # instruction nothing reaches after a ret or b becomes reached by turning that ret or b into a conditional
    # branch (to the last ret, or the b's target). The mode "dead" then adds a block nothing reaches.
    while True:
        seen = reached(out)
        dead = [k for k in range(len(out)) if k not in seen and k - 1 in seen and out[k - 1][0] in ("ret", "b")]
        if not dead:
            break
        k = dead[0] - 1
        to = out[k][1] if out[k][0] == "b" else len(out) - 1
        out[k] = ("cbz", 64, reg(), to) if rnd.random() < 0.5 else ("bcc", rnd.choice(COND), to)
    if mode == "dead":
        out += [("movz", 64, 0, 1), ("ret",)]
    if mode == "pad" and pad_spill and spilled:
        # (a landing pad that passes an address in sp's frame to a call, then jumps to a spill's start: the callee
        # may keep the address, so every later call may write the frame; the review of #1244)
        out += [("movz", 64, 9, 0), ("addsp", 0, rnd.choice((0, 8, 16))), ("bl",), ("b", rnd.choice(spilled))]
    elif mode == "pad":   # (a landing pad: mov x9, #0; b <into the function>, mostly into a loop)
        into = [k for k in looped if k not in inside] if rnd.random() < 0.8 else []
        out += [("movz", 64, 9, 0), ("b", rnd.choice(into or targets_ok))]
    return out, bytes(table)


def spill(rnd: random.Random) -> list:
    """A frame, a register tested and spilled to a slot, a call or two, the slot reloaded and tested the same way
    (the second test decided only through the slot); now and then something that breaks it (the module's
    docstring). Branch targets are left to generate()."""
    n = rnd.choice((32, 48, 64))
    r = rnd.choice((0, 1, 2))   # (caller-saved: after the call only the slot knows its value)
    r2 = rnd.choice(REGS)
    kind = rnd.choice(("cbz", "cbnz", "tbz", "tbnz", "cmp"))
    size = 8 if kind != "cbz" and kind != "cbnz" or rnd.random() < 0.7 else 4
    width = 8 * size
    imm, cond, bit = rnd.choice(IMMS), rnd.choice(COND), rnd.choice((0, 1, 3, 31, 63 if size == 8 else 7))

    def test(x):
        if kind == "cmp":
            return [("subs", width, 31, x, imm), ("bcc", cond, None)]
        if kind in ("tbz", "tbnz"):
            return [(kind, x, bit, None)]
        return [(kind, width, x, None)]
    pair = size == 8 and rnd.random() < 0.3
    off = 8 * rnd.randrange(n // 8 - pair) if size == 8 else 4 * rnd.randrange(n // 4)
    other = rnd.choice([x for x in REGS if x != r] + [31])   # (31: stp of the zero register)
    out = [("subsp", n)]
    if size == 4:
        out.append(("movr", 32, r, r))   # (mov w<r>, w<r>: its upper half zero, so 4 bytes hold it whole)
    out += test(r)
    roll = rnd.random()
    if roll < 0.08:     # (the slot's address passed to the call)
        out.append(("addsp", rnd.choice((0, 1, 3, 8)), off & ~7))
    elif roll < 0.12:   # (an address in the frame stored away)
        out += [("addsp", 3, rnd.choice((0, off & ~7))), ("str", 8, 3, MEMBASE, 0)]
    if pair:
        first = rnd.random() < 0.5
        out.append(("stpx", r, other, 31, off) if first else ("stpx", other, r, 31, off - 8 if off else off))
        slot = off if first or not off else off - 8
        if not first and not off:   # (r went into the second half of the pair at 0: reload it there)
            slot = 8
    else:
        out.append(("str", size, r, 31, off))
        slot = off
    roll = rnd.random()
    if roll < 0.08:     # (the function's own store over the slot, through another register)
        out += [("addsp", 9, slot), ("str", 8, rnd.choice((31, other)), 9, 0)]
    elif roll < 0.18:   # (sp moved above the slot around the call: the callee's frame takes it)
        out += [("addspsp", n), ("bl",), ("subsp", n)]
    elif roll < 0.22:   # (a store straight over the slot)
        out.append(("str", 8, rnd.choice((31, other)), 31, slot & ~7))
    out += [("bl",)] * rnd.choice((1, 1, 2))
    if size == 8 and rnd.random() < 0.3 and slot + 16 <= n:
        out.append(("ldpx", r2, rnd.choice([x for x in REGS if x != r2]), 31, slot))
    elif size == 8 and rnd.random() < 0.2 and slot >= 8:
        out.append(("ldpx", rnd.choice([x for x in REGS if x != r2]), r2, 31, slot - 8))
    else:
        out.append(("ldr", size, r2, 31, slot))
    out += test(r2)
    out.append(("addspsp", n))
    return out


def reached(specs) -> set[int]:
    """The spec indexes the entry reaches along the function's edges."""
    seen, todo = {0}, [0]
    while todo:
        k = todo.pop()
        s = specs[k]
        op = s[0]
        nxt = [] if op in ("ret", "b", "br", "brreg") else [k + 1]
        if op in ("b", "bcc", "cbz", "cbnz", "tbz", "tbnz", "blin"):
            nxt.append(s[-1])
        if op == "br":
            nxt += list(s[2])
        for t in nxt:
            if t < len(specs) and t not in seen:
                seen.add(t)
                todo.append(t)
    return seen


def assemble(specs, base: int = A):
    at = {k: base + 4 * k for k in range(len(specs))}
    return b"".join(encode(s, at[k], at).to_bytes(4, "little") for k, s in enumerate(specs)), at


class _Image:
    def __init__(self, table: bytes):
        self.data = bytes(TABLE - BASE) + table


class _Orig:
    def __init__(self, table: bytes):
        self.img = _Image(table)


def table_reader(table: bytes):
    """The real AbiFacts.table_targets (strict) over a synthetic image holding the tables."""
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


def second(code: bytes, tables, short: bool):
    """The second prover's decided outcomes, analysed with too few passes to settle when `short`."""
    saved = br.MAX_PASSES
    if short:
        br.MAX_PASSES = 2
    try:
        return br.analyse(code, A, tables).decided
    finally:
        br.MAX_PASSES = saved


def _nothing(t):
    return None   # (no callee's code: the first prover as it is without one)


def fuzz(functions: int, seed: int) -> dict:
    """Generate and check `functions` functions; the counts, every violation found (a proved outcome taken), and
    every function of a refusing mode a prover did not refuse."""
    rnd = random.Random(seed)
    stats = {"functions": 0, "first proofs": 0, "loop proofs": 0, "spill proofs": 0, "callee proofs": 0,
             "loop and callee proofs": 0, "second proofs": 0, "first refused": 0, "second refused": 0,
             "switches": 0, "two switches": 0, "short": 0, "violations": [], "not refused": [], "argument": []}
    for _ in range(functions):
        mode = rnd.choice(MODES)
        known = rnd.random() < KNOWN
        specs, table = generate(rnd, mode, RESULTS if known else 0.0)
        code, at = assemble(specs)
        cspecs = callee(rnd) if known else None
        ccode, cat = assemble(cspecs, CALLEE) if known else (None, None)
        reader = (lambda t, c=ccode: c if t == CALLEE else None)
        tables = table_reader(table)
        stats["functions"] += 1
        brs = sum(s[0] == "br" for s in specs)
        stats["switches"] += bool(brs)
        stats["two switches"] += brs > 1
        stats.setdefault(mode, 0)
        stats[mode] += 1
        proved = {}
        first_refused = False
        try:
            g = uf._graph(code, A)
            for k, op in enumerate(g.ops):
                if op.kind != "cbranch":
                    continue
                for taken in (True, False):
                    try:
                        p = uf.prove(code, A, A + 4 * k, taken, reader)
                        proved[(A + 4 * k, taken)] = "first"
                        stats["spill proofs"] += "spill" in p.argument.split("+")
                        named = "callee" in p.argument.split("+")
                        stats["callee proofs"] += named
                        # (`callee` named exactly when the callee's code was needed: without it the proof refuses,
                        # and a proof that does not name it is the same proof without it; the review of #1247)
                        try:
                            plain = uf.prove(code, A, A + 4 * k, taken, _nothing).argument
                        except uf.Refused:
                            plain = None
                        if (plain is None) != named or plain not in (None, p.argument):
                            stats["argument"].append((specs, A + 4 * k, taken, p.argument, plain))
                        stats["first proofs"] += 1
                        stats["loop proofs"] += "loop" in p.argument.split("+")
                        stats["loop and callee proofs"] += named and "loop" in p.argument.split("+")
                    except uf.Refused:
                        pass
        except uf.Refused:
            first_refused = True
            stats["first refused"] += 1
        short = mode == "plain" and rnd.random() < SHORT
        stats["short"] += short
        try:
            for b, word in second(code, tables, short).items():
                proved.setdefault((b, word == "taken"), "second")
                if proved[(b, word == "taken")] == "first":
                    proved[(b, word == "taken")] = "both"
                stats["second proofs"] += 1
            if mode != "plain":
                stats["not refused"].append((mode, "second", specs))
        except br.Refused:
            stats["second refused"] += 1
        if mode in ("bl_in", "br_adr", "case_pass") and not first_refused:
            stats["not refused"].append((mode, "first", specs))
        if not proved:
            continue
        pad = max(k for k, x in enumerate(specs) if x == ("movz", 64, 9, 0)) if mode == "pad" else None
        for j in range(INPUTS):
            regs, nzcv = inputs(rnd)
            start = pad if pad is not None and j % 2 else 0   # (half the runs from the pad)
            known_callee = (cspecs, cat) if known else None
            for outcome in run(specs, at, table, regs, nzcv, rnd, known_callee, start=start) & proved.keys():
                stats["violations"].append((specs, outcome, proved[outcome], regs, nzcv))
    return stats


class Encodings(unittest.TestCase):
    """The words encode() writes are the instructions meant (capstone reads them back)."""

    def test_encodings(self):
        import capstone
        cs = capstone.Cs(capstone.CS_ARCH_ARM64, capstone.CS_MODE_ARM)
        rnd = random.Random(7)
        want = {"movz": "mov", "movn": ("mov", "movn"), "movr": "mov", "add": ("add", "mov"), "sub": "sub",
                "adds": ("adds", "cmn"), "subs": ("subs", "cmp"), "cmpr": "cmp", "tstr": "tst", "ccmp": "ccmp",
                "and": "and", "ands": ("ands", "tst"), "ubfm": ("lsr", "ubfx"), "uxtb": "uxtb", "cset": "cset",
                "csetm": "csetm", "csel": "csel", "ldr": ("ldr", "ldrb", "ldrh"), "ldpw": "ldp",
                "ldrpost": "ldr", "str": "str", "bl": "bl", "blr": "blr", "blin": "bl", "b": "b", "bcc": "b.",
                "cbz": "cbz", "cbnz": "cbnz", "tbz": "tbz", "tbnz": "tbnz", "ret": "ret", "adrp": "adrp",
                "addimm64": "add", "adr": "adr", "adrabs": "adr", "addlab": "add", "ldrbx": "ldrb",
                "addlsl2": "add", "br": "br", "brreg": "br", "subsp": "sub", "addspsp": "add",
                "addsp": ("add", "mov"), "stpx": "stp", "ldpx": "ldp", "btail": "b"}
        seen = set()
        for k in range(300):
            base = CALLEE if k >= 200 else A
            mode = MODES[(k // 3) % len(MODES)] if k % 3 == 0 else "plain"
            specs = callee(rnd) if k >= 200 else generate(rnd, mode)[0]
            code, at = assemble(specs, base)
            got = list(cs.disasm(code, base))
            self.assertEqual(len(got), len(specs))
            for s, i in zip(specs, got):
                names = want[s[0]] if isinstance(want[s[0]], tuple) else (want[s[0]],)
                self.assertTrue(any(i.mnemonic == n or n.endswith(".") and i.mnemonic.startswith(n) for n in names),
                                (s, i.mnemonic, i.op_str))
                if s[0] == "bcc":
                    self.assertEqual(i.mnemonic, "b." + s[1])
                seen.add(s[0])
        self.assertEqual(seen, set(want))


@whole_tree   # (the fuzz run; the encodings above still run on every pull request)
class Fuzz(unittest.TestCase):
    def test_no_proved_outcome_is_ever_taken(self):
        stats = fuzz(FUNCTIONS, 20261213)
        self.assertEqual(stats["violations"][:1], [])
        self.assertEqual(stats["not refused"][:1], [])
        self.assertEqual(stats["argument"][:1], [])
        # (the fuzzer reaches both provers' proofs, the jump-table path and the second prover's refusals)
        self.assertGreater(stats["first proofs"], 10)
        self.assertGreater(stats["loop proofs"], 0)
        self.assertGreater(stats["second proofs"], 10)
        self.assertGreater(stats["switches"], 10)
        self.assertGreater(stats["two switches"], 0)
        self.assertGreater(stats["second refused"], 5)
        self.assertGreater(stats["callee proofs"], 0)
        self.assertGreater(stats["spill proofs"], 0)


if __name__ == "__main__":
    n = int(sys.argv[1]) if len(sys.argv) > 1 else 1000
    s = int(sys.argv[2]) if len(sys.argv) > 2 else 1
    got = fuzz(n, s)
    for v in got["violations"][:5]:
        print("VIOLATION", v[1], v[2])
        for k, spec in enumerate(v[0]):
            print(f"  {4 * k:#x} {spec}")
    for v in got["not refused"][:5]:
        print("NOT REFUSED", v[0], "by the", v[1], "prover")
        for k, spec in enumerate(v[2]):
            print(f"  {4 * k:#x} {spec}")
    print({k: (len(v) if isinstance(v, list) else v) for k, v in got.items()})
    for v in got["argument"][:5]:
        print("ARGUMENT", hex(v[1]), v[2], "with the callee:", v[3], "without:", v[4])
    sys.exit(1 if got["violations"] or got["not refused"] or got["argument"] else 0)
