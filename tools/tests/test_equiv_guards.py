"""tools/equiv_test.py's reach into guarded statics (2026-12-05), with no game data.

A tiny function with a guarded static, hand-assembled as tools/tests/test_equiv_calibration.py assembles its corpus
(the P-code of each instruction written here): the guard checked with an acquire load, __cxa_guard_acquire, the
static set, __cxa_guard_release, then the static read. The guard lies where .bss would, so the seed's words fill it
and its state falls as the seed's bytes do: from seeds on which it reads as set (as a guard checked late in a large
function does, past the words the sweep sets), the static's construction never ran before the guard inputs.
These tests hold that both of the guard's states are generated, that the runtime calls are modelled the same way in
every run, that a difference on the construction path is a `fail` and not hidden (as are drafts that ignore acquire's
result, skip the release or the __cxa_atexit call, or call another function in acquire's place), and that a static with no
address in the original is reported before any input runs (the stall of 0x7100e68f44's draft).
"""

import unittest

from tools.tests import _path  # noqa: F401

try:
    import pcode_emu
    import equiv_test
    import capstone  # noqa: F401
    from tools.tests import test_equiv_calibration as cal
except ImportError:  # pyelftools or capstone missing
    pcode_emu = None

OPCODES = {"COPY": 1, "LOAD": 2, "STORE": 3, "BRANCH": 4, "CBRANCH": 5, "BRANCHIND": 6, "CALL": 7, "CALLIND": 8,
           "CALLOTHER": 9, "RETURN": 10, "INT_EQUAL": 11, "INT_NOTEQUAL": 12, "INT_ZEXT": 17, "INT_ADD": 19}
A = 0x7100000000          # the function (pcode_emu.BASE)
G = A + 0x1800            # its guard (writable data past the image's bytes: the seed's words, as .bss)
ACQUIRE, RELEASE = 0x100, 0x140   # the two runtime calls, as offsets from the function (imports)
ATEXIT, OTHER = 0x180, 0x1C0      # __cxa_atexit, and a function that is no part of the runtime
FLAG = (1, 0x400, 1)


def _x(n, size=8):
    return (2, 0x4000 + 8 * n, size)


def _cbranch(test, reg, off):
    """cbz/cbnz w<reg> to `off` bytes from the instruction."""
    return [(OPCODES[test], FLAG, (_x(reg, 4), (0, 0, 4))), (OPCODES["CBRANCH"], None, ((4, off, 8), FLAG))]


MOV_X21_LR, MOV_LR_X21, RET, MOV_X0_X19 = 0xAA1E03F5, 0xAA1503FE, 0xD65F03C0, 0xAA1303E0
ADRP_X19, ADD_X19_800, LDARB_W8_X19 = 0xB0000013, 0x91200273, 0x08DFFE68   # x19 = G; w8 = the guard's byte
CBNZ_W8_32, CBZ_W0_20 = 0x35000108, 0x340000A0                             # (both to the static's read)
CBNZ_W8_36, CBZ_W0_24 = 0x35000128, 0x340000C0                             # (the same, one instruction later)
MOVZ_X2_5, MOVZ_X2_6, STR_X2_X19_8, LDR_X0_X19_8 = 0xD28000A2, 0xD28000C2, 0xF9000662, 0xF9400660
NOP = 0xD503201F                                   # (a word that changes nothing the comparison sees: x9 = x9)
OPS = {MOV_X21_LR: [(1, _x(21), (_x(30),))], MOV_LR_X21: [(1, _x(30), (_x(21),))], MOV_X0_X19: [(1, _x(0), (_x(19),))],
       NOP: [(1, _x(9), (_x(9),))],
       CBNZ_W8_36: _cbranch("INT_NOTEQUAL", 8, 36), CBZ_W0_24: _cbranch("INT_EQUAL", 0, 24),
       ADD_X19_800: [(OPCODES["INT_ADD"], _x(19), (_x(19), (0, 0x800, 8)))],
       LDARB_W8_X19: [(OPCODES["LOAD"], (1, 0x200, 1), ((0, 3, 8), _x(19))),
                      (OPCODES["INT_ZEXT"], _x(8), ((1, 0x200, 1),))],
       CBNZ_W8_32: _cbranch("INT_NOTEQUAL", 8, 32), CBZ_W0_20: _cbranch("INT_EQUAL", 0, 20),
       MOVZ_X2_5: [(1, _x(2), ((0, 5, 8),))], MOVZ_X2_6: [(1, _x(2), ((0, 6, 8),))],
       STR_X2_X19_8: [(OPCODES["INT_ADD"], (1, 0x100, 8), (_x(19), (0, 8, 8))),
                      (OPCODES["STORE"], None, ((0, 3, 8), (1, 0x100, 8), _x(2)))],
       LDR_X0_X19_8: [(OPCODES["INT_ADD"], (1, 0x100, 8), (_x(19), (0, 8, 8))),
                      (OPCODES["LOAD"], _x(0), ((0, 3, 8), (1, 0x100, 8)))]}


