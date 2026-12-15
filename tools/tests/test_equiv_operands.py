"""tools/equiv_test.py's operand phase and pcode_emu.int_compare (#1183): compares the input search did not see,
sides placed where an input holds them at any byte offset, and the phase's gate. Synthetic words only."""
import unittest
import unittest.mock

from tools.tests import _path  # noqa: F401
import equiv_test
import pcode_emu

try:
    import port_lift
except Exception:  # pragma: no cover
    port_lift = None


def words(*ws):
    return b"".join(w.to_bytes(4, "little") for w in ws)


REGS = {0: 0x1122334455667788, 1: 0x00000000_0A0B0C0D, 2: 0x10, 9: 0x2A, 21: 0x7000, 31: 0x5FFF0}


class IntCompare(unittest.TestCase):
    """The sides of the compares Machine.compares leaves out (encodings checked against capstone)."""

    def ic(self, w):
        return pcode_emu.int_compare(w, REGS.get)

    def test_an_immediate(self):
        self.assertEqual(self.ic(0x7100053F), (0x2A, 1, 4))                     # cmp w9, #1

    def test_cmn_compares_with_the_negated_immediate(self):
        self.assertEqual(self.ic(0xB100101F), (0x1122334455667788, (1 << 64) - 4, 8))   # cmn x0, #4

    def test_an_immediate_against_the_stack_pointer(self):
        self.assertEqual(self.ic(0xF10043FF), (0x5FFF0, 0x10, 8))                # cmp sp, #0x10

    def test_ccmp_with_a_register_and_with_an_immediate(self):
        self.assertEqual(self.ic(0xFA551000), (0x1122334455667788, 0x7000, 8))   # ccmp x0, x21, #0, ne
        self.assertEqual(self.ic(0x7A430824), (0x0A0B0C0D, 3, 4))                # ccmp w1, #3, #4, eq
        self.assertEqual(self.ic(0x3A410820), (0x0A0B0C0D, 0xFFFFFFFF, 4))       # ccmn w1, #1, #0, eq

    def test_shifted_and_extended_registers(self):
        self.assertEqual(self.ic(0xEB020C3F), (0x0A0B0C0D, 0x80, 8))             # cmp x1, x2, lsl #3
        self.assertEqual(self.ic(0x6B82103F), (0x0A0B0C0D, 1, 4))                # cmp w1, w2, asr #4
        self.assertEqual(self.ic(0xEB21401F), (0x1122334455667788, 0x0A0B0C0D, 8))   # cmp x0, w1, uxtw

    def test_what_machine_compares_records_and_other_words_are_none(self):
        for w in (0xEB01001F,     # cmp x0, x1: Machine.compares has it
                  0x91000420,     # add x0, x1, #1 (no flags)
                  0x9240001F):    # and sp, x0, #1 (no flags)
            self.assertIsNone(self.ic(w), hex(w))

    def test_subs_that_keeps_its_result_counts_as_a_compare(self):
        self.assertEqual(self.ic(0xF1000420), (0x0A0B0C0D, 1, 8))                # subs x0, x1, #1
        self.assertEqual(self.ic(0x6B010008), (0x55667788, 0x0A0B0C0D, 4))       # subs w8, w0, w1

    def test_bit_tests_flip_what_decides_them(self):
        regs = {**REGS, 8: 0x2B}
        ic = lambda w: pcode_emu.int_compare(w, regs.get)  # noqa: E731
        self.assertEqual(ic(0x7200011F), (0x2B, 0x2A, 4))                        # tst w8, #1: the bit cleared
        self.assertEqual(ic(0x72001D09), (0x2B, 0x00, 4))                        # ands w9, w8, #0xff: all cleared
        self.assertEqual(ic(0x7201001F), (0x55667788, 0x55667788 | 1 << 31, 4))  # tst w0, #0x80000000: set
        self.assertEqual(ic(0xEA01001F), (0x1122334455667788, 0x1122334455667788 & ~0x0A0B0C0D, 8))  # tst x0, x1
        self.assertEqual(ic(0xF240081F), (0x1122334455667788, 0x1122334455667789, 8))   # tst x0, #7: bit 0 set

    def test_bitmask_immediates(self):
        self.assertEqual(pcode_emu.bitmask_immediate(0, 0, 0, 32), 1)
        self.assertEqual(pcode_emu.bitmask_immediate(0, 0, 7, 32), 0xFF)
        self.assertEqual(pcode_emu.bitmask_immediate(0, 1, 0, 32), 0x80000000)
        self.assertEqual(pcode_emu.bitmask_immediate(1, 0, 2, 64), 7)
        self.assertEqual(pcode_emu.bitmask_immediate(0, 0, 0x3C, 64), 0x5555555555555555)   # 01 replicated
        self.assertIsNone(pcode_emu.bitmask_immediate(0, 0, 0x3F, 32))

    def test_branches_that_test_a_register(self):
        self.assertEqual(self.ic(0xB4000040), (0x1122334455667788, 0, 8))        # cbz x0, #8
        self.assertEqual(self.ic(0x35000041), (0x0A0B0C0D, 0, 4))                # cbnz w1, #8
        self.assertEqual(self.ic(0x36000041), (0x0A0B0C0D, 0x0A0B0C0C, 4))       # tbz w1, #0, #8
        self.assertEqual(self.ic(0x37280049), (0x2A, 0x0A, 4))                   # tbnz w9, #5, #8
        self.assertEqual(self.ic(0xB7F80042), (0x10, 0x10 | 1 << 63, 8))         # tbnz x2, #0x3f, #8

    def test_the_cheap_test_lets_every_compare_through(self):
        for w in (0x7100053F, 0xB100101F, 0xF10043FF, 0xFA551000, 0x7A430824, 0x3A410820, 0xEB020C3F, 0x6B82103F,
                  0xEB21401F, 0x2B01001F, 0xB4000040, 0x35000041, 0x36000041, 0xB7F80042, 0x71000508, 0x6B010008,
                  0x7200011F, 0xEA01001F, 0x72001D09, 0xF240081F):
            self.assertTrue(pcode_emu.maybe_int_compare(w), hex(w))
        self.assertFalse(pcode_emu.maybe_int_compare(0x91000420))   # add x0, x1, #1
        self.assertFalse(pcode_emu.maybe_int_compare(0xD503201F))   # nop

    def test_cmn_of_two_registers_is_recorded_here(self):
        self.assertEqual(self.ic(0x2B01001F), (0x55667788, (-0x0A0B0C0D) & 0xFFFFFFFF, 4))   # cmn w0, w1


