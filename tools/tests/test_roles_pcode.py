"""The registers the proofs and tools/abi_facts.py take each instruction to read and write, against Ghidra's P-code
(second review, R2-1, step 6c).

tools/tests/test_roles_sweep.py records, pattern by pattern, the roles the walk (tools/dread/renaming.py's _Insn) and
the facts (abi_facts.Insn.of) give every word of three slices of the A64 encoding space, and checks the tools against
that record: it sees a change, not an error. This test is the independent half. The same words' registers read and
written, as the P-code of Ghidra's AArch64 SLEIGH specification gives them (tools/ghidra/pcode.py), are recorded in
tools/tests/data/roles_pcode_{1,2,3}.txt; the test decodes every word again, asks the walk and the facts, and checks
their reads and writes against the record. P-code is a second source: it shares nothing with capstone or with the
rule table.

What P-code says of a register, per word: read (a byte of it is an input on a path on which the instruction's P-code
has not surely written that byte before), written in full (on every path through the instruction's P-code every byte
of the architectural register, x<n> 8 bytes, v<n> 16, is an output; a 32-bit or scalar write's zero extension
counts), or written in part. A pattern's answer joins its words' on the safe side: read if any word reads, written
in full only if every word writes in full, in part otherwise if any word writes. Registers are named as the pattern
names them (test_roles_sweep.pattern numbers them by first appearance), so a memory base or index is one too; one
the text does not name is `<x or v><n>!` by its number, and the flags are `nzcv`.

What is checked, per word (each a way a proof or a liveness scan could go wrong):
  facts  a register P-code reads that is not among its reads (Insn.uses); a sure write (Insn.defs) of a register
         the instruction does not also read that P-code does not make in full; a register P-code writes that is
         neither a sure nor a possible write (Insn.may_defs)
  walk   (renaming._Insn: its uses and defs, the memory operand's base, index and write-back included; the flags
         aside, which the walk leaves to the two instructions being the same) a register P-code reads that the walk
         does not compare; one P-code writes that the walk does not define; a def the walk does not also read that
         P-code does not make in full
A read or a possible write P-code does not see is on the safe side and is not reported. The disagreements that stand
are KNOWN, each with why it is harmless; anything else fails. SVE forms are left out (the binary is ARMv8.0).

The P-code files are regenerated only when the slices change (Ghidra is not needed to run the test):

  python -m tools.tests.test_roles_pcode --write [1 2 3]     (needs Ghidra and pyghidra: tools/ghidra/common.py)

No game data: the words are the encoding space, and the answers our own text.
"""

from __future__ import annotations

import os
import pickle
import re
import struct
import subprocess
import sys
import unittest
from pathlib import Path

from tools.tests import _path  # noqa: F401
from tools.tests import test_roles_sweep as sweep

try:
    import capstone
    from capstone import arm64_const as c

    import abi_facts
    from dread import renaming
except ImportError:  # capstone missing
    capstone = None

ROOT = Path(__file__).resolve().parents[2]
DATA = Path(__file__).resolve().parent / "data"
SPACE_CONST, SPACE_REGISTER = 0, 2
CBRANCH, BRANCH, BRANCHIND, RETURN = "CBRANCH", "BRANCH", "BRANCHIND", "RETURN"
SVE = re.compile(r"\b(?:z\d+|p\d+)\b")

