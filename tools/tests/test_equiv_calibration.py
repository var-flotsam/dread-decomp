"""The calibration of tools/equiv_test.py against statement-order mutants, with no game data.

The review of 2026-12-01 (V2) showed that the test passed a load moved across a call and a store moved across a
load through another pointer: the emulator's callees wrote no memory and every pointer argument had an object of
its own, and the mutation calibration only ever changed a constant or a comparison. Here a fixed synthetic corpus
of tiny functions, each with a statement-order mutant that changes what it does, runs on tools/pcode_emu.py under
the rounds tools/equiv_test.py adds (every input again with callees writing memory, pcode_emu.CLOBBER, and inputs
whose pointer arguments alias, equiv_test.alias_variants). Every mutant must be rejected, and a reordering that
changes nothing must still pass. The test is the gate the review asked for before RULES may be raised: if it
fails, equiv_test.RULES must not count verdicts made under the weaker rounds.

The instruction words are hand-assembled and their P-code is written here by hand for the few instructions used
(a load, a store, a register copy, an add; calls and returns the emulator decodes itself), so neither Ghidra nor
the dump is needed.
"""

import unittest

from tools.tests import _path  # noqa: F401

try:
    import pcode_emu
    import equiv_test
except ImportError:  # pyelftools missing
    pcode_emu = None

OPCODES = {"COPY": 1, "LOAD": 2, "STORE": 3, "BRANCH": 4, "CBRANCH": 5, "BRANCHIND": 6, "CALL": 7, "CALLIND": 8,
           "CALLOTHER": 9, "RETURN": 10, "INT_ADD": 19}


def _x(n):
    return (2, 0x4000 + 8 * n, 8)


def _ld(d, b):
    return [(OPCODES["LOAD"], _x(d), ((0, 3, 8), _x(b)))]


def _st(s, b):
    return [(OPCODES["STORE"], None, ((0, 3, 8), _x(b), _x(s)))]


def _mov(d, s):
    return [(OPCODES["COPY"], _x(d), (_x(s),))]


MOV_X21_LR, MOV_X19_X0, LDR_X20_X19, MOV_X0_X20, MOV_LR_X21 = 0xAA1E03F5, 0xAA0003F3, 0xF9400274, 0xAA1403E0, 0xAA1503FE
STR_X2_X0, STR_X3_X1, LDR_X0_X1, LDR_X8_X1, MOV_X0_X8 = 0xF9000002, 0xF9000023, 0xF9400020, 0xF9400028, 0xAA0803E0
LDR_X8_X0, LDR_X9_X1, ADD_X0_X8_X9, RET = 0xF9400008, 0xF9400029, 0x8B090100, 0xD65F03C0
CALLEE = 0x100  # every call goes to this offset from the function's start (outside it)
OPS = {MOV_X21_LR: _mov(21, 30), MOV_X19_X0: _mov(19, 0), LDR_X20_X19: _ld(20, 19), MOV_X0_X20: _mov(0, 20),
       MOV_LR_X21: _mov(30, 21), STR_X2_X0: _st(2, 0), STR_X3_X1: _st(3, 1), LDR_X0_X1: _ld(0, 1),
       LDR_X8_X1: _ld(8, 1), MOV_X0_X8: _mov(0, 8), LDR_X8_X0: _ld(8, 0), LDR_X9_X1: _ld(9, 1),
       ADD_X0_X8_X9: [(OPCODES["INT_ADD"], _x(0), (_x(8), _x(9)))]}