CMP_W8_5, B_HI, B_NE, BR_X10, NOP = 0x7100151F, 0x54000208, 0x54000041, 0xD61F0140, 0xD503201F


@unittest.skipIf(port_lift is None, "pyelftools or capstone is not installed")
class JumpTableChecks(unittest.TestCase):
    def test_the_bounds_check_by_its_address(self):
        self.assertEqual(equiv_test.jump_table_checks(words(NOP, CMP_W8_5, B_HI, NOP, BR_X10), 0x100), {0x104: 5})

    def test_no_indirect_branch_no_check(self):
        self.assertEqual(equiv_test.jump_table_checks(words(CMP_W8_5, B_HI, NOP), 0x100), {})


class OperandVariants(unittest.TestCase):
    def test_a_side_held_in_a_register_s_high_byte(self):
        # `(a >> 24) == 2` saw 7: x1's byte 3 is set to 2, 3 and 1, the rest left as it was
        got = equiv_test.operand_variants([(7, 2, 4, ())], [(("r", 1), 0x07ABCDEF)])
        self.assertEqual(got, [(("r", 1), 0x02ABCDEF), (("r", 1), 0x03ABCDEF), (("r", 1), 0x01ABCDEF)])

    def test_a_call_result_compared_with_a_register(self):
        # `r != nullptr && r == this` (ccmp): the call's x0 takes this, and one past it either way
        this, r = 0x500000001000, 0x500000002000
        got = equiv_test.operand_variants([(r, this, 8, ())], [(("c", 1), r)])
        self.assertEqual(got[0], (("c", 1), this))

    def test_a_switch_bound_takes_every_index(self):
        got = equiv_test.operand_variants([(9, 5, 4, tuple(range(6)))], [(("r", 1), 0x09000000)])
        self.assertEqual([v for _, v in got], [i << 24 for i in range(6)])

    def test_a_side_computed_by_a_small_subtract(self):
        # `(a >> 24) - 1` against the bound saw 8 where x1's top byte is 9: set off by one
        got = equiv_test.operand_variants([(8, 5, 4, tuple(range(6)))], [(("r", 1), 0x09000000)])
        self.assertIn((("r", 1), 0x01000000), got)    # index 0
        self.assertIn((("r", 1), 0x06000000), got)    # index 5

    def test_exact_bytes_come_before_bytes_a_delta_off(self):
        got = equiv_test.operand_variants([(8, 5, 4, ())], [(("r", 1), 0x09000000), (("m", 0x10), 0x08)])
        self.assertEqual(got[0], (("m", 0x10), 0x05))

    def test_a_zero_side_matches_at_the_lowest_offset_only_and_last(self):
        got = equiv_test.operand_variants([(0, 3, 4, ()), (6, 3, 4, ())], [(("r", 0), 0x0006)])
        self.assertEqual(got[0], (("r", 0), 0x03))
        self.assertTrue(all(v & 0xFF00 == 0 for _, v in got))   # (byte 1, which is 0 too, is left alone)

    def test_a_float_side_is_matched_whole_and_stepped_a_float_either_way(self):
        one, two = pcode_emu.f_to(1.0, 4), pcode_emu.f_to(2.0, 4)
        got = equiv_test.operand_variants([(one, two, 4, (), True)],
                                          [(("r", 100), one), (("m", 0x10), one << 32 | 0x3F00)])
        self.assertEqual(got[0], (("r", 100), two))
        self.assertEqual(len([k for k, _ in got if k == ("r", 100)]), 3)
        self.assertIn((("m", 0x10), two << 32 | 0x3F00), got)       # the high half of the word, the low left alone
        # (no delta and no unaligned offset: a float is not a small count)
        self.assertEqual(len(got), 6)

    def test_a_pointer_tested_for_null_takes_null(self):
        p = 0x500000003000
        got = equiv_test.operand_variants([(p, 0, 8, ())], [(("m", 0x20), p), (("c", 2), 7)])
        self.assertEqual(got[0], (("m", 0x20), 0))

    def test_equal_sides_give_nothing_and_the_limit_holds(self):
        self.assertEqual(equiv_test.operand_variants([(4, 4, 4, ())], [(("r", 0), 4)]), [])
        many = [(i, i + 100, 4, ()) for i in range(1, 60)]
        self.assertEqual(len(equiv_test.operand_variants(many, [(("r", 0), i) for i in range(1, 60)], limit=7)), 7)