# The disagreements that stand, as rules: (which: "walk", "facts" or "" for both, a regex the pattern matches, a regex
# the reason matches, why it is harmless). Each was read against the P-code of sample words (2026-12-15); a rule is
# as narrow as the forms it covers.
_SIMD_FP_DEST = r"^\S+ (?:\{?v0\.(?:8b|4h|2s|1d)|[bhsd]0\b)"   # a scalar or 64-bit vector first operand
_NO_128 = r"^(?!.*\.(?:16b|8h|4s|2d|1q)\b)(?!.*\bq\d)"            # and no 128-bit form anywhere
KNOWN: list[tuple[str, str, str, str]] = [
    ("", _NO_128 + _SIMD_FP_DEST, "in full",
     "a scalar or 64-bit vector write of a SIMD&FP register clears the rest of it (Arm ARM, 'SIMD&FP registers'); "
     "Ghidra's user operations (CALLOTHER) and its scalar-to-vector moves write the low bytes only"),
    ("", r"^(?:(?:sq|uq)?r?shru?n|r?(?:add|sub)hn|(?:sq|uq)?xtu?n|fcvtx?n) (?:[bhs]0|v0\.(?:8b|4h|2s)), ",
     "P-code reads|in full",
     "a narrowing form without the 2 suffix writes the low half and clears the rest, reading none of it; Ghidra "
     "passes the destination into its user operation and writes the low half only"),
    ("", r"^srhadd ", ".",
     "Ghidra's SLEIGH writes srhadd's result to Rn, not Rd (sample word 0x4e221461): the P-code is wrong; the "
     "tools' Rd written, Rn and Rm read are right"),
    ("walk", r"^blr? ", "P-code writes it; the walk does not define it",
     "a call's write of x30 is the walk's call step: after bl and blr only the callee-saved registers keep their "
     "pairing (renaming's step for a call), so x30 is no longer known equal and a ret needs it restored"),
    ("", r"^(?:fccmpe?|fcsel|fcmpe?) h0\b|^subps |^rmif |^ldapr[bh]? ", ".",
     "a form later than ARMv8.0 (FP16 scalar, MTE, flag manipulation, RCpc): the binary is ARMv8.0 (Cortex-A57), "
     "so neither the proofs nor the facts meet it"),
]


def known(which: str, pattern: str, why: str) -> bool:
    return any((not w or w == which) and re.search(p, pattern) and re.search(r, why) for w, p, r, _ in KNOWN)


def path(n: int) -> Path:
    return DATA / f"roles_pcode_{n}.txt"


# --- registers by the pattern's names ------------------------------------------------------------------------------

def labels(op_str: str) -> dict:
    """{abi_facts key: the pattern's name for it} of one word's printed operands (test_roles_sweep.pattern's
    numbering: x<k>/v<k> by first appearance, w and x one register, b/h/s/d/q/v one register)."""
    seen: dict[tuple, int] = {}
    out: dict = {}
    for m in sweep.REG.finditer(op_str):
        if m.group(3):
            name = {"wsp": "sp", "fp": "x29", "lr": "x30"}.get(m.group(3), m.group(3))
            if name in ("xzr", "wzr"):
                continue
            if name != "sp":   # (fp, lr: x29, x30 numbered like any other)
                cls, num = "x", name[1:]
            else:
                out["sp"] = "sp"
                continue
        else:
            cls, num = ("x" if m.group(1) in "xw" else "v"), m.group(2)
        if cls == "x" and num == "31":
            continue
        key = (cls, num)
        seen.setdefault(key, len(seen))
        out[int(num) if cls == "x" else 100 + int(num)] = f"{cls}{seen[key]}"
    return out


def name_of(key, names: dict) -> str:
    if key in names:
        return names[key]
    if key == "nzcv" or key == "sp":
        return key
    return f"x{key}!" if isinstance(key, int) and key < 100 else f"v{key - 100}!"


def walk_key(r) -> object:
    """renaming's register identity as an abi_facts key."""
    if r == ("sp",):
        return "sp"
    return r[1] if r[0] == "x" else 100 + r[1]


# --- P-code to registers (the --write path) -------------------------------------------------------------------------

class Storage:
    """Byte ranges of the architectural registers in Ghidra's register space, from the pickle's register table."""

    def __init__(self, regs: dict[str, tuple[int, int]]):
        self.byte: dict[int, object] = {}   # register-space byte -> abi_facts key
        self.size: dict[object, int] = {}
        for n in range(31):
            self._add(regs[f"x{n}"][0], 8, n)
        for n in range(32):
            self._add(regs[f"q{n}"][0], 16, 100 + n)
        self._add(regs["sp"][0], 8, "sp")
        for f in ("NG", "ZR", "CY", "OV"):
            self.byte[regs[f][0]] = "nzcv"
        self.size["nzcv"] = 4

    def _add(self, off: int, size: int, key) -> None:
        for b in range(off, off + size):
            self.byte[b] = key
        self.size[key] = size

    def full(self, key, written) -> bool:
        return sum(1 for b in written if self.byte.get(b) == key) >= self.size[key]