def bl(at: int, to: int) -> int:
    return 0x94000000 | ((to - at) // 4)


def guarded(value_word: int = MOVZ_X2_5, acquire: int = ACQUIRE, check: bool = True, release: bool = True,
            atexit: bool | None = None) -> list[int]:
    """`static long s = 5; return s;` as Clang lays out a guarded static: the fast path's check, then acquire,
    the construction and release, then the read both paths share. The drafts the tests reject: `acquire` another
    callee in its place, `check` False (acquire's result ignored), `release` False (no release); `atexit` True puts a
    __cxa_atexit call after the construction (a static with a destructor), False leaves the same slot empty."""
    late = [] if atexit is None else [bl(40, ATEXIT) if atexit else NOP]
    return [MOV_X21_LR, ADRP_X19, ADD_X19_800, LDARB_W8_X19,                      # 0..12: the guard's check
            CBNZ_W8_36 if late else CBNZ_W8_32,                                   # 16
            MOV_X0_X19, bl(24, acquire),                                          # 20..24: acquire
            (CBZ_W0_24 if late else CBZ_W0_20) if check else NOP,                 # 28
            value_word, STR_X2_X19_8, *late, MOV_X0_X19,                          # 32..: construct
            bl(44 + 4 * len(late), RELEASE) if release else NOP,                  # release
            LDR_X0_X19_8, MOV_LR_X21, RET]                                        # the read


SLOW = {A + 32, A + 36, A + 40, A + 44}   # the construction path


def imports(t):
    return {A + ACQUIRE: "__cxa_guard_acquire", A + RELEASE: "__cxa_guard_release", A + ATEXIT: "__cxa_atexit",
            A + OTHER: "fn_other"}.get(t)


def machine(code: bytes, seed, ovr, track=True):
    db = {"ops": {**cal.OPS, **OPS}, "userops": {}, "opcodes": OPCODES}
    m = pcode_emu.Machine(db, cal._Image(code), seed, lambda a: A <= a < A + len(code),
                          lambda a: int.from_bytes(code[a - A:a - A + 4], "little"), None, imports, lambda t: None,
                          {}, (), ovr, track)
    m.setup()
    m.arg_slots = 0
    return m


def run(words, seed, ovr):
    m = machine(cal._code(words), seed, ovr)
    m.run(A)
    return m


class Oracle(cal.Oracle):
    """test_equiv_calibration's stand-in for port_lift.Oracle, on this module's machine."""

    def __init__(self, words, set_only: bool = False):
        self.words = words
        self.orig = cal._Orig(cal._code(words))
        self.af = cal._Facts()
        self.preset_orig, self.dicts, self.image_word = {}, {}, None
        self.runs = [(seed, {}, run(words, seed, {})) for seed in range(64 if set_only else cal.INPUTS)]
        if set_only:   # (the first seeds on which the guard reads as set, as a late guard of a large function does)
            self.runs = [r for r in self.runs if not SLOW & r[2].visited][:cal.INPUTS]
        self.deadline, self.over = None, None

    def machine(self, seed, inside, word, lift, preset, dictionary=(), overrides=None, track=False, addr=None):
        return machine(self.orig.code, seed, overrides or {}, track)

    def run_original(self, a, seed, ovr):
        return run(self.words, seed, ovr)

    def out_of_time(self, phase):
        return False


def mutable(w):
    return True


def with_guard_inputs(oracle) -> None:
    """What more_inputs adds for the guards: guard_inputs() from the first GUARD_BASES runs, and the races of the
    all-clear ones (kept whatever they cover: here every input is compared)."""
    guards = equiv_test.guard_addresses(oracle, A, oracle.runs)
    for seed, ovr, base in list(oracle.runs[:equiv_test.GUARD_BASES]):
        for o, clear in equiv_test.guard_inputs(base, ovr, guards, mutable):
            m = run(oracle.words, seed, o)
            oracle.runs.append((seed, o, m))
            if clear:
                oracle.runs += [(seed, r, run(oracle.words, seed, r)) for r in equiv_test.race_inputs(m, o)]


def judge(a, b, guards: bool = True, set_only: bool = False):
    """test_equiv_calibration.judge on the guarded function: 'fail' when an input differs, else coverage_verdict;
    `guards`: with the guard inputs (without: the inputs before 2026-12-05); `set_only`: from the seeds on which the
    guard reads as set only."""
    oracle = Oracle(a, set_only)
    if guards:
        with_guard_inputs(oracle)
    equiv_test.hardened_rounds(oracle, A)
    agreed = []
    for seed, ovr, mo in oracle.runs:
        d = pcode_emu.compare(mo, run(b, seed, ovr), "x64")
        if d and not d.startswith("skip"):
            return "fail", f"input {seed} {sorted(map(str, ovr))}: {d}"
        if not d:
            agreed.append((seed, ovr, mo))
    return equiv_test.coverage_verdict(oracle.orig.code, A, agreed, "", equiv_test.ALIAS_STATS.get(A))


@unittest.skipIf(pcode_emu is None, "pyelftools or capstone is not installed")
class Guards(unittest.TestCase):
    def setUp(self):
        self.saved = dict(pcode_emu.OPNAMES), pcode_emu.RUNTIME_CALLS
        pcode_emu.set_opcodes(OPCODES)
        pcode_emu.RUNTIME_CALLS = equiv_test.RUNTIME_CALLS

    def tearDown(self):
        pcode_emu.OPNAMES.clear()
        pcode_emu.OPNAMES.update(self.saved[0])
        pcode_emu.RUNTIME_CALLS = self.saved[1]

    def test_both_states_of_each_guard_are_generated(self):
        oracle = Oracle(guarded(), set_only=True)
        self.assertGreaterEqual(len(oracle.runs), equiv_test.GUARD_BASES)
        self.assertEqual(equiv_test.guard_addresses(oracle, A), [G])   # (the acquire load's address)
        seed, ovr, base = oracle.runs[0]
        self.assertEqual(list(base.acquire_loads), [G])                 # (and as the run read it)
        # a guard the straight scan loses (its address formed in a way it does not follow) comes from the runs
        blind = type("O", (), {"orig": type("Orig", (), {"function": staticmethod(lambda a: b"")})})
        self.assertEqual(equiv_test.guard_addresses(blind, A, oracle.runs), [G])
        inputs = equiv_test.guard_inputs(base, ovr, [G], mutable)
        self.assertEqual([clear for _, clear in inputs], [True, False])
        (clear, _), (set_, _) = inputs
        self.assertEqual(clear[("m", G)] & 0xFF, 0)
        self.assertEqual(set_[("m", G)] & 0xFF, 1)
        self.assertEqual(clear[("m", G)] >> 8, equiv_test.whole_word(base, G) >> 8)   # (the rest of the word kept)
        slow, fast = run(guarded(), seed, clear), run(guarded(), seed, set_)
        self.assertTrue(SLOW <= slow.visited)
        self.assertFalse(SLOW & fast.visited)
        # each guard alone too, once there are two
        self.assertEqual(len(equiv_test.guard_inputs(base, ovr, [G, G + 0x10], mutable)), 4)

    def test_races_and_resets_from_the_all_clear_run(self):
        oracle = Oracle(guarded(), set_only=True)
        seed, ovr, base = oracle.runs[0]
        clear, _ = equiv_test.guard_inputs(base, ovr, [G], mutable)[0]
        m = run(guarded(), seed, clear)
        self.assertEqual(m.guard_log, [(1, G, 0)])
        self.assertEqual(m.release_log, [(2, G)])
        race, reset = equiv_test.race_inputs(m, clear)
        self.assertEqual(race, {**clear, ("c", 1): 0})
        self.assertEqual(reset, {**clear, ("w", (2, G)): clear[("m", G)] & ~0xFF})
        lost = run(guarded(), seed, race)
        self.assertEqual((lost.guard_log, lost.release_log), ([(1, G, 0)], []))   # (no construction: skipped)
        self.assertFalse({A + 32, A + 36} & lost.visited)
        self.assertEqual(run(guarded(), seed, reset).load(G, 1), 0)   # (the callee's write after the release)

    def test_acquire_and_release_are_modelled(self):
        m = machine(cal._code(guarded()), 0, {})
        m.store(G, 1, 0)
        m.set_reg(pcode_emu.X0, 8, G)
        m.call(A + ACQUIRE)
        self.assertEqual(m.x(0), 1)                       # clear: this thread initialises
        m.set_reg(pcode_emu.X0, 8, G)
        m.call(A + RELEASE)
        self.assertEqual(m.load(G, 1), 1)                 # release sets the guard
        m.set_reg(pcode_emu.X0, 8, G)
        m.call(A + ACQUIRE)
        self.assertEqual(m.x(0), 0)                       # set: nothing to do
        self.assertEqual([(n, g, b) for n, g, b in m.guard_log], [(1, G, 0), (3, G, 1)])
        self.assertEqual(sum(1 for (e, _) in m.events if e[0] == "call"), 3)   # (each still a call event)
        # another thread finished first: the guard set, 0 returned
        m = machine(cal._code(guarded()), 0, {("c", 1): 0})
        m.store(G, 1, 0)
        m.set_reg(pcode_emu.X0, 8, G)
        m.call(A + ACQUIRE)
        self.assertEqual((m.x(0), m.load(G, 1)), (0, 1))
        # an override of any other value does not make acquire's result an input
        m = machine(cal._code(guarded()), 0, {("c", 1): 7})
        m.store(G, 1, 0)
        m.set_reg(pcode_emu.X0, 8, G)
        m.call(A + ACQUIRE)
        self.assertEqual(m.x(0), 1)

    def test_modelled_alike_in_both_runs(self):
        # the same input on two copies of the function: the same events, the construction path's included
        oracle = Oracle(guarded())
        with_guard_inputs(oracle)
        slow = [(s, o) for s, o, m in oracle.runs if SLOW <= m.visited]
        self.assertTrue(slow)
        for seed, ovr in slow:
            self.assertEqual(pcode_emu.compare(run(guarded(), seed, ovr), run(guarded(), seed, ovr), "x64"), "")

    def test_without_the_model_the_runtime_calls_are_inputs(self):
        pcode_emu.RUNTIME_CALLS = {}
        m = machine(cal._code(guarded()), 0, {("c", 1): 7})
        m.store(G, 1, 0)
        m.set_reg(pcode_emu.X0, 8, G)
        m.call(A + ACQUIRE)
        self.assertEqual(m.x(0), 7)

    def test_the_function_against_itself_passes_with_full_coverage(self):
        self.assertEqual(judge(guarded(), guarded()), ("pass", ""))

    def test_a_difference_on_the_construction_path_fails(self):
        for set_only in (False, True):
            v, d = judge(guarded(), guarded(MOVZ_X2_6), set_only=set_only)
            self.assertEqual(v, "fail", d)
            self.assertIn("__cxa_guard_release", d)   # (the construction's store, compared at the release)

    def test_a_draft_that_ignores_acquires_result_fails_on_the_lost_race(self):
        # (only the input where another thread finished first, ("c", 1) == 0, tells them apart: the original reads
        # the static at once, the draft constructs it again and releases a guard it does not hold)
        v, d = judge(guarded(), guarded(check=False))
        self.assertEqual(v, "fail", d)
        self.assertIn("('c', 1)", d)

    def test_a_draft_that_skips_the_release_fails(self):
        v, d = judge(guarded(), guarded(release=False))
        self.assertEqual(v, "fail", d)

    def test_a_draft_that_calls_another_function_in_place_of_acquire_fails(self):
        v, d = judge(guarded(), guarded(acquire=OTHER))
        self.assertEqual(v, "fail", d)
        self.assertIn("__cxa_guard_acquire", d)

    def test_a_draft_that_skips_the_atexit_registration_fails(self):
        # (the test's __cxa_atexit is an import; the binary's is a stub at RUNTIME["__cxa_atexit"], the key
        # RUNTIME_CALLS gives it: the same model under either key)
        pcode_emu.RUNTIME_CALLS = {**equiv_test.RUNTIME_CALLS, ("import", "__cxa_atexit"): "atexit"}
        self.assertEqual(judge(guarded(atexit=True), guarded(atexit=True)), ("pass", ""))
        v, d = judge(guarded(atexit=True), guarded(atexit=False))
        self.assertEqual(v, "fail", d)

    def test_an_unresolved_static_is_judged_before_any_input_runs(self):
        # (the stall of 2026-12-05: a static with no address in the original was reported only by the comparison,
        # after the whole input search and the hardened rounds; now judge() says it first, without running anything)
        lo = type("Lo", (), {"functions": {A: (0x100, 64)}, "unresolved": {0x110: ["f()::s_kinds"]}})()
        oracle = type("O", (), {"retry_runs": {}, "deadline": None, "over": None})()

        def never(*_):
            raise AssertionError("an input ran")
        saved = equiv_test.load, equiv_test.more_inputs, equiv_test.hardened_rounds, equiv_test.SIGNATURES.get(A)
        equiv_test.load = lambda ctx, obj, a: (lo, [])
        equiv_test.more_inputs = equiv_test.hardened_rounds = never
        equiv_test.SIGNATURES[A] = ("x64", ())
        try:
            self.assertEqual(equiv_test.judge(None, oracle, None, A, ""),
                             ("inconclusive", "unresolved f()::s_kinds"))
        finally:
            equiv_test.load, equiv_test.more_inputs, equiv_test.hardened_rounds = saved[:3]
            if saved[3] is None:
                equiv_test.SIGNATURES.pop(A, None)
            else:
                equiv_test.SIGNATURES[A] = saved[3]

    def test_before_the_guard_inputs_it_was_not_seen(self):
        # (from seeds that read the guard as set, without the guard inputs: no fail, the construction never ran)
        v, d = judge(guarded(), guarded(MOVZ_X2_6), guards=False, set_only=True)
        self.assertEqual(v, "inconclusive", d)
        self.assertIn("instructions ran", d)
        self.assertEqual(judge(guarded(), guarded(), set_only=True), ("pass", ""))


if __name__ == "__main__":
    unittest.main()