class _Run:
    def __init__(self, visited, outcomes, ocompares=(), compares=()):
        self.visited, self.outcomes = set(visited), set(outcomes)
        self.ocompares, self.compares = list(ocompares), list(compares)
        self.read_words, self.read_at, self.calls, self.results, self.out_words = [], {}, 0, [], []

    def peek(self, w, n):
        return 0


class _Image:
    relocs: dict = {}
    rodata = (0, 0)

    @staticmethod
    def in_text(off):
        return False


class _Oracle:
    """`cmp w8, #2; b.ne +8; nop; nop` where w8 = x0 >> 24: x0's top byte 2 runs the third instruction."""
    A = 0x7100000100
    CMP_W8_2 = 0x7100091F
    CODE = words(CMP_W8_2, B_NE, NOP, NOP)

    def __init__(self, base_runs):
        self.runs = list(base_runs)
        self.preset_orig: dict = {}
        self.dicts: dict = {}
        self.image_word = None
        self.tried: list = []
        self.orig = type("O", (), {"sizes": {self.A: 16}, "img": _Image, "function": staticmethod(lambda a: self.CODE)})
        self.af = type("F", (), {"facts": staticmethod(lambda a: type("Facts", (), {"args": frozenset({0})}))})

    def originals(self, a):
        return self.runs

    def out_of_time(self, phase):
        return False

    def machine(self, seed, inside, image_word, lift, preset, dicts, ovr, track, a):
        return type("M", (), {"x": staticmethod(lambda k: ovr.get(("r", k), 0x07000000 if k == 0 else 0))})

    def run_original(self, a, seed, ovr):
        self.tried.append(dict(ovr))
        x0 = ovr.get(("r", 0), 0x07000000)
        top = (x0 >> 24) & 0xFF
        cmp = [(a, top, 2, 4)]
        if top == 2:
            return _Run({a, a + 4, a + 8, a + 12}, {(a + 4, False)}, cmp)
        return _Run({a, a + 4, a + 12}, {(a + 4, True)}, cmp)


@unittest.skipIf(port_lift is None, "pyelftools or capstone is not installed")
class OperandRounds(unittest.TestCase):
    A = _Oracle.A

    def first(self):
        return (0, {}, _Run({self.A, self.A + 4, self.A + 12}, {(self.A + 4, True)}, [(self.A, 7, 2, 4)]))

    def test_the_byte_an_immediate_compare_reads_is_set_and_the_run_kept(self):
        oracle = _Oracle([self.first()])
        self.assertTrue(equiv_test.coverage_incomplete(oracle, self.A))
        self.assertEqual(equiv_test.operand_rounds(oracle, self.A), 1)
        self.assertEqual(oracle.runs[-1][1], {("r", 0): 0x02000000})
        self.assertFalse(equiv_test.coverage_incomplete(oracle, self.A))
        self.assertEqual(equiv_test.operand_rounds(oracle, self.A), 0)     # covered: nothing more is run

    def test_a_hardened_round_s_input_is_never_a_base(self):
        # an alias input changed would still count as one (coverage_verdict), so only plain inputs are bases
        run = self.first()
        oracle = _Oracle([(0, {equiv_test.ALIAS: 1}, run[2]), (0, {pcode_emu.CLOBBER: 1}, run[2])])
        self.assertEqual(equiv_test.operand_rounds(oracle, self.A), 0)
        self.assertEqual(oracle.tried, [])

    def test_a_covered_function_is_not_incomplete(self):
        a = self.A
        oracle = _Oracle([self.first(), (1, {}, _Run({a, a + 4, a + 8, a + 12}, {(a + 4, False)}))])
        self.assertFalse(equiv_test.coverage_incomplete(oracle, a))


class _LinearOracle(_Oracle):
    """`cmp x8, x9; b.ne +8; nop; nop` where x8 = x0 - 1000 and x9 = 40000: a side no input holds the bytes of."""
    def run_original(self, a, seed, ovr):
        self.tried.append(dict(ovr))
        side = (ovr.get(("r", 0), 0x07000000) - 1000) & ((1 << 64) - 1)
        cmp = [(a, side, 40000)]
        if side == 40000:
            return _Run({a, a + 4, a + 8, a + 12}, {(a + 4, False)}, compares=cmp)
        return _Run({a, a + 4, a + 12}, {(a + 4, True)}, compares=cmp)


