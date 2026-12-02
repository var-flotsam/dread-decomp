"""The calibration of tools/equiv_test.py against statement-order mutants, with no game data.

The review of 2026-12-01 (V2) showed that the test passed a load moved across a call and a store moved across a
load through another pointer: the emulator's callees wrote no memory and every pointer argument had an object of
its own, and the mutation calibration only ever changed a constant or a comparison. The review of #830 then broke
the rounds added for that: a store to p+16, or a 32-bit store to p+4, moved across a load from q (only offsets 0
and +-8 were tried); a store through this->a moved across a load through this->b (two pointer words were never
made equal); a local passed to one call and read before or after a second (a callee wrote only its own arguments).
It also found that this calibration reimplemented the rounds, more generously than production.

Here a fixed synthetic corpus of tiny functions, each with a statement-order mutant that changes what it does,
runs on tools/pcode_emu.py through PRODUCTION's entry point, equiv_test.hardened_rounds, with production's limits
(ALIAS_BASES inputs, ALIAS_LIMIT shapes), on an oracle stand-in that holds ALIAS_BASES inputs (production holds at
least as many), and is judged by production's coverage_verdict. Every mutant must fail (a run differed), and a
reordering that changes nothing, and each original against itself, must pass. The test is the gate before
equiv_test.RULES may be raised: if it fails, RULES must not count verdicts made under the weaker rounds.

The instruction words are hand-assembled and their P-code is written here by hand for the few instructions used
(loads, stores, register copies, adds; calls and returns the emulator decodes itself), so neither Ghidra nor the
dump is needed.
"""

import unittest

from tools.tests import _path  # noqa: F401

try:
    import pcode_emu
    import equiv_test
    import capstone  # noqa: F401
except ImportError:  # pyelftools or capstone missing
    pcode_emu = None

OPCODES = {"COPY": 1, "LOAD": 2, "STORE": 3, "BRANCH": 4, "CBRANCH": 5, "BRANCHIND": 6, "CALL": 7, "CALLIND": 8,
           "CALLOTHER": 9, "RETURN": 10, "INT_ZEXT": 17, "INT_ADD": 19, "INT_LEFT": 37}
U = 0x100  # a unique's offset (an address computed before a load or store)


def _x(n, size=8):
    return (2, 0x4000 + 8 * n, size)


def _c(v):
    return (0, v & 0xFFFFFFFFFFFFFFFF, 8)


def _addr(b, off):
    return [] if off == 0 else [(OPCODES["INT_ADD"], (1, U, 8), (_x(b), _c(off)))]


def _base(b, off):
    return _x(b) if off == 0 else (1, U, 8)


def _ld(d, b, off=0, size=8):
    if size == 8:
        return _addr(b, off) + [(OPCODES["LOAD"], _x(d), ((0, 3, 8), _base(b, off)))]
    return _addr(b, off) + [(OPCODES["LOAD"], (1, 0x200, size), ((0, 3, 8), _base(b, off))),
                            (OPCODES["INT_ZEXT"], _x(d), ((1, 0x200, size),))]


def _st(s, b, off=0, size=8):
    return _addr(b, off) + [(OPCODES["STORE"], None, ((0, 3, 8), _base(b, off), _x(s, size)))]


def _mov(d, s):
    return [(OPCODES["COPY"], _x(d), (_x(s),))]