def _successors(ops, names: dict[int, str]) -> list[list[int]]:
    """The op indices each P-code op may go to next within the instruction; len(ops) is the instruction's end. A
    branch whose target is a constant is relative to its own op (P-code's branch within an instruction); any other
    target leaves the instruction (its end)."""
    n = len(ops)
    out = []
    for i, (opc, _, ins) in enumerate(ops):
        name = names[opc]
        nxt = [i + 1]
        if name in (BRANCH, CBRANCH):
            t = ins[0]
            to = i + (t[1] - (1 << 64) if t[1] >= 1 << 63 else t[1]) if t is not None and t[0] == SPACE_CONST else n
            nxt = [min(max(to, 0), n)] + ([i + 1] if name == CBRANCH else [])
        elif name in (BRANCHIND, RETURN):
            nxt = [n]
        out.append(nxt)
    return out


def word_answer(ops, store: Storage, names: dict[int, str]) -> dict:
    """{key: (read, written in full, written at all)} of one word's P-code (module docstring): a must-write dataflow
    over the instruction's own branches."""
    n = len(ops)
    succ = _successors(ops, names)
    preds: list[list[int]] = [[] for _ in range(n + 1)]
    for i, s in enumerate(succ):
        for j in s:
            preds[j].append(i)

    def outs(i: int) -> frozenset:
        v = ops[i][1]
        if v is None or v[0] != SPACE_REGISTER:
            return frozenset()
        return frozenset(b for b in range(v[1], v[1] + v[2]) if b in store.byte)
    every = frozenset().union(*[outs(i) for i in range(n)]) if n else frozenset()
    before: list[frozenset] = [frozenset() if i == 0 else every for i in range(n + 1)]   # surely written before op i
    changed = True
    while changed:
        changed = False
        for i in range(1, n + 1):
            new = frozenset.intersection(*[before[p] | outs(p) for p in preds[i]]) if preds[i] else frozenset()
            if new != before[i]:
                before[i], changed = new, True
    read: set = set()
    written: set[int] = set()
    for i, (_, out, ins) in enumerate(ops):
        for v in ins:
            if v is not None and v[0] == SPACE_REGISTER:
                read |= {store.byte[b] for b in range(v[1], v[1] + v[2]) if b in store.byte and b not in before[i]}
        written |= outs(i)
    keys = read | {store.byte[b] for b in written}
    return {k: (k in read, store.full(k, before[n]), any(store.byte[b] == k for b in written)) for k in keys}


def join(a: dict | None, b: dict) -> dict:
    """Two words' answers ({name: (read, in full, written)}) joined on the safe side (module docstring)."""
    if a is None:
        return b
    none = (False, False, False)
    out = {}
    for k in set(a) | set(b):
        ra, fa, wa = a.get(k, none)
        rb, fb, wb = b.get(k, none)
        out[k] = (ra or rb, fa and fb, wa or wb)
    return out


def render_answer(ans: dict) -> str:
    """`<name>:<flags> ...`: r read, w written in full, p written in part."""
    def flags(t):
        r, f, w = t
        return ("r" if r else "") + ("w" if f else "p" if w else "") or "-"
    return " ".join(f"{k}:{flags(ans[k])}" for k in sorted(ans)) or "-"


def decoded_words(n: int):
    """(word, capstone instruction, pattern) for each word of slice n capstone decodes."""
    cs = capstone.Cs(capstone.CS_ARCH_ARM64, capstone.CS_MODE_ARM)
    cs.detail = True
    for w in sweep.words(n):
        x = next(cs.disasm(struct.pack("<I", w), 0x1000), None)
        if x is not None:
            yield w, x, sweep.pattern(x.op_str, x.mnemonic), cs


def generate(n: int) -> dict[str, str]:
    """{pattern: P-code answer} for slice n: the words capstone decodes, their P-code from tools/ghidra/pcode.py."""
    decoded = [(w, sweep.pattern(x.op_str, x.mnemonic), labels(x.op_str)) for w, x, _, _ in decoded_words(n)]
    work = ROOT / "build" / "roles_pcode"
    work.mkdir(parents=True, exist_ok=True)
    req, res = work / f"slice{n}.txt", work / f"slice{n}.pickle"
    text = "".join(f"1000 {w:08x}\n" for w, *_ in decoded)
    if not (res.is_file() and req.is_file() and req.read_text(encoding="utf-8") == text):   # (the same words: reused)
        req.write_text(text, encoding="utf-8")
        r = subprocess.run([sys.executable, str(ROOT / "tools" / "ghidra" / "pcode.py"), str(req), str(res)],
                           capture_output=True, text=True, encoding="utf-8", errors="replace")
        if r.returncode != 0:
            raise SystemExit(f"tools/ghidra/pcode.py failed:\n{r.stderr[-3000:]}")
    with res.open("rb") as fh:
        db = pickle.load(fh)
    store = Storage(db["registers"])
    names = {v: k for k, v in db["opcodes"].items()}
    joined: dict[str, dict | None] = {}
    undecoded: set[str] = set()
    for w, p, lab in decoded:
        ops = db["ops"].get((0x1000, w))
        if ops is None:
            undecoded.add(p)
            continue
        joined[p] = join(joined.get(p), {name_of(k, lab): t for k, t in word_answer(ops, store, names).items()})
    out = {p: render_answer(a) for p, a in joined.items()}
    for p in undecoded:
        out.setdefault(p, "?")   # (Ghidra decodes none of the pattern's words: nothing to compare)
    return out