class LinearVariants(unittest.TestCase):
    def test_a_side_that_moves_with_the_input_is_brought_to_the_other(self):
        before = {0x10: (0x7000 - 1000, 40000, 8)}
        after = {0x10: (0x7000 - 999, 40000, 8)}
        self.assertEqual(equiv_test.linear_variants(before, after, 0x7000), [41000, 41001, 40999])

    def test_a_side_that_moves_the_other_way(self):
        before = {0x10: (5, 100 - 50, 4)}            # y = 100 - input, input 50
        after = {0x10: (5, 100 - 51, 4)}
        self.assertEqual(equiv_test.linear_variants(before, after, 50), [95, 94, 96])

    def test_a_side_that_moves_in_larger_steps_lands_where_the_steps_reach(self):
        # side 4 moving by 2 an input step: 9 cannot be reached, 10 and 8 can
        self.assertEqual(equiv_test.linear_variants({1: (4, 9, 4)}, {1: (6, 9, 4)}, 3), [6, 5])
        # a count times 8 (`lsl x8, x8, #3; cbz x8`): the count brought to 0, and the field in a word's high half
        # (0 + 1 and 0 - 1 are no multiple of 8 away)
        self.assertEqual(equiv_test.linear_variants({1: (0x28, 0, 8)}, {1: (0x30, 0, 8)}, 5), [0])
        self.assertEqual(equiv_test.linear_variants({1: (0x28, 0, 4)}, {1: (0x30, 0, 4)}, 7 | 5 << 32, 1 << 32), [7])

    def test_a_side_that_did_not_move_or_whose_other_side_moved_gives_nothing(self):
        self.assertEqual(equiv_test.linear_variants({1: (4, 9, 4)}, {1: (4, 9, 4)}, 3), [])     # did not move
        self.assertEqual(equiv_test.linear_variants({1: (4, 9, 4)}, {1: (5, 10, 4)}, 3), [])    # both moved
        self.assertEqual(equiv_test.linear_variants({1: (4, 9, 4)}, {}, 3), [])                 # not reached

    def test_solve_step(self):
        self.assertEqual(equiv_test.solve_step(1, -45, 32), -45)
        self.assertEqual(equiv_test.solve_step(-1, -45, 32), 45)
        self.assertEqual(equiv_test.solve_step(8, 16, 64), 2)
        self.assertEqual(equiv_test.solve_step(3, 1, 8), (pow(3, -1, 256) + 128) % 256 - 128)  # 3 * 171 = 1 mod 256
        self.assertIsNone(equiv_test.solve_step(8, 4, 64))
        self.assertIsNone(equiv_test.solve_step(0, 4, 64))

    def test_first_sides_keeps_the_first_compare_at_each_address(self):
        run = _Run((), (), ocompares=[(8, 1, 2, 4), (8, 3, 4, 4)], compares=[(4, 5, 1 << 40)])
        self.assertEqual(equiv_test.first_sides(run, {4, 8}), {4: (5, 1 << 40, 8), 8: (1, 2, 4)})


@unittest.skipIf(port_lift is None, "pyelftools or capstone is not installed")
class LinearProbes(unittest.TestCase):
    def test_an_input_moved_by_one_finds_the_side_that_follows_it(self):
        a = _Oracle.A
        first = _LinearOracle([]).run_original(a, 0, {})
        oracle = _LinearOracle([(0, {}, first)])
        oracle.tried.clear()
        self.assertEqual(equiv_test.operand_rounds(oracle, a), 1)
        self.assertEqual(oracle.runs[-1][1], {("r", 0): 41000})
        self.assertIn({("r", 0): 0x07000001}, oracle.tried)          # the probe came first


class _TracedOracle(_Oracle):
    """A run that makes 5000 distinct accesses: cut at pcode_emu.MAX_TRACE (4096), whole at a longer limit."""
    def run_original(self, a, seed, ovr):
        self.tried.append(dict(ovr))
        r = _Run({a}, set())
        r.traced = {(0x500000000000 + 8 * i, 8, False): None for i in range(min(5000, pcode_emu.MAX_TRACE))}
        r.trace_full = 5000 > pcode_emu.MAX_TRACE
        return r


@unittest.skipIf(port_lift is None, "pyelftools or capstone is not installed")
class LongerTraces(unittest.TestCase):
    A = _Oracle.A

    def test_a_cut_base_is_traced_again_only_when_asked(self):
        oracle = _TracedOracle([])
        oracle.runs = [(0, {}, oracle.run_original(self.A, 0, {}))]
        oracle.tried.clear()
        equiv_test.hardened_rounds(oracle, self.A)
        self.assertFalse(equiv_test.ALIAS_STATS[self.A][3])      # cut: not every way to alias is known
        self.assertEqual(oracle.tried, [])
        equiv_test.hardened_rounds(oracle, self.A, equiv_test.WHOLE_TRACE)
        self.assertTrue(equiv_test.ALIAS_STATS[self.A][3])       # traced again, whole
        self.assertEqual(oracle.tried, [{}])                      # the same input, once
        self.assertEqual(pcode_emu.MAX_TRACE, 4096)               # the limit as it was

    def test_the_alias_stats_say_which_limit_cut_the_trace(self):
        stats = (2, 1, 1, False, equiv_test.WHOLE_TRACE)
        _, d = equiv_test.coverage_verdict(bytes(16), 0x100, [(0, {}, _Run((), ()))] * 4, "", stats)
        self.assertIn(str(equiv_test.WHOLE_TRACE), d)
        _, d = equiv_test.coverage_verdict(bytes(16), 0x100, [(0, {}, _Run((), ()))] * 4, "", stats[:4])
        self.assertIn(str(pcode_emu.MAX_TRACE), d)