MOV_X21_LR, MOV_X19_X0, LDR_X20_X19, MOV_X0_X20, MOV_LR_X21 = 0xAA1E03F5, 0xAA0003F3, 0xF9400274, 0xAA1403E0, 0xAA1503FE
STR_X2_X0, STR_X3_X1, LDR_X0_X1, LDR_X8_X1, MOV_X0_X8 = 0xF9000002, 0xF9000023, 0xF9400020, 0xF9400028, 0xAA0803E0
LDR_X8_X0, LDR_X9_X1, ADD_X0_X8_X9, RET = 0xF9400008, 0xF9400029, 0x8B090100, 0xD65F03C0
STR_X2_X0_16, STR_W2_X0_4, LDR_W0_X1, LDR_W8_X1 = 0xF9000802, 0xB9000402, 0xB9400020, 0xB9400028
LDR_X9_X0_8, STR_X2_X8, LDR_X0_X9, LDR_X10_X9, MOV_X0_X10 = 0xF9400409, 0xF9000102, 0xF9400120, 0xF940012A, 0xAA0A03E0
SUB_SP_16, MOV_X19_SP, MOV_X0_X19, ADD_SP_16 = 0xD10043FF, 0x910003F3, 0xAA1303E0, 0x910043FF
LDRB_W3_X0_8, STR_X2_X0_X3, MOV_X9_G, STR_X2_X9 = 0x39402003, 0xF8237802, 0xD2830009, 0xF9000122
ADD_X8_X0_32, MOV_X0_X9 = 0x91008008, 0xAA0903E0
G = 0x7100001800  # a global in the image's writable data (pcode_emu.BASE + 0x1800; MOV_X9_G's P-code says so)
CALLEE, CALLEE2 = 0x100, 0x140  # every call goes to one of these offsets from the function's start (outside it)
OPS = {MOV_X21_LR: _mov(21, 30), MOV_X19_X0: _mov(19, 0), LDR_X20_X19: _ld(20, 19), MOV_X0_X20: _mov(0, 20),
       MOV_LR_X21: _mov(30, 21), STR_X2_X0: _st(2, 0), STR_X3_X1: _st(3, 1), LDR_X0_X1: _ld(0, 1),
       LDR_X8_X1: _ld(8, 1), MOV_X0_X8: _mov(0, 8), LDR_X8_X0: _ld(8, 0), LDR_X9_X1: _ld(9, 1),
       ADD_X0_X8_X9: [(OPCODES["INT_ADD"], _x(0), (_x(8), _x(9)))],
       STR_X2_X0_16: _st(2, 0, 16), STR_W2_X0_4: _st(2, 0, 4, 4), LDR_W0_X1: _ld(0, 1, 0, 4),
       LDR_W8_X1: _ld(8, 1, 0, 4), LDR_X9_X0_8: _ld(9, 0, 8), STR_X2_X8: _st(2, 8), LDR_X0_X9: _ld(0, 9),
       LDR_X10_X9: _ld(10, 9), MOV_X0_X10: _mov(0, 10), MOV_X0_X19: _mov(0, 19),
       LDRB_W3_X0_8: _ld(3, 0, 8, 1),
       STR_X2_X0_X3: [(OPCODES["INT_LEFT"], (1, 0x300, 8), (_x(3), _c(3))),
                      (OPCODES["INT_ADD"], (1, 0x300, 8), (_x(0), (1, 0x300, 8))),
                      (OPCODES["STORE"], None, ((0, 3, 8), (1, 0x300, 8), _x(2)))],
       MOV_X9_G: [(OPCODES["COPY"], _x(9), (_c(G),))], STR_X2_X9: _st(2, 9),
       ADD_X8_X0_32: [(OPCODES["INT_ADD"], _x(8), (_x(0), _c(32)))], MOV_X0_X9: _mov(0, 9)}


def _frame_ops():
    """The instructions that read or write sp (its register offset is the emulator's, known once imported)."""
    sp = (2, pcode_emu.SP, 8)
    OPS[SUB_SP_16] = [(OPCODES["INT_ADD"], sp, (sp, _c(-16)))]
    OPS[ADD_SP_16] = [(OPCODES["INT_ADD"], sp, (sp, _c(16)))]
    OPS[MOV_X19_SP] = [(OPCODES["COPY"], _x(19), (sp,))]