def render(n: int, table: dict[str, str]) -> str:
    head = (f"# tools/tests/test_roles_pcode.py, slice {n}: Ghidra AARCH64:LE:64:v8A P-code, {len(table)} patterns "
            f"({sum(1 for v in table.values() if v == '?')} Ghidra does not decode)\n")
    return head + "".join(f"{p} = {table[p]}\n" for p in sorted(table))


# --- the comparison (the test) -------------------------------------------------------------------------------------

def read(n: int) -> dict[str, dict[str, str]]:
    """{pattern: {name: flags}} of slice n's file ({} for a pattern Ghidra does not decode)."""
    lines = path(n).read_text(encoding="utf-8").splitlines()
    out = {}
    for line in lines[1:]:
        p, _, v = line.partition(" = ")
        out[p] = {} if v in ("?", "-") else dict(part.split(":") for part in v.split())
    return out


def facts_problems(uses: set, defs: set, may: set, pcode: dict[str, str]) -> list[tuple[str, str]]:
    """[(register name, what is wrong)] of the facts' reads and writes (by name) against one P-code answer."""
    out = []
    for name in sorted(set(pcode) | defs):
        p = pcode.get(name, "-")
        if "r" in p and name not in uses:
            out.append((name, "P-code reads it; the facts do not"))
        if name in defs and name not in uses and "w" not in p:
            out.append((name, "a sure write P-code does not make in full"))
        if ("w" in p or "p" in p) and name not in defs and name not in may:
            out.append((name, "P-code writes it; the facts have no write"))
    return out


def walk_problems(uses: set, defs: set, pcode: dict[str, str]) -> list[tuple[str, str]]:
    """[(register name, what is wrong)] of the walk's reads and writes (by name) against one P-code answer."""
    out = []
    for name in sorted(set(pcode) | defs):
        if name == "nzcv":
            continue
        p = pcode.get(name, "-")
        if "r" in p and name not in uses:
            out.append((name, "P-code reads it; the walk does not compare it"))
        if ("w" in p or "p" in p) and name not in defs:
            out.append((name, "P-code writes it; the walk does not define it"))
        if name in defs and name not in uses and "w" not in p:
            out.append((name, "a def P-code does not make in full"))
    return out


def problems(n: int) -> list[str]:
    """Every disagreement of the facts and the walk with slice n's P-code, one line per pattern, tool, register and
    reason (with the first word that shows it), KNOWN left out."""
    pcode = read(n)
    seen: dict[tuple, str] = {}
    for w, x, p, cs in decoded_words(n):
        pv = pcode.get(p)
        if not pv or SVE.search(p):
            continue
        for which, name, why in word_problems(cs, x, pv):
            seen.setdefault((p, which, name, why), f"{w:#010x}")
    return [f"{p} [{which}, {name}, word {word}]: {why}" for (p, which, name, why), word in sorted(seen.items())
            if not known(which, p, why)]


def word_problems(cs, x, pv: dict[str, str]) -> list[tuple[str, str, str]]:
    """[(tool, register name, what is wrong)] of one decoded word against its pattern's P-code answer."""
    lab = labels(x.op_str)
    out = []
    try:
        i = abi_facts.Insn.of(x)
    except Exception:  # noqa: BLE001  (an instruction the facts cannot read: test_roles_sweep records it)
        i = None
    if i is not None:
        nm = lambda keys: {name_of(k, lab) for k in keys if k is not None}  # noqa: E731
        out += [("facts", name, why) for name, why in facts_problems(nm(i.uses), nm(i.defs), nm(i.may_defs), pv)]
    if renaming.understood(x.mnemonic, x.op_str):
        try:
            ins = renaming._Insn(cs, x, x, False)
        except renaming.NoProof:
            ins = None
        if ins is not None:
            uses = {name_of(walk_key(a), lab) for a, _ in ins.uses if a is not None}
            defs = {name_of(walk_key(a), lab) for a, _ in ins.defs if a is not None}
            out += [("walk", name, why) for name, why in walk_problems(uses, defs, pv)]
    return out