class JudgeGate(unittest.TestCase):
    def test_judge_compares_its_inputs_before_any_later_phase(self):
        # (read from the texts, since judge needs an object and the dump to run)
        import inspect
        src = inspect.getsource(equiv_test.judge)
        self.assertLess(src.index("hardened_rounds(oracle, a)"), src.index("compare_inputs("))
        self.assertNotIn("operand_rounds", src)
        self.assertNotIn("WHOLE_TRACE", src)
        later = inspect.getsource(equiv_test.later_inputs)
        search = later.index("coverage_incomplete(oracle, a)")
        self.assertLess(search, later.index("operand_rounds(oracle, a)"))
        compared = later.index("compare_added(", later.index("operand_rounds(oracle, a)"))
        self.assertLess(compared, later.index("hardened_rounds(oracle, a, WHOLE_TRACE)"))


# --- the review of #1210: inputs added before the comparison took a `fail` away --------------------------------------
# port_lift.Oracle.check itself, on a fake oracle: two inputs where both runs crashed alike (agreements, none ended)
# and one the original was cut off on, which, taken again at 8x the limits, shows a difference. One more agreeing
# input that ended without a fault stops the retry, and the `fail` with it, when it is compared together with them.

CRASH, CUT, ENDS = 0, 1, 2


class _Orig:
    def __init__(self, seed, scale=1):
        self.seed, self.scale = seed, scale
        self.cut = "steps" if seed % 10 == CUT and scale == 1 else None
        crash = seed % 10 == CRASH
        self.events = [(("end", "fault"),)] if crash else [(("end", "return"),)]
        self.fault = 1 if crash else None
        self.call_log, self.noret_call, self.small_outs = [], None, None
        self.visited, self.outcomes, self.calls = {0x100, 0x104, 0x108, 0x10c}, set(), 0


class _Lift:
    def __init__(self, seed, scale):
        self.seed, self.scale, self.events = seed, scale, []

    def run(self, start):
        return None


def _compare(mo, ml, ret):
    if mo.cut:
        return "skip: the original was cut off"
    return "x0 differs" if ml.seed % 10 == CUT else ""


class _CheckOracle:
    A = 0x100

    def __init__(self, seeds):
        self.orig_runs = {self.A: [(s, {}, _Orig(s)) for s in seeds]}
        self.preset_orig, self.dicts, self.retry_runs = {}, {self.A: ()}, {}
        self.orig = type("O", (), {"sizes": {self.A: 16}, "function": staticmethod(lambda a: bytes(16))})
        self.deadline = None

    def originals(self, a):
        return self.orig_runs[a]

    def out_of_time(self, phase):
        return False

    def run_original(self, a, seed, ovr, scale=1):
        return _Orig(seed, scale)

    def machine(self, seed, inside, word, lift, preset, dictionary=(), overrides=None, track=False, addr=None,
                guide=None, scale=1):
        return _Lift(seed, scale)

    if port_lift is not None:
        check = port_lift.Oracle.check


class _Lo:
    functions = {_CheckOracle.A: (0x100, 16)}
    unresolved: dict = {}
    text = (0x100, 0x110)
    guards = ()