def bl(at: int, to: int = CALLEE) -> int:
    """bl from offset `at` to `to`."""
    return 0x94000000 | ((to - at) // 4)


def calls(*ws):
    """The words with a bl placed at each None (to CALLEE) and each 2 (to CALLEE2)."""
    return [bl(4 * i) if w is None else bl(4 * i, CALLEE2) if w == 2 else w for i, w in enumerate(ws)]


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
    # the review of #830:
    ("B1 a store to p+16 moved across a load from q",   # p[2] = v; return *q
     [STR_X2_X0_16, LDR_X0_X1, RET],
     [LDR_X8_X1, STR_X2_X0_16, MOV_X0_X8, RET], "x64"),
    ("B2 a 32-bit store to p+4 moved across a 32-bit load from q",   # p->b = v; return q->a
     [STR_W2_X0_4, LDR_W0_X1, RET],
     [LDR_W8_X1, STR_W2_X0_4, MOV_X0_X8, RET], "x32"),
    ("B3 a store through this->a moved across a load through this->b",   # *this->a = v; return *this->b
     [LDR_X8_X0, LDR_X9_X0_8, STR_X2_X8, LDR_X0_X9, RET],
     [LDR_X8_X0, LDR_X9_X0_8, LDR_X10_X9, STR_X2_X8, MOV_X0_X10, RET], "x64"),
    ("B7 a local passed to one call, read after a second call against before it",   # f(&v); g(); return v
     calls(MOV_X21_LR, SUB_SP_16, MOV_X19_SP, MOV_X0_X19, None, 2, LDR_X20_X19, ADD_SP_16, MOV_X0_X20,
           MOV_LR_X21, RET),
     calls(MOV_X21_LR, SUB_SP_16, MOV_X19_SP, MOV_X0_X19, None, LDR_X20_X19, 2, ADD_SP_16, MOV_X0_X20,
           MOV_LR_X21, RET), "x64"),
    # the review of #838:
    ("T1 an indexed store p[i] = v (i a byte read from p, not masked) moved across a load from q",
     [LDRB_W3_X0_8, STR_X2_X0_X3, LDR_X0_X1, RET],
     [LDRB_W3_X0_8, LDR_X8_X1, STR_X2_X0_X3, MOV_X0_X8, RET], "x64"),
    ("T2 a store to a global the function addresses directly moved across a load from p",   # g = v; return *p
     [MOV_X9_G, STR_X2_X9, LDR_X0_X1, RET],
     [MOV_X9_G, LDR_X8_X1, STR_X2_X9, MOV_X0_X8, RET], "x64"),
    ("T4 a store through an address built with add (x8 = p + 32) moved across a load from q",
     [ADD_X8_X0_32, STR_X2_X8, LDR_X0_X1, RET],
     [ADD_X8_X0_32, LDR_X9_X1, STR_X2_X8, MOV_X0_X9, RET], "x64"),
]
# (name, original, reordering that changes nothing, result kind)
SAME = [
    ("two loads swapped", [LDR_X8_X0, LDR_X9_X1, ADD_X0_X8_X9, RET], [LDR_X9_X1, LDR_X8_X0, ADD_X0_X8_X9, RET], "x64"),
    ("two member loads swapped",   # return this->a + this->b: no store, so no aliasing matters
     [LDR_X8_X0, LDR_X9_X0_8, ADD_X0_X8_X9, RET], [LDR_X9_X0_8, LDR_X8_X0, ADD_X0_X8_X9, RET], "x64"),
]
A = 0x7100000000  # pcode_emu.BASE: the function's address
INPUTS = 6  # port_lift.INPUTS (not imported: port_lift needs the dump's tools); test_inputs_match_the_oracle checks


class _Image:
    def __init__(self, code: bytes):
        base = pcode_emu.BASE
        self.data = code.ljust(0x1000, b"\0")
        self.text = (base, base + 0x1000)
        self.end = base + 0x1000
        self.bss_end = base + 0x2000
        self.rw = (base + 0x1000, base + 0x2000)
        self.fixed = frozenset()


def _code(words) -> bytes:
    return b"".join(w.to_bytes(4, "little") for w in words)


def machine(code: bytes, seed, ovr, track=True):
    base, size = pcode_emu.BASE, len(code)
    db = {"ops": OPS, "userops": {}, "opcodes": OPCODES}
    m = pcode_emu.Machine(db, _Image(code), seed, lambda a: base <= a < base + size,
                          lambda a: int.from_bytes(code[a - base:a - base + 4], "little"), None,
                          lambda t: None, lambda t: None, {}, (), ovr, track)
    m.setup()
    m.arg_slots = 0
    return m