@unittest.skipIf(capstone is None, "capstone is not installed")
class RolesPcode(unittest.TestCase):
    def check(self, n: int):
        self.assertTrue(path(n).is_file(), f"{path(n).name} is missing: regenerate it (module docstring)")
        got = problems(n)
        self.assertEqual(got[:20], [], f"{len(got)} disagreements with P-code in slice {n} (module docstring)")

    def test_slice_1(self):
        self.check(1)

    @unittest.skipUnless(os.environ.get("DREAD_ROLES_SWEEP") == "all", "DREAD_ROLES_SWEEP=all checks slices 2 and 3")
    def test_slices_2_and_3(self):
        self.check(2)
        self.check(3)

    def test_capstone_alone_is_caught(self):
        # R2-1 (a): capstone 5.0.7 marks the 32-bit `adds` destination read only. With the rule table taken away the
        # walk would take its word, and P-code, which shares nothing with either, says the register is written.
        cs = capstone.Cs(capstone.CS_ARCH_ARM64, capstone.CS_MODE_ARM)
        cs.detail = True
        x = next(cs.disasm(struct.pack("<I", 0x31000461), 0x1000))   # adds w1, w3, #1
        pv = read(1)[sweep.pattern(x.op_str, x.mnemonic)]
        self.assertEqual(word_problems(cs, x, pv), [])
        saved = renaming.rule_roles
        renaming.rule_roles = lambda cs, a: None
        try:
            got = word_problems(cs, x, pv)
        finally:
            renaming.rule_roles = saved
        self.assertIn(("walk", "x0", "P-code writes it; the walk does not define it"), got)