@unittest.skipIf(port_lift is None, "pyelftools or capstone is not installed")
class LaterInputsKeepAFail(unittest.TestCase):
    A = _CheckOracle.A

    def setUp(self):
        patch = unittest.mock.patch.object(pcode_emu, "compare", _compare)
        patch.start()
        self.addCleanup(patch.stop)

    def test_the_hazard_the_order_avoids(self):
        # compared together, the added agreement hides the difference the retry finds
        self.assertEqual(_CheckOracle([0, 10, 1]).check(self.A, _Lo, None, [])[0], "fail")
        self.assertEqual(_CheckOracle([0, 10, 1, 2]).check(self.A, _Lo, None, [])[0], "pass")

    def test_a_fail_stays_a_fail_when_later_inputs_agree(self):
        oracle = _CheckOracle([0, 10, 1])

        def operand_rounds(oracle_, a):   # (an operand phase that finds an input that agrees and ends)
            oracle_.orig_runs[a].append((2, {}, _Orig(2)))
            return 1
        with unittest.mock.patch.object(equiv_test, "operand_rounds", operand_rounds), \
                unittest.mock.patch.object(equiv_test, "hardened_rounds", lambda *a, **k: 0), \
                unittest.mock.patch.object(equiv_test, "coverage_incomplete", lambda *a: True):
            v, d = equiv_test.compare_inputs(bytes(16), oracle, self.A, _Lo, None, [], (), [], 1.0)
        self.assertEqual(v, "fail", d)
        self.assertEqual(len(oracle.orig_runs[self.A]), 3)    # (no later phase ran)

    def test_added_inputs_are_compared_on_their_own_and_can_add_a_fail(self):
        # earlier inputs that pass; an added cut-off input with crash agreements beside it is still taken again
        oracle = _CheckOracle([2, 12])
        oracle.orig_runs[self.A] += [(s, {}, _Orig(s)) for s in (0, 1)]
        agreed: list = []
        found = equiv_test.compare_added(oracle, self.A, _Lo, None, agreed, (), [], 2)
        self.assertEqual(found[0], "fail")
        self.assertEqual(len(oracle.orig_runs[self.A]), 4)    # (the list as it was)

    def test_added_inputs_that_agree_join_the_agreed(self):
        oracle = _CheckOracle([2, 12])
        oracle.orig_runs[self.A].append((22, {}, _Orig(22)))
        agreed: list = []
        self.assertIsNone(equiv_test.compare_added(oracle, self.A, _Lo, None, agreed, (), [], 2))
        self.assertEqual([s for s, _, _ in agreed], [22])

    def test_mutants_run_the_inputs_the_function_s_phase_found(self):
        oracle = _CheckOracle([2, 12, 22, 32])
        calls = []

        def operand_rounds(oracle_, a):
            calls.append(a)
            oracle_.orig_runs[a].append((42, {("r", 0): 7}, _Orig(42)))
            return 1
        traced = []

        def hardened_rounds(oracle_, a, trace_limit=None):   # (a cut trace, whole when traced again)
            if trace_limit:
                traced.append(a)
                oracle_.orig_runs[a].append((52, {equiv_test.ALIAS: 1}, _Orig(52)))
                equiv_test.ALIAS_STATS[a] = (2, 1, 1, True, trace_limit)
                return 1
            equiv_test.ALIAS_STATS[a] = (2, 1, 1, False, pcode_emu.MAX_TRACE)
            return 0
        equiv_test.OPERAND_INPUTS.pop(self.A, None)
        self.addCleanup(equiv_test.OPERAND_INPUTS.pop, self.A, None)
        self.addCleanup(equiv_test.ALIAS_STATS.pop, self.A, None)
        with unittest.mock.patch.object(equiv_test, "operand_rounds", operand_rounds), \
                unittest.mock.patch.object(equiv_test, "hardened_rounds", hardened_rounds), \
                unittest.mock.patch.object(equiv_test, "coverage_incomplete", lambda *a: True):
            for _ in range(3):   # the function, then two of its mutants
                oracle.orig_runs[self.A] = oracle.orig_runs[self.A][:4]
                equiv_test.ALIAS_STATS[self.A] = (2, 1, 1, False, pcode_emu.MAX_TRACE)
                agreed: list = []
                equiv_test.later_inputs(oracle, self.A, _Lo, None, agreed, (), [], 1.0, "pass", "")
                self.assertEqual([s for s, _, _ in agreed], [42, 52])
                self.assertTrue(equiv_test.ALIAS_STATS[self.A][3])
        self.assertEqual(calls, [self.A])                     # searched once
        self.assertEqual(traced, [self.A])                    # traced again once
        self.assertEqual(equiv_test.OPERAND_INPUTS[self.A][0], [(42, {("r", 0): 7}), (52, {equiv_test.ALIAS: 1})])


# --- the word a compared side was loaded from (2026-12-15, #1183) -----------------------------------------------

try:
    from tools.tests import test_equiv_guards as guards
except Exception:  # pragma: no cover
    guards = None


class LoadTarget(unittest.TestCase):
    """pcode_emu.load_target (encodings checked against capstone)."""

    def test_one_register_loads(self):
        for w, want in ((0xF9415F18, (24, 8)),     # ldr x24, [x24, #0x2b8]
                        (0x39402003, (3, 1)),      # ldrb w3, [x0, #8]
                        (0x79400020, (0, 2)),      # ldrh w0, [x1]
                        (0xB9800000, (0, 4)),      # ldrsw x0, [x0]
                        (0x39C00020, (0, 1)),      # ldrsb w0, [x1]
                        (0x78C00020, (0, 2)),      # ldursh w0, [x1]
                        (0xF8400000, (0, 8)),      # ldur x0, [x0]
                        (0x38401C20, (0, 1)),      # ldrb w0, [x1, #1]!
                        (0xB8404420, (0, 4)),      # ldr w0, [x1], #4
                        (0xF8606800, (0, 8)),      # ldr x0, [x0, x0]
                        (0xBD4AEE60, (100, 4)),    # ldr s0, [x19, #0xaec]
                        (0xBC404020, (100, 4)),    # ldur s0, [x1, #4]
                        (0xFD400660, (100, 8))):   # ldr d0, [x19, #8]
            self.assertEqual(pcode_emu.load_target(w), want, hex(w))

    def test_other_words_are_none(self):
        for w in (0xF9000002,     # str x2, [x0]
                  0xF9800000,     # prfm pldl1keep, [x0]
                  0x3DC00000,     # ldr q0, [x0]
                  0x08DFFE68,     # ldarb w8, [x19]
                  0xF940001F,     # ldr xzr, [x0]
                  0xA9400440,     # ldp x0, x1, [x2]
                  0xB4000040,     # cbz x0, #8
                  0xD503201F):    # nop
            self.assertIsNone(pcode_emu.load_target(w), hex(w))

    def test_one_register_stores(self):
        self.assertEqual(pcode_emu.store_source(0xF9000002), (2, 8))     # str x2, [x0]
        self.assertEqual(pcode_emu.store_source(0xB9000402), (2, 4))     # str w2, [x0, #4]
        self.assertIsNone(pcode_emu.store_source(0xF9415F18))            # ldr x24, [x24, #0x2b8]
        self.assertIsNone(pcode_emu.store_source(0xB900001F))            # str wzr, [x0]