def bl(at: int) -> int:
    """bl to CALLEE from offset `at`."""
    return 0x94000000 | ((CALLEE - at) // 4)


def calls(*ws):
    """The words with a bl placed at each None, all to the same callee."""
    return [bl(4 * i) if w is None else w for i, w in enumerate(ws)]


# (name, original, mutant, result kind): each mutant moves one statement and changes what the function does
MUTANTS = [
    ("a load moved across a call",   # v = *p; f(p); return v   against   f(p); return *p
     calls(MOV_X21_LR, MOV_X19_X0, LDR_X20_X19, None, MOV_X0_X20, MOV_LR_X21, RET),
     calls(MOV_X21_LR, MOV_X19_X0, None, LDR_X20_X19, MOV_X0_X20, MOV_LR_X21, RET), "x64"),
    ("a store moved across a load through a pointer that may be the same",   # *p = v; return *q
     [STR_X2_X0, LDR_X0_X1, RET],
     [LDR_X8_X1, STR_X2_X0, MOV_X0_X8, RET], "x64"),
    ("two stores through pointers that may be the same, swapped",   # *p = a; *q = b
     [STR_X2_X0, STR_X3_X1, RET],
     [STR_X3_X1, STR_X2_X0, RET], None),
]
# (name, original, reordering that changes nothing, result kind)
SAME = [
    ("two loads swapped", [LDR_X8_X0, LDR_X9_X1, ADD_X0_X8_X9, RET], [LDR_X9_X1, LDR_X8_X0, ADD_X0_X8_X9, RET], "x64"),
]
SEEDS = range(6)


class _Image:
    def __init__(self, code: bytes):
        base = pcode_emu.BASE
        self.data = code.ljust(0x1000, b"\0")
        self.text = (base, base + 0x1000)
        self.end = base + 0x1000
        self.bss_end = base + 0x2000
        self.rw = (base + 0x1000, base + 0x2000)
        self.fixed = frozenset()


def run(words, seed, ovr):
    code = b"".join(w.to_bytes(4, "little") for w in words)
    base, size = pcode_emu.BASE, len(code)
    db = {"ops": OPS, "userops": {}, "opcodes": OPCODES}
    m = pcode_emu.Machine(db, _Image(code), seed, lambda a: base <= a < base + size,
                          lambda a: int.from_bytes(code[a - base:a - base + 4], "little"), None,
                          lambda t: None, lambda t: None, {}, (), ovr, True)
    m.setup()
    m.arg_slots = 0
    m.run(base)
    return m


def judge(a, b, ret, hardened: bool = True) -> str:
    """'' when every input agrees (or decides nothing), else the first difference. `hardened`: the rounds
    tools/equiv_test.py runs since 2026-12-01; without them, the inputs alone as before."""
    for seed in SEEDS:
        inputs = [{}]
        if hardened:
            # (the registers the input starts with, as equiv_test.hardened_rounds reads them: a machine set up)
            m = pcode_emu.Machine({"ops": OPS, "userops": {}, "opcodes": OPCODES}, _Image(b""), seed,
                                  lambda x: False, lambda x: 0, None, lambda t: None, lambda t: None, {}, (), {}, False)
            m.setup()
            entry = {k: m.x(k) for k in range(8)}
            inputs += equiv_test.alias_variants(entry, list(range(8)), [], {})
            inputs += [{**o, pcode_emu.CLOBBER: 1} for o in inputs]
        for ovr in inputs:
            try:
                d = pcode_emu.compare(run(a, seed, ovr), run(b, seed, ovr), ret)
            except pcode_emu.Inconclusive:
                continue
            if d and not d.startswith("skip"):
                return d
    return ""


@unittest.skipIf(pcode_emu is None, "pyelftools is not installed")
class StatementOrder(unittest.TestCase):
    def setUp(self):
        self.saved = dict(pcode_emu.OPNAMES)
        pcode_emu.set_opcodes(OPCODES)

    def tearDown(self):
        pcode_emu.OPNAMES.clear()
        pcode_emu.OPNAMES.update(self.saved)

    def test_every_mutant_is_rejected(self):
        for name, a, b, ret in MUTANTS:
            with self.subTest(name):
                self.assertNotEqual(judge(a, b, ret), "", f"{name}: passed")

    def test_the_rounds_before_2026_12_01_missed_them(self):
        # (what the calibration is for: the plain inputs alone pass every one of these mutants)
        for name, a, b, ret in MUTANTS:
            with self.subTest(name):
                self.assertEqual(judge(a, b, ret, hardened=False), "", name)

    def test_a_reordering_that_changes_nothing_still_passes(self):
        for name, a, b, ret in SAME:
            with self.subTest(name):
                self.assertEqual(judge(a, b, ret), "", name)

    def test_the_original_against_itself(self):
        for name, a, _, ret in MUTANTS + SAME:
            with self.subTest(name):
                self.assertEqual(judge(a, a, ret), "", name)


if __name__ == "__main__":
    unittest.main()