class Comparison(unittest.TestCase):
    """The checks themselves, on made-up answers: each kind of disagreement is caught, the safe side is not."""

    def test_facts(self):
        pc = {"x0": "w", "x1": "r"}
        self.assertEqual(facts_problems({"x1"}, {"x0"}, {"x0"}, pc), [])
        self.assertEqual(facts_problems(set(), {"x0"}, {"x0"}, pc), [("x1", "P-code reads it; the facts do not")])
        self.assertEqual(facts_problems({"x1"}, {"x0"}, {"x0"}, {"x0": "p", "x1": "r"}),
                         [("x0", "a sure write P-code does not make in full")])
        self.assertEqual(facts_problems({"x0", "x1"}, {"x0"}, {"x0"}, {"x0": "rp", "x1": "r"}), [])   # (read too)
        self.assertEqual(facts_problems({"x0", "x1"}, set(), set(), {"x0": "rp", "x1": "r"}),
                         [("x0", "P-code writes it; the facts have no write")])
        self.assertEqual(facts_problems({"x1"}, {"x0"}, {"x0"}, {**pc, "nzcv": "w"}),
                         [("nzcv", "P-code writes it; the facts have no write")])
        self.assertEqual(facts_problems({"x1", "x2"}, {"x0"}, {"x0", "x3"}, pc), [])   # (the safe side)

    def test_walk(self):
        pc = {"x0": "w", "x1": "r", "nzcv": "w"}
        self.assertEqual(walk_problems({"x1"}, {"x0"}, pc), [])
        self.assertEqual(walk_problems({"x0", "x1"}, {"x0"}, {"x0": "rp", "x1": "r"}), [])
        self.assertEqual(walk_problems({"x0", "x1"}, set(), {"x0": "p", "x1": "r"}),
                         [("x0", "P-code writes it; the walk does not define it")])
        self.assertEqual(walk_problems({"x1"}, {"x0"}, {"x0": "rw", "x1": "r"}),
                         [("x0", "P-code reads it; the walk does not compare it")])
        self.assertEqual(walk_problems({"x1"}, {"x0"}, {"x0": "p", "x1": "r"}),
                         [("x0", "a def P-code does not make in full")])

    def test_word_answer(self):
        # x1 = x3 + x2 through a unique temporary (offsets as Ghidra's: x0 at 0x4000, q0 at 0x5000)
        regs = {**{f"x{n}": (0x4000 + 8 * n, 8) for n in range(31)}, **{f"q{n}": (0x5000 + 32 * n, 16) for n in range(32)},
                "sp": (8, 8), "NG": (256, 1), "ZR": (257, 1), "CY": (258, 1), "OV": (259, 1)}
        store = Storage(regs)
        names = {1: "COPY", 19: "INT_ADD", 5: "CBRANCH", 4: "BRANCH"}
        add = [(19, (1, 0x100, 8), ((2, 0x4018, 8), (2, 0x4010, 8))), (1, (2, 0x4008, 8), ((1, 0x100, 8),))]
        self.assertEqual(word_answer(add, store, names), {3: (True, False, False), 2: (True, False, False),
                                                          1: (False, True, True)})
        # a lane insert writes four bytes of q1: in part
        ins = [(1, (2, 0x5024, 4), ((2, 0x4018, 4),))]
        self.assertEqual(word_answer(ins, store, names)[101], (False, False, True))
        # a write a branch inside the instruction may skip is in part, however wide
        cond = [(5, None, ((0, 2, 8), (2, 256, 1))), (1, (2, 0x4008, 8), ((2, 0x4018, 8),))]
        got = word_answer(cond, store, names)
        self.assertEqual((got[1], got["nzcv"]), ((False, False, True), (True, False, False)))
        # csel's shape: both paths write x1, so in full
        csel = [(5, None, ((0, 3, 8), (2, 256, 1))), (1, (2, 0x4008, 8), ((2, 0x4018, 8),)),
                (4, None, ((0, 2, 8),)), (1, (2, 0x4008, 8), ((2, 0x4010, 8),))]
        self.assertEqual(word_answer(csel, store, names)[1], (False, True, True))
        # a read after the instruction's own write of the same bytes is no read
        rw = [(1, (2, 0x4008, 8), ((2, 0x4018, 8),)), (19, (2, 0x4008, 8), ((2, 0x4008, 8), (0, 1, 8)))]
        self.assertEqual(word_answer(rw, store, names)[1], (False, True, True))

    def test_join(self):
        a = {"x0": (False, True, True)}
        b = {"x0": (True, False, True), "x1": (True, False, False)}
        self.assertEqual(join(a, b), {"x0": (True, False, True), "x1": (True, False, False)})

    @unittest.skipIf(capstone is None, "capstone is not installed")
    def test_labels_follow_the_pattern(self):
        self.assertEqual(labels("w1, w3, #1"), {1: "x0", 3: "x1"})
        self.assertEqual(labels("x1, x3, [x1], #8"), {1: "x0", 3: "x1"})
        self.assertEqual(labels("q1, d3, v1.s[0], sp"), {101: "v0", 103: "v1", "sp": "sp"})
        self.assertEqual(labels("x1, xzr, lr"), {1: "x0", 30: "x1"})
        self.assertEqual(name_of(30, {}), "x30!")
        self.assertEqual(name_of("nzcv", {}), "nzcv")

    def test_known_rules_are_narrow(self):
        self.assertTrue(known("facts", "smax v0.2s, v1.2s, v2.2s", "a sure write P-code does not make in full"))
        self.assertFalse(known("facts", "smax v0.4s, v1.4s, v2.4s", "a sure write P-code does not make in full"))
        self.assertFalse(known("facts", "smax v0.2s, v1.2s, v2.2s", "P-code reads it; the facts do not"))
        self.assertTrue(known("walk", "sqxtn b0, h1", "P-code reads it; the walk does not compare it"))
        self.assertFalse(known("walk", "sqxtn2 v0.16b, v1.8h", "P-code reads it; the walk does not compare it"))


def main() -> int:
    if "--write" not in sys.argv:
        return unittest.main(module=__name__, argv=[a for a in sys.argv if a != "--write"]) or 0
    from dread import capstone_pin
    capstone_pin.require()
    ns = [int(a) for a in sys.argv[sys.argv.index("--write") + 1:]] or list(sweep.SLICES)
    for n in ns:
        table = generate(n)
        path(n).write_text(render(n, table), encoding="utf-8", newline="\n")
        print(f"{path(n)}: {len(table)} patterns")
    return 0


if __name__ == "__main__":
    sys.exit(main())