@unittest.skipIf(guards is None or guards.pcode_emu is None, "pyelftools or capstone is not installed")
class SideLoads(unittest.TestCase):
    """Machine.side_loads on a run: `ldr x0, [x19, #8]; cbz w0` says the null check's side came from x19 + 8."""

    def setUp(self):
        saved = dict(pcode_emu.OPNAMES)
        pcode_emu.set_opcodes(guards.OPCODES)
        self.addCleanup(lambda: (pcode_emu.OPNAMES.clear(), pcode_emu.OPNAMES.update(saved)))

    def code(self, between=()):
        g = guards
        return [g.MOV_X21_LR, g.ADRP_X19, g.ADD_X19_800, g.LDR_X0_X19_8, *between, g.CBZ_W0_20,
                g.NOP, g.NOP, g.NOP, g.NOP, g.MOV_LR_X21, g.RET]

    def test_a_null_check_of_a_loaded_word_names_the_word(self):
        m = guards.run(self.code(), 3, {("m", guards.G + 8): 0})
        self.assertEqual(m.ocompares[0][:3], (guards.A + 16, 0, 0))
        self.assertEqual(m.side_loads[("o", 0, 0)], (("m", guards.G + 8), 0, 4))

    def test_a_spilled_and_reloaded_value_names_the_word_it_was_first_loaded_from(self):
        g = guards
        ldr_x2_x19_16 = 0xF9400A62   # ldr x2, [x19, #0x10]
        ops = {ldr_x2_x19_16: [(g.OPCODES["INT_ADD"], (1, 0x100, 8), (g._x(19), (0, 16, 8))),
                               (g.OPCODES["LOAD"], g._x(2), ((0, 3, 8), (1, 0x100, 8)))]}
        with unittest.mock.patch.dict(g.OPS, ops):
            m = g.run(self.code([]).copy()[:3] + [ldr_x2_x19_16, g.STR_X2_X19_8] + self.code()[3:], 3,
                      {("m", g.G + 16): 0})
        self.assertEqual(m.ocompares[0][1:3], (0, 0))
        self.assertEqual(m.side_loads[("o", 0, 0)], (("m", g.G + 16), 0, 4))

    def test_a_register_changed_after_its_load_names_nothing(self):
        m = guards.run(self.code([guards.MOV_X0_X19]), 3, {("m", guards.G + 8): 0})
        self.assertTrue(m.ocompares)
        self.assertEqual(m.side_loads, {})


class _At:
    """What pcode_emu.Machine.input_at reads of a run."""

    def __init__(self, calls=0, read_at=(), first=None, out_bytes=None):
        self.calls, self.read_at, self._first_read = calls, dict.fromkeys(read_at, 0), dict(first or {})
        self.out_bytes = dict(out_bytes or {})


class InputAt(unittest.TestCase):
    W = 0x5000_0000_2000

    def at(self, m, a, n):
        return pcode_emu.Machine.input_at(m, a, n)

    def test_the_input_s_word_read_before_any_write(self):
        self.assertEqual(self.at(_At(0, [self.W], {self.W: 0}), self.W + 4, 4), (("m", self.W), 4))

    def test_a_word_read_first_before_the_last_call_is_what_that_call_leaves(self):
        self.assertEqual(self.at(_At(2, [self.W], {self.W: 1}), self.W, 8), (("w", (2, self.W)), 0))
        self.assertEqual(self.at(_At(2), self.W, 8), (("w", (2, self.W)), 0))     # (one the function wrote)

    def test_an_out_parameter_word_a_call_filled(self):
        stack = pcode_emu.STACK_LO + 0x100
        outs = {stack + i: ((3, 1, 8), stack, 8) for i in range(8)}
        self.assertEqual(self.at(_At(3, out_bytes=outs), stack + 2, 1), (("o", (3, 1, 8)), 2))
        self.assertIsNone(self.at(_At(3, out_bytes=outs), stack + 4, 8))           # (past the word)

    def test_no_input_for_a_local_a_word_the_function_wrote_first_or_a_split_load(self):
        self.assertIsNone(self.at(_At(1), pcode_emu.STACK_LO + 0x100, 8))
        self.assertIsNone(self.at(_At(0), self.W, 8))
        self.assertIsNone(self.at(_At(0, [self.W], {self.W: 0}), self.W + 4, 8))


class _Based:
    def __init__(self, ocompares=(), side_loads=None, compares=(), fcompares=(), out_words=()):
        self.ocompares, self.compares, self.fcompares = list(ocompares), list(compares), list(fcompares)
        self.side_loads, self.out_words = dict(side_loads or {}), list(out_words)