def run(words, seed, ovr):
    m = machine(_code(words), seed, ovr)
    m.run(pcode_emu.BASE)
    return m


class _Img:
    relocs: dict = {}
    rodata = (0, 0)

    @staticmethod
    def in_text(off):
        return 0 <= off < 0x1000


class _Orig:
    img = _Img()

    def __init__(self, code: bytes):
        self.code = code
        self.sizes = {A: len(code)}

    def function(self, a):
        return self.code


class _Facts:
    @staticmethod
    def facts(a):
        return None


class Oracle:
    """What equiv_test.hardened_rounds asks of port_lift.Oracle: the original's inputs kept (the oracle's
    port_lift.INPUTS seeds, which it always runs; no search, no repairs), a machine set up for an input, and a run
    of the original on one."""

    def __init__(self, words):
        self.words = words
        self.orig = _Orig(_code(words))
        self.af = _Facts()
        self.preset_orig, self.dicts, self.image_word = {}, {}, None
        self.runs = [(seed, {}, run(words, seed, {})) for seed in range(INPUTS)]

    def originals(self, a):
        return self.runs

    def machine(self, seed, inside, word, lift, preset, dictionary=(), overrides=None, track=False, addr=None):
        return machine(self.orig.code, seed, overrides or {}, track)

    def run_original(self, a, seed, ovr):
        return run(self.words, seed, ovr)


def judge(a, b, ret, hardened: bool = True) -> tuple[str, str]:
    """(verdict, detail) of the mutant `b` against the original `a`: 'fail' when an input differs, else
    production's coverage_verdict. `hardened`: production's rounds (equiv_test.hardened_rounds); without them, the
    inputs alone as before 2026-12-01, and 'pass' whenever nothing differed."""
    oracle = Oracle(a)
    if hardened:
        equiv_test.hardened_rounds(oracle, A)
    agreed = []
    for seed, ovr, mo in oracle.runs:
        try:
            d = pcode_emu.compare(mo, run(b, seed, ovr), ret)
        except pcode_emu.Inconclusive:
            continue
        if d and not d.startswith("skip"):
            return "fail", f"input {seed} {sorted(map(str, ovr))}: {d}"
        if not d:
            agreed.append((seed, ovr, mo))
    if not hardened:
        return "pass", ""
    return equiv_test.coverage_verdict(oracle.orig.code, A, agreed, "", equiv_test.ALIAS_STATS.get(A))


@unittest.skipIf(pcode_emu is None, "pyelftools or capstone is not installed")
class StatementOrder(unittest.TestCase):
    def setUp(self):
        self.saved = dict(pcode_emu.OPNAMES)
        pcode_emu.set_opcodes(OPCODES)
        _frame_ops()

    def tearDown(self):
        pcode_emu.OPNAMES.clear()
        pcode_emu.OPNAMES.update(self.saved)

    def test_every_mutant_is_rejected(self):
        for name, a, b, ret in MUTANTS:
            with self.subTest(name):
                v, d = judge(a, b, ret)
                self.assertEqual(v, "fail", f"{name}: {v} {d}")

    def test_the_rounds_before_2026_12_01_missed_them(self):
        # (what the calibration is for: the plain inputs alone pass every one of these mutants)
        for name, a, b, ret in MUTANTS:
            with self.subTest(name):
                self.assertEqual(judge(a, b, ret, hardened=False)[0], "pass", name)

    def test_a_reordering_that_changes_nothing_still_passes(self):
        for name, a, b, ret in SAME:
            with self.subTest(name):
                self.assertEqual(judge(a, b, ret), ("pass", ""), name)

    def test_inputs_match_the_oracle(self):
        try:
            import port_lift
        except ImportError:
            self.skipTest("port_lift does not import here")
        self.assertEqual(INPUTS, port_lift.INPUTS)

    def test_the_original_against_itself(self):
        for name, a, _, ret in MUTANTS + SAME:
            with self.subTest(name):
                self.assertEqual(judge(a, a, ret), ("pass", ""), name)


if __name__ == "__main__":
    unittest.main()