class LoadVariants(unittest.TestCase):
    W = 0x5000_0000_2000
    M = ("m", W)
    ALL = (1 << 64) - 1

    def lv(self, base, aim=frozenset({0x100}), held=lambda k: 0, pointer=0x5000_0700_0100, **kw):
        return equiv_test.load_variants(base, lambda pc: True, aim, {}, held, pointer, **kw)

    def test_a_null_pointer_takes_a_valid_object_and_other_values(self):
        base = _Based([(0x100, 0, 0, 8)], {("o", 0, 0): (self.M, 0, 8)})
        self.assertEqual(self.lv(base), [(self.M, 1), (self.M, self.ALL), (self.M, 0x5000_0700_0100)])

    def test_a_field_in_the_high_half_keeps_the_rest_of_the_word(self):
        base = _Based([(0x100, 0, 0, 4)], {("o", 0, 0): (self.M, 4, 4)})
        self.assertEqual(self.lv(base, held=lambda k: 0x2222_2222),
                         [(self.M, 0x1_2222_2222), (self.M, 0xFFFF_FFFF_2222_2222)])

    def test_a_non_null_pointer_takes_null(self):
        base = _Based([(0x100, 0x5000_1234_0000, 0, 8)], {("o", 0, 0): (self.M, 0, 8)})
        self.assertEqual(self.lv(base, held=lambda k: 0x5000_1234_0000)[0], (self.M, 0))

    def test_a_flag_bit_is_flipped_in_the_byte_it_was_loaded_from(self):
        base = _Based([(0x100, 0x2B, 0x2A, 4)], {("o", 0, 0): (self.M, 3, 1)})
        self.assertEqual(self.lv(base, held=lambda k: 0x2B00_0000)[0], (self.M, 0x2A00_0000))

    def test_the_run_s_key_is_kept_a_callee_s_write_or_an_out_parameter(self):
        for key in (("w", (2, self.W)), ("o", (3, 1, 0))):
            base = _Based([(0x100, 0, 0, 8)], {("o", 0, 0): (key, 0, 8)})
            self.assertEqual(self.lv(base)[0], (key, 1))

    def test_a_register_compare_s_loaded_side_is_set_to_the_other(self):
        base = _Based(compares=[(0x100, 7, 9)], side_loads={("c", 0, 1): (self.M, 0, 8)})
        self.assertEqual(self.lv(base, held=lambda k: 9), [(self.M, 7), (self.M, 8), (self.M, 6)])

    def test_nothing_for_a_compare_off_aim_or_a_word_not_mutable(self):
        base = _Based([(0x100, 0, 0, 8)], {("o", 0, 0): (self.M, 0, 8)})
        self.assertEqual(self.lv(base, aim=frozenset({0x104})), [])
        self.assertEqual(self.lv(base, mutable=lambda w: False), [])
        w = _Based([(0x100, 0, 0, 8)], {("o", 0, 0): (("w", (1, self.W)), 0, 8)})
        self.assertEqual(self.lv(w, mutable=lambda w: w != self.W), [])

    def test_a_switch_bound_takes_every_index(self):
        base = _Based([(0x100, 9, 3, 4)], {("o", 0, 0): (self.M, 0, 1)})
        got = equiv_test.load_variants(base, lambda pc: True, {0x100}, {0x100: 3}, lambda k: 9, 0)
        self.assertEqual([v for _, v in got], [0, 1, 2, 3])


CBZ_X8_8 = 0xB4000048   # cbz x8, #8


class _NullOracle(_Oracle):
    """`cbz x8, +8; nop; nop` where x8 was loaded from W, null in the only run: no byte pattern flips a null check
    (both sides are 0), and W is read past the words the operand phase takes as sources (OPERAND_WORDS: a field
    read late, through other pointers); the word it was loaded from does."""
    CODE = words(CBZ_X8_8, NOP, NOP)
    W = 0x5000_0000_2000
    EARLIER = [0x5000_0001_0000 + 8 * i for i in range(equiv_test.OPERAND_WORDS)]

    def __init__(self, base_runs):
        super().__init__(base_runs)
        self.orig.sizes[self.A] = 12

    def machine(self, seed, inside, image_word, lift, preset, dicts, ovr, track, a):
        return type("M", (), {"x": staticmethod(lambda k: 0), "peek": staticmethod(lambda w, n: 0),
                              "reg": staticmethod(lambda off, n: 0)})

    def run_original(self, a, seed, ovr):
        self.tried.append(dict(ovr))
        return self.null_run(ovr.get(("m", self.W), 0))

    @classmethod
    def null_run(cls, v):
        a = cls.A
        r = _Run({a, a + 8} if v == 0 else {a, a + 4, a + 8}, {(a, v == 0)}, [(a, v, 0, 8)])
        r.side_loads, r.read_words = {("o", 0, 0): (("m", cls.W), 0, 8)}, [*cls.EARLIER, cls.W]
        return r


@unittest.skipIf(port_lift is None, "pyelftools or capstone is not installed")
class OperandRoundsLoads(unittest.TestCase):
    def test_a_null_check_of_a_loaded_pointer_goes_the_other_way(self):
        oracle = _NullOracle([(0, {}, _NullOracle.null_run(0))])
        self.assertEqual(equiv_test.operand_rounds(oracle, _NullOracle.A), 1)
        self.assertEqual(oracle.runs[-1][1], {("m", _NullOracle.W): 1})
        self.assertFalse(equiv_test.coverage_incomplete(oracle, _NullOracle.A))

    def test_without_them_it_stays_one_way(self):
        oracle = _NullOracle([(0, {}, _NullOracle.null_run(0))])
        with unittest.mock.patch.object(equiv_test, "LOAD_VARIANTS", False):
            self.assertEqual(equiv_test.operand_rounds(oracle, _NullOracle.A), 0)


if __name__ == "__main__":
    unittest.main()
