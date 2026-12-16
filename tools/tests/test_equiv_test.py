"""tools/equiv_test.py: the parts that need no game data (the result's kind, coverage, the verdict table)."""
import tempfile
import unittest
from pathlib import Path

from tools.tests import _path  # noqa: F401
import equiv_test

try:
    import port_lift
except Exception:  # pragma: no cover
    port_lift = None


def words(*ws):
    return b"".join(w.to_bytes(4, "little") for w in ws)


class IrSignature(unittest.TestCase):
    """The result's shape and the argument registers from the compiler's IR, whatever the source calls the type
    (review V2: an enum result was not compared at all when it came from a table of type names)."""
    LL = ("define dso_local void @fn_7100000100(i32 %0) local_unnamed_addr #0 {\n}\n"
          "define hidden %class.UnkFoo* @_ZN6UnkBar13fn_7100000200Ev(%class.UnkBar* nocapture readonly %0) #1 {\n}\n"
          "define dso_local i32 @_Z13fn_7100000300v() #0 {\n}\n"  # an enum class: i32, compared
          "define dso_local zeroext i1 @fn_7100000400(%class.A* %0, float %1, double %2) #0 {\n}\n"
          "define dso_local [3 x float] @fn_7100000500(%class.A* dereferenceable(8) %0) #0 {\n}\n"
          "define dso_local [2 x i64] @fn_7100000600(i64 %0, [2 x i64] %1) #0 {\n}\n"
          "define dso_local void @fn_7100000700(%struct.Big* noalias sret %0, i8* %1) #0 {\n}\n"
          "define dso_local <4 x float> @fn_7100000800() #0 {\n}\n"
          "define dso_local { float, float } @fn_7100000900(...) #0 {\n}\n"
          "define dso_local signext i16 @fn_7100000a00(i128 %0, i32 %1, i128 %2) #0 {\n}\n")

    def sig(self, name):
        return equiv_test.ir_signature(self.LL, name)

    def test_results(self):
        self.assertEqual(self.sig("fn_7100000100")[0], None)
        self.assertEqual(self.sig("_ZN6UnkBar13fn_7100000200Ev")[0], "x64")
        self.assertEqual(self.sig("_Z13fn_7100000300v")[0], "x32")
        self.assertEqual(self.sig("fn_7100000400")[0], "x8")
        self.assertEqual(self.sig("fn_7100000500")[0], "f32*3")
        self.assertEqual(self.sig("fn_7100000600")[0], "x64*2")
        self.assertEqual(self.sig("fn_7100000700")[0], None)  # (in memory: its bytes are compared as writes)
        self.assertEqual(self.sig("fn_7100000800")[0], equiv_test.UNKNOWN)  # (a 128-bit vector: not compared here)
        self.assertEqual(self.sig("fn_7100000900")[0], "f32*2")
        self.assertEqual(self.sig("fn_7100000a00")[0], "x16")
        self.assertIsNone(self.sig("fn_7100000b00"))

    def test_a_named_aggregate_of_floats(self):
        ll = ("%struct.Q = type { %struct.V, float }\n%struct.V = type { [3 x float] }\n"
              "%struct.P = type { i32, i32 }\n"
              "define %struct.Q @_Z1fPK1Q(%struct.Q* nocapture readonly, %struct.V) #0 {\n}\n"
              "define %struct.P @_Z1gv() #0 {\n}\n")
        self.assertEqual(equiv_test.ir_signature(ll, "_Z1fPK1Q"),
                         ("f32*4", frozenset({("x", 0), ("v", 0), ("v", 1), ("v", 2)})))
        self.assertEqual(equiv_test.ir_signature(ll, "_Z1gv")[0], equiv_test.UNKNOWN)

    def test_a_constructor_alias(self):
        ll = ("@_ZN1AC1Ev = unnamed_addr alias void (%struct.A*), void (%struct.A*)* @_ZN1AC2Ev\n"
              "define void @_ZN1AC2Ev(%struct.A*) unnamed_addr #0 align 2 {\n}\n")
        self.assertEqual(equiv_test.ir_signature(ll, "_ZN1AC1Ev"), (None, frozenset({("x", 0)})))

    def test_arguments(self):
        x, v = (lambda n: ("x", n)), (lambda n: ("v", n))
        self.assertEqual(self.sig("fn_7100000100")[1], {x(0)})
        self.assertEqual(self.sig("fn_7100000400")[1], {x(0), v(0), v(1)})
        self.assertEqual(self.sig("fn_7100000600")[1], {x(0), x(1), x(2)})
        self.assertEqual(self.sig("fn_7100000700")[1], {x(8), x(0)})
        self.assertIsNone(self.sig("fn_7100000900")[1])  # (variadic: every register may hold an argument)
        self.assertEqual(self.sig("fn_7100000a00")[1], {x(0), x(1), x(2), x(4), x(5)})  # (an i128 starts even)

    def test_result_registers(self):
        self.assertEqual(equiv_test.result_registers(None), [])
        self.assertEqual(equiv_test.result_registers("x32"), [("x", 0)])
        self.assertEqual(equiv_test.result_registers("x64*2"), [("x", 0), ("x", 1)])
        self.assertEqual(equiv_test.result_registers("f32*3"), [("v", 0), ("v", 1), ("v", 2)])


class _Agreed:
    def __init__(self, visited, outcomes=(), calls=0):
        self.visited, self.outcomes, self.calls = set(visited), set(outcomes), calls


class CoverageFromComparedInputs(unittest.TestCase):
    """Coverage counts only inputs whose comparison reached a verdict (review V2: a skipped input counted)."""
    CODE = words(0xB4000040, 0xD503201F, 0xD65F03C0)   # cbz x0, +8; nop; ret
    A = 0x1000

    def agreed(self, *runs):
        import pcode_emu
        return [(n, {pcode_emu.CLOBBER: 1} if clob else {}, r) for n, (r, clob) in enumerate(runs)]

    def test_full_coverage_over_compared_inputs(self):
        both = [(_Agreed({0x1000, 0x1004, 0x1008}, {(0x1000, False)}), False),
                (_Agreed({0x1000, 0x1008}, {(0x1000, True)}), False)] * 2
        self.assertEqual(equiv_test.coverage_verdict(self.CODE, self.A, self.agreed(*both))[0], "pass")

    def test_an_input_not_compared_covers_nothing(self):
        # only the inputs that agreed are given: the branch's other way, reached on a skipped input, is missing
        one = [(_Agreed({0x1000, 0x1004, 0x1008}, {(0x1000, False)}), False)] * 4
        v, d = equiv_test.coverage_verdict(self.CODE, self.A, self.agreed(*one))
        self.assertEqual(v, "inconclusive")
        self.assertIn("one way", d)

    def test_a_minimum_of_compared_inputs(self):
        both = [(_Agreed({0x1000, 0x1004, 0x1008}, {(0x1000, False), (0x1000, True)}), False)]
        v, d = equiv_test.coverage_verdict(self.CODE, self.A, self.agreed(*both))
        self.assertEqual(v, "inconclusive")
        self.assertIn("inputs compared", d)

    def test_a_function_that_calls_needs_a_round_where_callees_wrote(self):
        r = _Agreed({0x1000, 0x1004, 0x1008}, {(0x1000, False), (0x1000, True)}, calls=1)
        v, d = equiv_test.coverage_verdict(self.CODE, self.A, self.agreed(*[(r, False)] * 4))
        self.assertEqual(v, "inconclusive")
        self.assertIn("callees wrote", d)
        self.assertEqual(equiv_test.coverage_verdict(self.CODE, self.A, self.agreed(*[(r, False)] * 3, (r, True)))[0],
                         "pass")


class AliasVariants(unittest.TestCase):
    """Offsets from the run's traced accesses (review of #838: an address built with `add` gave none)."""

    def test_an_access_near_q_placed_on_a_store_near_p(self):
        import pcode_emu
        p, q = pcode_emu.ARENA + 0x100000, pcode_emu.ARENA + 0x200000
        # stored at p+32 (however the address was formed), loaded q+0 and q+8; 5 is no pointer
        trace = [(p + 32, 8, True), (q, 8, False), (q + 8, 4, False)]
        out = equiv_test.alias_variants({0: p, 1: q, 2: 5}, [0, 1, 2], [], {}, trace)
        self.assertEqual([o[("r", 1)] - p for _, o in out], [24, 32])
        self.assertEqual([key for key, _ in out], [(("r", 0), ("r", 1), 24), (("r", 0), ("r", 1), 32)])
        self.assertTrue(all(("r", 2) not in o and o[equiv_test.ALIAS] for _, o in out))

    def test_a_store_near_q_placed_on_an_access_near_p(self):
        import pcode_emu
        p, q = pcode_emu.ARENA + 0x100000, pcode_emu.ARENA + 0x200000
        out = equiv_test.alias_variants({0: p, 1: q}, [0, 1], [], {}, [(p + 16, 8, False), (q + 40, 8, True)])
        self.assertEqual([o[("r", 1)] - p for _, o in out], [-24])

    def test_no_store_near_either_pointer_no_pairs(self):
        import pcode_emu
        p, q = pcode_emu.ARENA + 0x100000, pcode_emu.ARENA + 0x200000
        self.assertEqual(equiv_test.alias_variants({0: p, 1: q}, [0, 1], [], {}, [(p, 8, False), (q, 8, False)]), [])

    def test_pointer_words_and_what_an_input_set(self):
        # (review of #830, B3: this->a and this->b were never made the same)
        import pcode_emu
        a, b = pcode_emu.ARENA + 0x5000, pcode_emu.ARENA + 0x7000
        out = equiv_test.alias_variants({0: a}, [0], [(0x7100100000, a), (0x7100100008, b)], {("r", 0): a},
                                        [(a, 8, True), (b, 8, False)])
        self.assertEqual(out, [((("m", 0), ("m", 1), 0), {("r", 0): a, equiv_test.ALIAS: 1, ("m", 0x7100100008): a})])

    def test_a_directly_addressed_global(self):
        # (review of #838, T2: a store to g against a load through p, p == &g)
        import pcode_emu
        p, g = pcode_emu.ARENA + 0x100000, pcode_emu.BASE + 0x1800
        trace = [(g, 8, True), (p + 8, 8, False)]
        out = equiv_test.alias_variants({0: p}, [0], [], {}, trace, lambda x: x == g)
        self.assertEqual(out, [(("g", ("r", 0), g, 8), {equiv_test.ALIAS: 1, ("r", 0): g - 8})])
        self.assertEqual(equiv_test.alias_variants({0: p}, [0], [], {}, trace), [])  # (no globals asked for)

    def test_hardened_inputs_try_each_shape_once_and_report_a_cut(self):
        import pcode_emu
        p, q = pcode_emu.ARENA + 0x100000, pcode_emu.ARENA + 0x200000
        trace = [(p, 8, True), (q, 8, False), (q + 8, 8, False), (q - 8, 8, False)]
        bases = [(s, {}, {0: p, 1: q}, [], trace) for s in range(3)]
        todo, pointers, shapes, tried = equiv_test.hardened_inputs([(0, {}), (1, {})], bases, True)
        self.assertEqual((pointers, shapes, tried), (2, 3, 3))
        aliased = [(s, o) for s, o in todo if equiv_test.ALIAS in o and pcode_emu.CLOBBER not in o]
        self.assertEqual(sorted(o[("r", 1)] - p for _, o in aliased), [-8, 0, 8])
        self.assertEqual(sorted(s for s, _ in aliased), [0, 1, 2])  # (spread over the bases)
        self.assertEqual(len([o for _, o in todo if pcode_emu.CLOBBER in o]), 2 + 3)
        _, _, shapes, tried = equiv_test.hardened_inputs([], bases, False, limit=2)
        self.assertEqual((shapes, tried), (3, 2))


class _Facts:
    def __init__(self, used):
        self.used = used

    def ret_used(self, a):
        return self.used.get(a)


class _Ctx:
    version = "test"

    def __init__(self, used):
        self.af = _Facts(used)


class _End:
    """A finished run: x0, s0/d0's low 8 bytes, ended on a return."""

    def __init__(self, x0, d0=0):
        self.x0, self.d0 = x0, d0
        self.events = [(("end", "return"),)]
        self.junk_vn, self.res_read = set(), None

    def x(self, i):
        return self.x0

    def reg(self, off, n):
        return self.d0 & ((1 << 8 * n) - 1)


class VoidResults(unittest.TestCase):
    """Review of #838: ret_used ignored calls through a vtable, and a void IR result went uncompared."""

    def setUp(self):
        self.saved = dict(equiv_test._INDIRECT)
        equiv_test._INDIRECT["test"] = frozenset({0x100, 0x200})   # (functions stored in a table)

    def tearDown(self):
        equiv_test._INDIRECT.clear()
        equiv_test._INDIRECT.update(self.saved)

    def test_a_function_called_through_a_pointer_may_have_its_result_read(self):
        ctx = _Ctx({0x100: False, 0x200: True, 0x300: False})
        self.assertIsNone(equiv_test.result_used(ctx, 0x100))   # (its direct callers ignore x0; a virtual one may not)
        self.assertIs(equiv_test.result_used(ctx, 0x200), True)
        self.assertIs(equiv_test.result_used(ctx, 0x300), False)  # (no table holds it: its direct callers decide)
        # and the proof then checks x0 and v0 at the return
        self.assertEqual(equiv_test.abi_registers((None, frozenset()), set(), None)[0], [("x", 0), ("v", 0)])

    def test_a_function_whose_address_code_forms_may_be_called_through_a_pointer(self):
        # (review of #851, round 6: a callback made by adr or adrp/add had ret_used False from its direct callers)
        functions = {
            0x1000: words(0x10008000, 0xD65F03C0),               # adr x0, 0x2000; ret
            0x1100: words(0xD0000008, 0x91004108, 0xD65F03C0),   # adrp x8, 0x3000; add x8, x8, #16; ret
            0x2000: words(0xD65F03C0),
            0x3010: words(0xD65F03C0),
            0x4000: words(0x10000000, 0xD65F03C0),               # adr x0, . (its own entry); ret
        }
        self.assertEqual(equiv_test.code_formed_targets(functions), frozenset({0x2000, 0x3010}))

    def test_void_registers(self):
        self.assertEqual(equiv_test.void_registers(words(0xF9400020, 0xD65F03C0)), (("x0", 8),))  # ldr x0; ret
        self.assertEqual(equiv_test.void_registers(words(0x1E204020, 0xD65F03C0)), (("x0", 8), ("s0", 4)))  # fmov s0, s1
        self.assertEqual(equiv_test.void_registers(words(0x1E604020, 0xD65F03C0)), (("x0", 8), ("d0", 8)))  # fmov d0, d1

    def test_a_void_result_is_compared_and_a_difference_is_recorded_not_failed(self):
        import pcode_emu
        plain = pcode_emu.compare
        try:
            pcode_emu.compare = lambda a, b, r: ""
            differs: list = []
            with equiv_test.void_compared((("x0", 8),), differs):
                self.assertEqual(pcode_emu.compare(_End(1), _End(1), None), "")
                self.assertEqual(differs, [])
                self.assertEqual(pcode_emu.compare(_End(1), _End(2), None), "")   # (no fail)
            self.assertEqual(differs, ["x0"])
            differs.clear()
            with equiv_test.void_compared((("x0", 8), ("s0", 4)), differs):
                pcode_emu.compare(_End(1, 0x5_0000_0003), _End(1, 0x9_0000_0003), None)   # (s0's 4 bytes agree)
                self.assertEqual(differs, [])
                pcode_emu.compare(_End(1, 3), _End(1, 4), None)
            self.assertEqual(differs, ["s0"])
        finally:
            pcode_emu.compare = plain


class AliasCoverage(unittest.TestCase):
    """A tested pass of a function with two or more pointers needs every alias shape tried and one compared."""
    CODE = words(0xD503201F, 0xD65F03C0)   # nop; ret
    A = 0x1000

    def runs(self, *ovrs):
        return [(n, o, _Agreed({0x1000, 0x1004})) for n, o in enumerate(ovrs)]

    def test_an_alias_input_must_be_compared(self):
        plain = self.runs({}, {}, {}, {})
        v, d = equiv_test.coverage_verdict(self.CODE, self.A, plain, "", (2, 3, 3))
        self.assertEqual(v, "inconclusive")
        self.assertIn("alias", d)
        self.assertEqual(equiv_test.coverage_verdict(self.CODE, self.A, plain + self.runs({equiv_test.ALIAS: 1}),
                                                     "", (2, 3, 3))[0], "pass")
        self.assertEqual(equiv_test.coverage_verdict(self.CODE, self.A, plain, "", (1, 0, 0))[0], "pass")
        # (one pointer and a global it may alias is a way to alias too)
        self.assertEqual(equiv_test.coverage_verdict(self.CODE, self.A, plain, "", (1, 1, 1, True))[0],
                         "inconclusive")

    def test_a_trace_cut_short_is_no_pass(self):
        runs = self.runs({}, {}, {}, {equiv_test.ALIAS: 1})
        v, d = equiv_test.coverage_verdict(self.CODE, self.A, runs, "", (2, 1, 1, False))
        self.assertEqual(v, "inconclusive")
        self.assertIn("accesses", d)

    def test_shapes_cut_at_the_limit_are_no_pass(self):
        runs = self.runs({}, {}, {}, {equiv_test.ALIAS: 1})
        v, d = equiv_test.coverage_verdict(self.CODE, self.A, runs, "", (3, 200, 96))
        self.assertEqual(v, "inconclusive")
        self.assertIn("200 ways", d)


class Coverage(unittest.TestCase):
    CODE = words(0x54000040,   # b.eq
                 0xD503201F,   # nop
                 0xB4000040,   # cbz x0
                 0x36000040,   # tbz w0, #0
                 0x14000002,   # b (unconditional: not counted)
                 0xD65F03C0)   # ret

    def test_conditional_branches_are_found(self):
        self.assertEqual(equiv_test.conditional_branches(self.CODE, 0x1000), [0x1000, 0x1008, 0x100C])

    def test_a_branch_seen_one_way_only_is_listed(self):
        branches = equiv_test.conditional_branches(self.CODE, 0x1000)
        seen = {(0x1000, True), (0x1000, False), (0x1008, True), (0x100C, False), (0x100C, True)}
        self.assertEqual(equiv_test.one_way(branches, seen), [0x1008])
        self.assertEqual(equiv_test.one_way(branches, seen | {(0x1008, False)}), [])
        self.assertEqual(equiv_test.one_way([], set()), [])


class Table(unittest.TestCase):
    def test_a_row_counts_only_as_a_proof_of_this_code_under_these_rules(self):
        code = words(0xD65F03C0)
        d = equiv_test.digest(code)
        row = {"address": "0x7100000100", "digest": d, "verdict": "proved", "rules": str(equiv_test.RULES), "detail": ""}
        self.assertTrue(equiv_test.current(row, d))
        self.assertFalse(equiv_test.current(row, equiv_test.digest(words(0xD503201F, 0xD65F03C0))))  # the code changed
        self.assertFalse(equiv_test.current({**row, "verdict": "inconclusive"}, d))
        self.assertFalse(equiv_test.current({**row, "verdict": "fail"}, d))
        self.assertFalse(equiv_test.current({**row, "rules": str(equiv_test.RULES + 1)}, d))           # older rules
        self.assertFalse(equiv_test.current(None, d))

    def test_a_tested_row_or_a_retired_pass_is_not_a_proof(self):
        d = equiv_test.digest(words(0xD65F03C0))
        row = {"address": "0x7100000100", "digest": d, "verdict": "tested", "rules": str(equiv_test.RULES), "detail": ""}
        self.assertFalse(equiv_test.current(row, d))                       # tier 2 asks for `proved`
        self.assertTrue(equiv_test.current(row, d, equiv_test.TESTED))     # the tested figure's own question
        self.assertFalse(equiv_test.current({**row, "verdict": "pass"}, d))  # the verdict before RULES 6

    def test_addresses_with_a_verdict_count_today_s_rules_only(self):
        rules = str(equiv_test.RULES)
        table = {1: {"verdict": "proved", "rules": rules}, 2: {"verdict": "tested", "rules": rules},
                 3: {"verdict": "proved", "rules": str(equiv_test.RULES - 2)}, 4: {"verdict": "pass", "rules": rules},
                 5: {"verdict": "behaves", "rules": rules}}
        self.assertEqual(equiv_test.addresses_with(equiv_test.PROVED, table), {1})
        self.assertEqual(equiv_test.addresses_with(equiv_test.TESTED, table), {2})
        self.assertEqual(equiv_test.addresses_with(equiv_test.BEHAVES, table), {5})

    def test_the_table_round_trips_sorted_by_address(self):
        with tempfile.TemporaryDirectory() as tmp:
            path = Path(tmp) / "equivalence.csv"
            self.assertEqual(equiv_test.read_table(path), {})
            rows = {0x7100000200: {"address": "0x7100000200", "digest": "bb", "verdict": "fail", "rules": "1",
                                   "detail": "input 2: another value passed to fn_7100000300", "proof": "",
                                   "crosscheck": ""},
                    0x7100000100: {"address": "0x7100000100", "digest": "aa", "verdict": "proved", "rules": "1",
                                   "detail": "", "proof": "walk", "crosscheck": "pass"}}
            equiv_test.write_table(rows, path)
            lines = path.read_text(encoding="utf-8").splitlines()
            self.assertEqual(lines[0], ",".join(equiv_test.FIELDS))
            self.assertTrue(lines[1].startswith("0x7100000100,aa,proved,1,"))
            self.assertEqual(equiv_test.read_table(path), rows)

    def test_a_detail_is_one_short_field(self):
        self.assertEqual(equiv_test.short("input 3: call 2,\n  x1 differs", 20), "input 3: call 2; x1 ")
        self.assertEqual(equiv_test.digest(b"abc"), equiv_test.digest(b"abc"))
        self.assertNotEqual(equiv_test.digest(b"abc"), equiv_test.digest(b"abd"))

    def test_the_digest_covers_what_the_relocations_name(self):
        from types import SimpleNamespace as R
        code = words(0x94000000, 0xD65F03C0)   # bl <relocated>; ret: the same bytes whatever is called

        def call(symbol, addend=0):
            return {0: R(type=283, symbol=symbol, addend=addend, section=False, data=None)}
        self.assertEqual(equiv_test.digest(code, call("fn_7100000100")), equiv_test.digest(code, call("fn_7100000100")))
        self.assertNotEqual(equiv_test.digest(code, call("fn_7100000100")), equiv_test.digest(code, call("fn_7100000200")))
        self.assertNotEqual(equiv_test.digest(code, call("g", 0)), equiv_test.digest(code, call("g", 8)))
        self.assertNotEqual(equiv_test.digest(code, call("fn_7100000100")), equiv_test.digest(code))
        # a string counts by its content: moving it inside its section changes nothing
        a = {0: R(type=275, symbol=".rodata.str1.1", addend=0, section=True, data=b"hi\0")}
        b = {0: R(type=275, symbol=".rodata.str1.1", addend=7, section=True, data=b"hi\0")}
        c = {0: R(type=275, symbol=".rodata.str1.1", addend=0, section=True, data=b"ho\0")}
        self.assertEqual(equiv_test.digest(code, a), equiv_test.digest(code, b))
        self.assertNotEqual(equiv_test.digest(code, a), equiv_test.digest(code, c))


class DigestByAddress(unittest.TestCase):
    """The "a1" digest records the address a relocation's symbol stands for, not its spelling."""

    code = words(0x94000000, 0xD65F03C0)   # bl <relocated>; ret

    def setUp(self):
        from unittest import mock
        from dread import global_names, names
        # made-up maps: CFoo::Bar is fn_7100000100's name, g_foo is g_unk_7100000900's
        fn = names.SymbolNormaliser([{"address": "0x7100000100", "name": "CFoo::Bar"}])
        gl = global_names.GlobalNames([{"address": "0x7100000900", "name": "g_foo"}])
        patcher = mock.patch.object(names, "normalise_symbol", lambda s: gl.normalise(fn(s)))
        patcher.start()
        self.addCleanup(patcher.stop)

    def call(self, symbol, addend=0):
        from types import SimpleNamespace as R
        return {0: R(type=283, symbol=symbol, addend=addend, section=False, data=None)}

    def d(self, symbol, addend=0):
        return equiv_test.digest(self.code, self.call(symbol, addend))

    def test_the_address_a_symbol_stands_for(self):
        a = equiv_test.symbol_address
        self.assertEqual(a("fn_7100000100"), 0x7100000100)
        self.assertEqual(a("g_unk_7100000900"), 0x7100000900)
        self.assertEqual(a("_Z13fn_7100000100P13UnkReflObject"), 0x7100000100)
        self.assertEqual(a("_ZNK13UnkReflObject13fn_7100000100Ev"), 0x7100000100)   # a const member
        self.assertEqual(a("_ZN2ns16g_unk_7100000900E"), 0x7100000900)
        self.assertIsNone(a("_ZN13fn_7100000100I3FooE3BarEv"))   # its own name is Bar, not the placeholder
        self.assertIsNone(a("_ZTV13UnkReflObject"))
        self.assertIsNone(a("memcpy"))

    def test_a_type_rename_leaves_the_digest_as_it_was(self):
        # a parameter's type, then the class of a member placeholder, renamed tree-wide
        self.assertEqual(self.d("_Z13fn_7100000100P13UnkReflObject"), self.d("_Z13fn_7100000100P15ReflectedObject"))
        self.assertEqual(self.d("_ZN12UnkReflValue13fn_7100000100Ev"), self.d("_ZN11CTypedValue13fn_7100000100Ev"))
        # a named callee whose parameter type is renamed: normalised to its placeholder, then its address
        self.assertEqual(self.d("_ZN4CFoo3BarEP13UnkReflObject"), self.d("_ZN4CFoo3BarEP15ReflectedObject"))
        self.assertEqual(self.d("_ZN4CFoo3BarEP13UnkReflObject"), self.d("fn_7100000100"))
        # the legacy digest did change: the case the "a1" format fixes
        self.assertNotEqual(equiv_test.legacy_digest(self.code, self.call("_Z13fn_7100000100P13UnkReflObject")),
                            equiv_test.legacy_digest(self.code, self.call("_Z13fn_7100000100P15ReflectedObject")))

    def test_another_callee_or_global_changes_the_digest(self):
        self.assertNotEqual(self.d("_Z13fn_7100000100P13UnkReflObject"), self.d("_Z13fn_7100000200P13UnkReflObject"))
        self.assertNotEqual(self.d("g_unk_7100000900"), self.d("g_unk_7100000a00"))
        self.assertNotEqual(self.d("fn_7100000100", 0), self.d("fn_7100000100", 4))
        self.assertNotEqual(self.d("memcpy"), self.d("memmove"))   # a symbol with no address counts as spelled

    def test_a_renamed_function_and_a_named_global_normalise_as_before(self):
        self.assertEqual(self.d("_ZN4CFoo3BarEv"), self.d("_Z13fn_7100000100v"))
        self.assertEqual(self.d("g_foo"), self.d("g_unk_7100000900"))
        legacy = equiv_test.legacy_digest
        self.assertEqual(legacy(self.code, self.call("_ZN4CFoo3BarEv")), legacy(self.code, self.call("_ZN4CFoo13fn_7100000100Ev")))
        self.assertEqual(legacy(self.code, self.call("g_foo")), legacy(self.code, self.call("g_unk_7100000900")))

    def test_a_row_of_an_older_format_is_not_current_until_restamped(self):
        relocs = self.call("_Z13fn_7100000100P13UnkReflObject")
        row = {"address": "0x7100000100", "digest": equiv_test.legacy_digest(self.code, relocs), "verdict": "proved",
               "rules": str(equiv_test.RULES), "detail": ""}
        now = equiv_test.digests(self.code, relocs)
        self.assertFalse(equiv_test.current(row, now))                                                  # legacy
        self.assertFalse(equiv_test.current({**row, "digest": equiv_test.code_identity(self.code, relocs)}, now))  # "a1"
        self.assertTrue(equiv_test.digest(self.code, relocs).startswith(equiv_test.DIGEST + ":"))
        self.assertTrue(equiv_test.current({**row, "digest": now[0]}, now))
        # the "a1" identity still records addresses, as "a1" rows did
        self.assertEqual(equiv_test.code_identity(self.code, self.call("_Z13fn_7100000100P13UnkReflObject")),
                         equiv_test.code_identity(self.code, self.call("_Z13fn_7100000100P15ReflectedObject")))

class Stale(unittest.TestCase):
    """tools/check.py and a claim row that no longer describes the tree (owner, 2026-12-15, the friction audit's
    package 13 and decision 7): changed code demotes the row (--update writes it `stale`), anything else is a
    warning, and only a row still saying `pass` fails."""

    def setUp(self):
        import check
        self.check = check
        self.code = words(0xD503201F, 0xD65F03C0)
        self.obj = Path("a.o")

    def row(self, **kw):
        return {"address": "0x7100000100", "digest": equiv_test.digest(self.code), "verdict": "proved",
                "rules": str(equiv_test.RULES), "detail": "", **kw}

    def stale(self, table, statuses, code=None, functional=frozenset(), warned=None, demote=None):
        where = {"0x7100000100": [(self.obj, "fn_7100000100")]}
        return self.check.stale_verdicts(table, statuses, where,
                                         lambda obj, symbol: equiv_test.digest(code or self.code),
                                         functional=functional, warned=warned, demote=demote)

    def judged(self, table, statuses, code=None, functional=frozenset()):
        """(failures, warnings, rows to demote)"""
        warned, demote = [], {}
        failed = self.stale(table, statuses, code, functional, warned, demote)
        return failed, warned, demote

    def test_a_proof_of_the_code_in_the_tree_is_current(self):
        self.assertEqual(self.judged({0x7100000100: self.row()}, {"0x7100000100": "m"}), ([], [], {}))

    def test_a_retired_pass_row_fails_whatever_its_rules(self):
        for rules in (str(equiv_test.RULES), "5"):
            out = self.stale({0x7100000100: self.row(verdict="pass", rules=rules)}, {"0x7100000100": "m"})
            self.assertEqual(len(out), 1)
            self.assertIn("retired", out[0][1])

    def test_changed_code_demotes_every_kind_of_claim_and_fails_nothing(self):
        for verdict, status in (("proved", "m"), ("tested", "m"), ("behaves", "M")):
            with self.subTest(verdict=verdict):
                table = {0x7100000100: self.row(verdict=verdict)}
                got = self.judged(table, {"0x7100000100": status}, words(0xD65F03C0), {"0x7100000100"})
                self.assertEqual(got, ([], [], {0x7100000100: table[0x7100000100]}))

    def test_an_older_digest_format_fails_and_is_never_demoted(self):
        # (--restamp rewrites an older format's digest when the code is unchanged: a demotion would lose the verdict)
        for digest in ("a2:" + "0" * 32, "0" * 32):
            with self.subTest(digest=digest):
                failed, warned, demote = self.judged({0x7100000100: self.row(digest=digest)}, {"0x7100000100": "m"})
                self.assertEqual((warned, demote), ([], {}))
                self.assertIn("not in today's format", failed[0][1])

    def test_a_match_a_missing_function_and_older_rules_are_warnings(self):
        table = {0x7100000100: self.row()}
        failed, warned, demote = self.judged(table, {"0x7100000100": "O"})
        self.assertEqual((failed, demote), ([], {}))
        self.assertIn("its status is O", warned[0][1])
        self.assertIn("no function of src/", self.judged(table, {})[1][0][1])
        old = {0x7100000100: self.row(rules=str(equiv_test.RULES - 2))}
        failed, warned, demote = self.judged(old, {"0x7100000100": "m"}, words(0xD65F03C0))
        self.assertEqual((failed, demote), ([], {}))                  # (older rules: never counted, never demoted)
        self.assertIn("judged under rules", warned[0][1])

    def test_without_sinks_nothing_but_a_pass_row_is_returned(self):
        table = {0x7100000100: self.row()}
        self.assertEqual(self.stale(table, {"0x7100000100": "m"}, words(0xD65F03C0)), [])
        self.assertEqual(self.stale(table, {"0x7100000100": "O"}), [])

    def test_older_rules_kept_only_at_the_addresses_the_allowlist_names(self):
        # (data/equivalence_kept.csv: 11 -> 12 changed only functions that use the guard runtime; a row under 11
        # stays current at an address the list names with 11, and is stale anywhere else: it fails closed)
        with tempfile.TemporaryDirectory() as d:
            path = Path(d) / "kept.csv"
            path.write_text("rules,address\n11,0x7100000100\n10,0x7100000300\n", encoding="utf-8")
            kept = equiv_test.read_kept(path)
        self.assertEqual(kept, {"11": frozenset({0x7100000100}), "10": frozenset({0x7100000300})})
        listed, unknown = "0x7100000100", "0x7100000200"
        self.assertTrue(equiv_test.rules_current({"address": listed, "rules": "11"}, kept))
        self.assertFalse(equiv_test.rules_current({"address": unknown, "rules": "11"}, kept))   # a new row
        self.assertTrue(equiv_test.rules_current({"address": unknown, "rules": str(equiv_test.RULES)}, kept))
        self.assertFalse(equiv_test.rules_current({"address": listed, "rules": "10"}, kept))   # listed under 11 only
        self.assertFalse(equiv_test.rules_current({"rules": "11"}, kept))   # (no address: not kept)
        self.assertEqual(equiv_test.read_kept(Path(d) / "missing.csv"), {})

    def test_the_tracked_allowlist_holds_only_rows_of_the_previous_rules(self):
        # (12 -> 13 changed every function's facts, R2-1 and R2-21: no row of an older rules number stays current;
        # 0x7100000d40 was kept under 11 until then. 13 -> 14 (R2-16, R2-17) carried the rows it cannot change,
        # written by --carry --write: never one that rested on the small-body exception)
        kept = equiv_test.rules_kept()
        self.assertEqual(equiv_test.RULES, equiv_test.CARRY_TO)
        self.assertLessEqual(set(kept), {str(equiv_test.CARRY_FROM)})
        table = equiv_test.read_table()
        for a in kept.get(str(equiv_test.CARRY_FROM), ()):
            self.assertIn(a, table)
            # (the statics half of carried() needs the dump and a build, which a tool test has not: --carry checked
            # it when it wrote the file. This checks the rest of the predicate on every kept row, as if they agreed)
            self.assertTrue(equiv_test.carried(table[a], equiv_test.STATICS_AGREE), f"{a:#x}")
        self.assertFalse(equiv_test.rules_current({"address": "0x7100000d40", "rules": "11"}))
        self.assertFalse(equiv_test.rules_current({"address": "0x7100000d40", "rules": "12"}))

    def test_a_behaves_row_without_its_mark_or_its_status_is_a_warning(self):
        table = {0x7100000100: self.row(verdict="behaves")}
        marked = {"0x7100000100"}
        self.assertEqual(self.judged(table, {"0x7100000100": "M"}, functional=marked), ([], [], {}))
        failed, warned, demote = self.judged(table, {"0x7100000100": "M"})
        self.assertEqual((failed, demote), ([], {}))
        self.assertIn("not marked NON_MATCHING(functional)", warned[0][1])
        self.assertIn("its status is m, not M", self.judged(table, {"0x7100000100": "m"}, functional=marked)[1][0][1])
        # changed code and no mark: demoted, not only warned of (the functional figure counts a behaves row)
        self.assertEqual(self.judged(table, {"0x7100000100": "M"}, words(0xD65F03C0))[1:], ([], table))

    def test_a_functional_mark_without_a_behaves_row_is_a_warning(self):
        failed, warned, _ = self.judged({}, {"0x7100000100": "M"}, functional={"0x7100000100"})
        self.assertEqual(failed, [])
        self.assertIn("without a `behaves` verdict", warned[0][1])
        table = {0x7100000100: self.row(verdict="fail")}
        self.assertEqual(len(self.judged(table, {"0x7100000100": "M"}, functional={"0x7100000100"})[1]), 1)

    def test_rows_that_claim_nothing_are_not_checked(self):
        for verdict in ("inconclusive", "fail", equiv_test.STALE):
            table = {0x7100000100: self.row(verdict=verdict, digest="other")}
            self.assertEqual(self.judged(table, {"0x7100000100": "m"}), ([], [], {}))


class Demote(unittest.TestCase):
    """equiv_test.demote(): check.py --update's rewrite of a claim whose code changed, to a verdict no figure counts."""

    def row(self, a, verdict="proved", digest="a3:old", **kw):
        return {"address": f"{a:#x}", "digest": digest, "verdict": verdict, "rules": str(equiv_test.RULES),
                "detail": "symbolic: unflippable 0123abcd; emulator test: pass", "proof": "symbolic",
                "crosscheck": "pass", **kw}

    def test_the_row_keeps_its_digest_and_rules_and_loses_its_claim(self):
        got = equiv_test.demoted(self.row(0x100))
        self.assertEqual(got["verdict"], equiv_test.STALE)
        self.assertEqual((got["digest"], got["rules"], got["proof"], got["crosscheck"]),
                         ("a3:old", str(equiv_test.RULES), "", ""))
        self.assertIn("was proved (symbolic)", got["detail"])
        self.assertNotIn("unflippable", got["detail"])   # (tools/unflippable.py reads the note there)
        self.assertNotIn(",", got["detail"])

    def test_no_figure_counts_a_stale_row(self):
        import progress
        table = {0x100: equiv_test.demoted(self.row(0x100)), 0x200: equiv_test.demoted(self.row(0x200, "tested")),
                 0x300: equiv_test.demoted(self.row(0x300, "behaves"))}
        for verdict in (equiv_test.PROVED, equiv_test.TESTED, equiv_test.BEHAVES):
            self.assertEqual(equiv_test.addresses_with(verdict, table), frozenset())
        rows = [{"address": f"{a:#x}", "status": "m", "size": "8"} for a in (0x100, 0x200)]
        before = {0x100: self.row(0x100), 0x200: self.row(0x200, "tested")}
        for t, counted in ((before, 1), (table, 0)):
            got = progress.tally(rows, verified=equiv_test.addresses_with(equiv_test.PROVED, t),
                                 tested=equiv_test.addresses_with(equiv_test.TESTED, t))
            self.assertEqual((got["verified"]["functions"], got["tested"]["functions"]), (counted, counted))

    def test_only_rows_unchanged_since_they_were_read_are_rewritten(self):
        with tempfile.TemporaryDirectory() as tmp:
            path = Path(tmp) / "equivalence.csv"
            equiv_test.write_table({0x100: self.row(0x100), 0x200: self.row(0x200), 0x300: self.row(0x300)}, path)
            seen = equiv_test.read_table(path)
            now = equiv_test.read_table(path)
            now[0x200] = self.row(0x200, digest="a3:new")           # judged again meanwhile
            del now[0x300]                                          # taken out meanwhile
            equiv_test.write_table(now, path)
            done = equiv_test.demote({a: seen[a] for a in (0x100, 0x200, 0x300)}, path)
            after = equiv_test.read_table(path)
        self.assertEqual(done, [0x100])
        self.assertEqual(after[0x100]["verdict"], equiv_test.STALE)
        self.assertEqual(after[0x200]["verdict"], "proved")
        self.assertNotIn(0x300, after)

    def test_a_minor_with_only_a_stale_row_is_unjudged(self):
        import check
        table = {0x100: equiv_test.demoted(self.row(0x100)), 0x200: self.row(0x200)}
        self.assertEqual(check.unjudged_minors(table, {"0x100": "m", "0x200": "m", "0x300": "m"}), ["0x100", "0x300"])


class Prune(unittest.TestCase):
    """--prune and check.py's EQUIV-PRUNE line: rows of functions that match now or that no source defines."""

    def row(self, address, verdict="fail"):
        return {"address": f"{address:#x}", "digest": "d", "verdict": verdict, "rules": str(equiv_test.RULES),
                "detail": ""}

    def table(self):
        return {a: self.row(a, v) for a, v in ((0x100, "fail"), (0x200, "proved"), (0x300, "inconclusive"),
                                               (0x400, "fail"), (0x500, "behaves"), (0x600, "tested"))}

    STATUSES = {"0x100": "O", "0x200": "O", "0x300": "m", "0x400": "U", "0x500": "M"}   # 0x600: not listed at all

    def test_a_row_goes_when_its_function_matches_or_no_source_defines_it(self):
        gone = dict(equiv_test.prunable(self.table(), self.STATUSES))
        self.assertEqual(sorted(gone), [0x100, 0x200, 0x400, 0x600])
        self.assertIn("byte match", gone[0x100])
        self.assertIn("no function of src/", gone[0x400])

    def test_a_row_of_a_function_still_non_matching_or_a_library_one_stays(self):
        table = {a: self.row(a) for a in (1, 2, 3, 4)}
        self.assertEqual(equiv_test.prunable(table, {"0x1": "m", "0x2": "M", "0x3": "W", "0x4": "L"}), [])

    def test_the_prune_writes_only_with_write_and_only_the_rows_it_names(self):
        import check
        rows = {f"{a:#x}": {"status": s} for a, s in ((0x100, "O"), (0x300, "m"), (0x400, "L"))}
        with tempfile.TemporaryDirectory() as tmp:
            path = Path(tmp) / "equivalence.csv"
            equiv_test.write_table({a: self.row(a) for a in (0x100, 0x300, 0x400)}, path)
            before = path.read_bytes()
            real = check.load_csv
            check.load_csv = lambda: (rows, {})
            try:
                equiv_test.prune("2.1.0", False, path)
                self.assertEqual(path.read_bytes(), before)
                equiv_test.prune("2.1.0", True, path)
            finally:
                check.load_csv = real
            self.assertEqual(sorted(equiv_test.read_table(path)), [0x300, 0x400])

    def test_check_warns_of_a_fail_or_inconclusive_row_only(self):
        import check
        out = check.leftover_rows(self.table(), self.STATUSES)
        # the proved, behaves and tested rows are stale_verdicts()'s: an EQUIV-STALE warning or a demotion
        self.assertEqual([a for a, _ in out], ["0x100", "0x400"])
        stale = {**self.table(), 0x700: self.row(0x700, equiv_test.STALE)}   # (a stale row claims nothing)
        self.assertEqual([a for a, _ in check.leftover_rows(stale, self.STATUSES)], ["0x100", "0x400", "0x700"])
        self.assertEqual(check.leftover_rows(self.table(), {"0x100": "m", "0x300": "m", "0x400": "m"}), [])

    def test_check_warns_of_a_minor_function_with_no_row(self):
        import check
        statuses = dict(self.STATUSES, **{"0x700": "m", "0x800": "M", "0x900": "O", "0x50": "m"})
        # 0x300 is m with a row; 0x700 and 0x50 are m with none; M, O and U functions without rows are not minors
        self.assertEqual(check.unjudged_minors(self.table(), statuses), ["0x50", "0x700"])
        self.assertEqual(check.unjudged_minors(self.table(), self.STATUSES), [])


class Settle(unittest.TestCase):
    """Only a proof grants tier 2 (owner, 2026-12-01); the emulator test alone gives `tested`, and a proof never
    overrides a test that finds a difference."""

    def test_a_proof_with_no_difference_found_is_proved_naming_the_proof(self):
        for proof in ("walk", "symbolic"):
            for test in (("pass", ""), ("inconclusive", "coverage: 1 branch one way")):
                v, d = equiv_test.settle("order", proof, *test)
                self.assertEqual(v, equiv_test.PROVED)
                self.assertTrue(d.startswith(proof + ":"), d)
                self.assertIn(f"emulator test: {test[0]}", d)

    def test_an_emulator_pass_alone_is_tested_not_proved(self):
        self.assertEqual(equiv_test.settle("registers", None, "pass", "")[0], equiv_test.TESTED)
        self.assertEqual(equiv_test.settle("order", None, "pass", "")[0], equiv_test.TESTED)
        self.assertEqual(equiv_test.settle("operations", None, "pass", "")[0], equiv_test.BEHAVES)
        self.assertEqual(equiv_test.settle("order", None, "fail", "input 2"), ("fail", "input 2"))
        self.assertEqual(equiv_test.settle("order", None, "inconclusive", "time")[0], "inconclusive")

    def test_a_proof_the_test_contradicts_is_refused(self):
        v, d = equiv_test.settle("registers", "walk", "fail", "input 3: x0 differs")
        self.assertEqual(v, "contradiction")
        self.assertIn("input 3: x0 differs", d)

    def test_a_contradiction_is_never_recorded_and_takes_the_row_out(self):
        with tempfile.TemporaryDirectory() as tmp:
            path = Path(tmp) / "equivalence.csv"
            old = {"address": "0x7100000100", "digest": "aa", "verdict": "pass", "rules": "5", "detail": ""}
            other = {"address": "0x7100000200", "digest": "bb", "verdict": "tested", "rules": "5", "detail": ""}
            equiv_test.write_table({0x7100000100: old, 0x7100000200: other}, path)
            out = [{"file": "src/a.cpp", "address": "0x7100000100", "digest": "cc", "verdict": "contradiction",
                    "detail": "walk proof holds, but the emulator test says: input 1"}]
            equiv_test.record(out, path)
            table = equiv_test.read_table(path)
            self.assertNotIn(0x7100000100, table)
            self.assertIn(0x7100000200, table)     # a run that did not rejudge leaves other rows alone

    def test_a_rejudge_records_what_it_judged_and_takes_out_the_rest(self):
        with tempfile.TemporaryDirectory() as tmp:
            path = Path(tmp) / "equivalence.csv"
            rows = {a: {"address": f"{a:#x}", "digest": "aa", "verdict": v, "rules": "5", "detail": ""}
                    for a, v in ((0x7100000100, "pass"), (0x7100000200, "inconclusive"), (0x7100000300, "pass"))}
            equiv_test.write_table(rows, path)
            out = [{"file": "src/a.cpp", "address": "0x7100000100", "digest": "dd", "verdict": "proved",
                    "detail": "walk: ...", "rules": equiv_test.RULES, "proof": "walk", "crosscheck": "pass"},
                   {"file": "src/a.cpp", "address": "0x7100000300", "digest": "ee", "verdict": "not registers",
                    "detail": "the difference is calls: not judged"}]
            equiv_test.record(out, path, drop=equiv_test.read_table(path))
            table = equiv_test.read_table(path)
            self.assertEqual(sorted(table), [0x7100000100])
            self.assertEqual((table[0x7100000100]["verdict"], table[0x7100000100]["rules"]),
                             ("proved", str(equiv_test.RULES)))


class _Run:
    """What more_inputs reads of a finished run of the original."""
    def __init__(self, visited, outcomes, read_words=(), calls=0):
        self.visited, self.outcomes = set(visited), set(outcomes)
        self.read_words, self.read_at, self.calls = list(read_words), {}, calls

    def peek(self, w, n):
        return 0x5000


class _Image:
    relocs: dict = {}
    rodata = (0, 0)

    @staticmethod
    def in_text(off):
        return False


class _Oracle:
    """A four-instruction function, `cbz x0` first: x0 == 0 skips the second instruction and runs the third."""
    A = 0x7100000100
    CODE = (0xB4000040).to_bytes(4, "little") + bytes(12)   # cbz x0, +8; three more words

    def __init__(self, base_runs):
        self.runs = list(base_runs)
        self.preset_orig: dict = {}
        self.tried: list = []
        self.orig = type("O", (), {"sizes": {self.A: 16}, "img": _Image, "function": staticmethod(lambda a: self.CODE)})
        self.af = type("F", (), {"facts": staticmethod(lambda a: type("Facts", (), {"args": frozenset({0, 1})}))})

    def originals(self, a):
        return self.runs

    def out_of_time(self, phase):
        return False

    def run_original(self, a, seed, ovr):
        self.tried.append(dict(ovr))
        if ovr.get(("r", 0)) == 0:
            return _Run({a, a + 8, a + 12}, {(a, True)})
        return _Run({a, a + 4, a + 12}, {(a, False)})


@unittest.skipIf(port_lift is None, "pyelftools or capstone is not installed")
class MoreInputs(unittest.TestCase):
    A = _Oracle.A

    def test_the_null_argument_is_tried_and_kept_for_what_it_reaches(self):
        oracle = _Oracle([(0, {}, _Run({self.A, self.A + 4, self.A + 12}, {(self.A, False)}))])
        self.assertEqual(equiv_test.more_inputs(oracle, self.A), 1)
        seed, ovr, run = oracle.runs[-1]
        self.assertEqual(ovr, {("r", 0): 0})
        self.assertIn(self.A + 8, run.visited)
        self.assertEqual(equiv_test.more_inputs(oracle, self.A), 0)       # everything is covered: no run at all
        self.assertEqual(len(oracle.runs), 2)

    def test_a_branch_outcome_alone_is_worth_a_run(self):
        # every instruction ran (two runs between them), but the branch was only recorded one way
        runs = [(0, {}, _Run({self.A, self.A + 4, self.A + 12}, {(self.A, False)})),
                (1, {}, _Run({self.A, self.A + 8, self.A + 12}, set()))]
        oracle = _Oracle(runs)
        self.assertEqual(equiv_test.more_inputs(oracle, self.A), 1)
        self.assertIn((self.A, True), oracle.runs[-1][2].outcomes)

    def test_a_run_that_reaches_nothing_new_is_not_kept(self):
        oracle = _Oracle([(0, {}, _Run({self.A, self.A + 4, self.A + 12}, {(self.A, False)}))])
        oracle.run_original = lambda a, seed, ovr: _Run({a, a + 4, a + 12}, {(a, False)})
        self.assertEqual(equiv_test.more_inputs(oracle, self.A), 0)
        self.assertEqual(len(oracle.runs), 1)

    def test_outcomes_of_other_code_do_not_count(self):
        oracle = _Oracle([(0, {}, _Run({self.A, self.A + 4, self.A + 12}, {(self.A, False)}))])
        oracle.run_original = lambda a, seed, ovr: _Run({a, a + 4, a + 12}, {(a, False), (0x7100999000, True)})
        self.assertEqual(equiv_test.more_inputs(oracle, self.A), 0)


CMP_W8_5, B_HI, B_NE, BR_X10, NOP = 0x7100151F, 0x54000208, 0x54000201, 0xD61F0140, 0xD503201F


@unittest.skipIf(port_lift is None, "pyelftools or capstone is not installed")
class JumpTables(unittest.TestCase):
    def test_a_bounds_check_before_an_indirect_branch_is_a_table(self):
        self.assertEqual(equiv_test.jump_table_bounds(words(CMP_W8_5, B_HI, NOP, NOP, BR_X10)), [5])

    def test_no_indirect_branch_no_table(self):
        self.assertEqual(equiv_test.jump_table_bounds(words(CMP_W8_5, B_HI, NOP, NOP)), [])

    def test_a_signed_or_equality_test_is_not_a_bounds_check(self):
        self.assertEqual(equiv_test.jump_table_bounds(words(CMP_W8_5, B_NE, NOP, BR_X10)), [])

    def test_a_large_bound_is_left_to_the_other_values(self):
        cmp_w8_200 = 0x7103211F  # cmp w8, #0xc8
        self.assertEqual(equiv_test.jump_table_bounds(words(cmp_w8_200, B_HI, BR_X10)), [])


class EqualVariants(unittest.TestCase):
    INSIDE = staticmethod(lambda pc: 0x100 <= pc < 0x200)

    def test_a_word_holding_one_side_takes_the_other(self):
        held = {0x10: 0x5000, 0x18: 0x7}.get
        out = equiv_test.equal_variants([(0x104, 0x5000, 0x6008)], [0x10, 0x18], held, self.INSIDE)
        self.assertEqual(out, [(0x10, 0x6008)])

    def test_both_directions(self):
        held = {0x10: 0x5000, 0x18: 0x6008}.get
        out = equiv_test.equal_variants([(0x104, 0x5000, 0x6008)], [0x10, 0x18], held, self.INSIDE)
        self.assertEqual(sorted(out), [(0x10, 0x6008), (0x18, 0x5000)])

    def test_equal_sides_and_other_code_are_skipped(self):
        held = {0x10: 0x5000}.get
        self.assertEqual(equiv_test.equal_variants([(0x104, 0x5000, 0x5000)], [0x10], held, self.INSIDE), [])
        self.assertEqual(equiv_test.equal_variants([(0x904, 0x5000, 0x6000)], [0x10], held, self.INSIDE), [])

    def test_a_32_bit_compare_matches_the_low_half(self):
        held = {0x10: 0xABCD00000005}.get
        self.assertEqual(equiv_test.equal_variants([(0x104, 5, 9)], [0x10], held, self.INSIDE), [(0x10, 9)])

    def test_bounded(self):
        held = {0x10: 1}.get
        compares = [(0x104, 1, 100 + i) for i in range(40)]
        self.assertEqual(len(equiv_test.equal_variants(compares, [0x10], held, self.INSIDE, limit=4)), 4)


@unittest.skipIf(port_lift is None, "pyelftools or capstone is not installed")
class MoreInputsEqual(unittest.TestCase):
    """A pointer-equality branch: only a word set to the other side of the run's compare reaches it."""
    A = _Oracle.A

    def test_the_compare_is_made_equal(self):
        import pcode_emu
        w = pcode_emu.BASE + 0x40000
        base = _Run({self.A, self.A + 4, self.A + 12}, {(self.A, False)}, read_words=[w])
        base.compares = [(self.A + 4, 0x5000, 0x6123)]   # the run's word held 0x5000 (_Run.peek)
        oracle = _Oracle([(0, {}, base)])
        oracle.run_original = lambda a, seed, ovr: (
            _Run({a, a + 8, a + 12}, {(a, True)}) if ovr.get(("m", w)) == 0x6123 else _Run({a, a + 4, a + 12}, {(a, False)}))
        self.assertEqual(equiv_test.more_inputs(oracle, self.A), 1)
        self.assertEqual(oracle.runs[-1][1], {("m", w): 0x6123})


if __name__ == "__main__":
    unittest.main()


class Mutants(unittest.TestCase):
    """The small breakages a `behaves` verdict must reject (equiv_test.mutants)."""
    TEXT = ("int fn_7100000100(int a, int b);\n"
            "int fn_7100000100(int a, int b) {\n"
            "    // 5 in a comment\n"
            "    if (a < 3) return b - a;\n"
            "    return a == 2 ? Box<int>::get(\"s1\") : p->q;\n"
            "}\n")

    def changed(self):
        span = equiv_test.body_span(self.TEXT, 0x7100000100)
        return [next(m for m, o in zip(t.splitlines(), self.TEXT.splitlines()) if m != o).strip()
                for t in equiv_test.mutants(self.TEXT, span)]

    def test_the_body_of_the_definition_not_the_declaration(self):
        lo, hi = equiv_test.body_span(self.TEXT, 0x7100000100)
        self.assertTrue(self.TEXT[lo:hi].strip().startswith("// 5"))

    def test_constants_comparisons_and_subtractions_change_one_at_a_time(self):
        got = self.changed()
        self.assertIn("if (a <= 3) return b - a;", got)
        self.assertIn("if (a < 2) return b - a;", got)
        self.assertIn("if (a < 3) return a - b;", got)
        self.assertIn('return a != 2 ? Box<int>::get("s1") : p->q;', got)

    def test_comments_strings_templates_and_arrows_are_left_alone(self):
        for line in self.changed():
            self.assertNotIn("6 in a comment", line)
            self.assertNotIn('"s2"', line)
            self.assertNotIn("Box<=int", line)
            self.assertIn("->q", line if "->" in line else "->q")

    def test_no_definition_no_span(self):
        self.assertIsNone(equiv_test.body_span("int fn_7100000100(int a);\n", 0x7100000100))


CMP_W8_6, CMP_W8_3 = 0x7100191F, 0x71000D1F   # cmp w8, #6; cmp w8, #3


@unittest.skipIf(port_lift is None, "pyelftools or capstone is not installed")
class KillValues(unittest.TestCase):
    """What a targeted search tries first on a mutant that passed (equiv_test.kill_values)."""

    def test_the_changed_constant_and_its_neighbours_come_first(self):
        got = equiv_test.kill_values(words(CMP_W8_5, B_NE), words(CMP_W8_5, B_NE), words(CMP_W8_6, B_NE))
        self.assertEqual(got[:2], [6, 7])
        for v in (4, 5, 8, 0, 1, 2, 0xFFFFFFFF, 0xFFFFFFFFFFFFFFFF):
            self.assertIn(v, got)

    def test_the_original_s_compare_constants_are_tried_even_when_no_immediate_changed(self):
        got = equiv_test.kill_values(words(CMP_W8_3, B_NE), words(CMP_W8_5, B_HI), words(CMP_W8_5, B_HI))
        self.assertIn(3, got)
        self.assertIn(4, got)

    def test_no_value_twice_and_none_negative(self):
        got = equiv_test.kill_values(words(CMP_W8_5), words(CMP_W8_5), words(CMP_W8_6))
        self.assertEqual(len(got), len(set(got)))
        self.assertTrue(all(v >= 0 for v in got))


@unittest.skipIf(port_lift is None, "pyelftools or capstone is not installed")
class KillCandidates(unittest.TestCase):
    """The inputs a mutant that passed is run on (equiv_test.kill_candidates)."""
    A = _Oracle.A

    def candidates(self, base, values):
        oracle = _Oracle([(0, {}, base)])
        return list(equiv_test.kill_candidates(oracle, self.A, oracle.runs, values))

    def test_the_first_value_is_tried_on_every_input_before_the_second(self):
        import pcode_emu
        w = pcode_emu.BASE + 0x40000
        got = self.candidates(_Run({self.A}, set(), read_words=[w], calls=1), [6, 7])
        firsts = [o for _, o in got[:4]]
        self.assertEqual(firsts, [{("r", 0): 6}, {("r", 1): 6}, {("m", w): 6}, {("c", 1): 6}])
        self.assertEqual(got[4][1], {("r", 0): 7})

    def test_a_run_is_never_tried_twice_and_includes_pairs(self):
        got = self.candidates(_Run({self.A}, set()), [0, 5])
        keys = [(s, tuple(sorted(o.items()))) for s, o in got]
        self.assertEqual(len(keys), len(set(keys)))
        self.assertIn({("r", 0): 5, ("r", 1): 5}, [o for _, o in got])

    def test_a_compare_is_made_equal(self):
        import pcode_emu
        w = pcode_emu.BASE + 0x40000
        base = _Run({self.A}, set(), read_words=[w])
        base.compares = [(self.A + 4, 0x5000, 0x6123)]   # the run's word held 0x5000 (_Run.peek)
        self.assertIn({("m", w): 0x6123}, [o for _, o in self.candidates(base, [1])])


class IrFunction(unittest.TestCase):
    """The optimised IR of one function, without what does not bear on its meaning (equiv_test.ir_function)."""
    LL = ("; ModuleID = 'x.cpp'\n"
          "define i32 @_Z3fooi(i32 %0) local_unnamed_addr #0 {\n"
          "  %2 = icmp slt i32 %0, 3, !dbg !12\n"
          "  %3 = load i32, i32* @g, align 4, !tbaa !5\n"
          "  ret i32 %3 ; the result\n"
          "}\n"
          "define void @_Z3barv() #1 {\n  ret void\n}\n")

    def test_metadata_attributes_and_comments_do_not_count(self):
        other = self.LL.replace("!dbg !12", "!dbg !40").replace("#0", "#7").replace("!tbaa !5", "!tbaa !9")
        self.assertEqual(equiv_test.ir_function(self.LL, "_Z3fooi"), equiv_test.ir_function(other, "_Z3fooi"))

    def test_a_changed_constant_or_predicate_counts(self):
        f = equiv_test.ir_function(self.LL, "_Z3fooi")
        self.assertNotEqual(f, equiv_test.ir_function(self.LL.replace("i32 %0, 3", "i32 %0, 4"), "_Z3fooi"))
        self.assertNotEqual(f, equiv_test.ir_function(self.LL.replace("slt", "sle"), "_Z3fooi"))

    def test_only_the_named_function(self):
        self.assertNotIn("_Z3barv", equiv_test.ir_function(self.LL, "_Z3fooi"))
        self.assertIsNone(equiv_test.ir_function(self.LL, "_Z3bazv"))

    def test_the_program_counts_every_function(self):
        # a mutant in an out-of-line callee (a comparator) leaves the function itself unchanged
        callee = self.LL.replace("ret void", "store i32 1, i32* @g\n  ret void")
        self.assertEqual(equiv_test.ir_function(self.LL, "_Z3fooi"), equiv_test.ir_function(callee, "_Z3fooi"))
        self.assertNotEqual(equiv_test.ir_program(self.LL), equiv_test.ir_program(callee))

    def test_the_program_leaves_out_the_module_name_and_metadata(self):
        other = ("; ModuleID = 'y_2.cpp'\nsource_filename = \"y_2.cpp\"\n" + self.LL.split("\n", 1)[1]
                 + "!12 = !DILocation(line: 3)\nattributes #0 = { nounwind }\n")
        self.assertEqual(equiv_test.ir_program(self.LL), equiv_test.ir_program(other))
        self.assertIsNone(equiv_test.ir_program("; ModuleID = 'x'\n"))


def adrp(rd, pages):
    return 0x90000000 | ((pages & 3) << 29) | ((pages >> 2) << 5) | rd


def ldr(rt, rn, off):
    return 0xF9400000 | ((off // 8) << 10) | (rn << 5) | rt


def add(rd, rn, imm):
    return 0x91000000 | (imm << 10) | (rn << 5) | rd


def ldarb(rt, rn):
    return 0x08DFFC00 | (rn << 5) | rt


def mov(rd, rm):
    return 0xAA0003E0 | (rm << 16) | rd


BL = 0x94000010


@unittest.skipIf(port_lift is None, "pyelftools or capstone is not installed")
class OriginalTargets(unittest.TestCase):
    """The addresses a made-up original forms, in order: a guard through a GOT slot and tested with ldarb, a
    static formed directly, and the guard formed again for __cxa_guard_acquire."""
    A = 0x7100000000
    PAGE = A + 0x1000
    SLOTS = {PAGE + 0xB20: 0x7172000358, PAGE + 0xB30: 0x7172000400}   # GOT slot -> what it holds

    def code(self):
        return words(adrp(8, 1), ldr(8, 8, 0xB20), ldarb(8, 8),           # the guard's check
                     adrp(9, 1), add(9, 9, 0x350), mov(0, 9), BL,         # a static's address, a call
                     adrp(0, 1), ldr(0, 0, 0xB20), BL,                     # the guard again (x0)
                     adrp(1, 1), ldr(1, 1, 0xB30))                         # an object through its slot

    def test_targets_through_the_got_direct_and_acquire_loaded(self):
        got = equiv_test.original_targets(self.code(), self.A, self.SLOTS.get)
        self.assertEqual(got, [(0x7172000358, True, True), (self.PAGE + 0x350, False, False),
                               (0x7172000400, True, False)])

    def test_a_load_from_a_slot_the_image_does_not_relocate_is_a_plain_load(self):
        got = equiv_test.original_targets(words(adrp(8, 1), ldr(8, 8, 0xB28)), self.A, self.SLOTS.get)
        self.assertEqual(got, [(self.PAGE + 0xB28, False, False)])

    def test_a_call_forgets_what_the_caller_saved_registers_held(self):
        # x8 holds the guard's address, then a call: an ldarb through x8 after it tests something else
        code = words(adrp(8, 1), ldr(8, 8, 0xB20), BL, ldarb(9, 8))
        self.assertEqual(equiv_test.original_targets(code, self.A, self.SLOTS.get), [(0x7172000358, True, False)])


class PairStatics(unittest.TestCase):
    """Our unnamed statics paired with the original's addresses (equiv_test.pair_statics)."""
    GUARD, OBJ, DTOR = "_ZGVZ3foovE1s", "_ZZ3foovE1s", "_ZN3BarD1Ev"
    NAMED = {"g_unk_7101d00000": 0x7101D00000, "__dso_handle": 0x7101A19000}

    @staticmethod
    def writable(t):
        return 0x7101C00000 <= t < 0x7180000000

    def pair(self, ours, theirs, function=lambda t: False):
        return equiv_test.pair_statics(ours, theirs, self.NAMED.get, self.writable, function)

    def test_a_guard_and_its_object_through_the_got(self):
        ours = [(self.GUARD, 0, True), (self.OBJ, 0, True), ("__dso_handle", 0, False)]
        theirs = [(0x7172000358, True, True), (0x7172000400, True, False), (0x7101A19000, False, False)]
        self.assertEqual(self.pair(ours, theirs), {self.GUARD: 0x7172000358, self.OBJ: 0x7172000400})

    def test_a_named_global_is_set_aside_before_pairing(self):
        ours = [("g_unk_7101d00000", 0, True), (self.OBJ, 8, True)]
        theirs = [(0x7101D00000, True, False), (0x7172000408, True, False)]
        self.assertEqual(self.pair(ours, theirs), {self.OBJ: 0x7172000400})   # (the addend comes off)

    def test_counts_that_differ_pair_nothing(self):
        ours = [(self.OBJ, 0, False)]
        theirs = [(0x7172000400, False, False), (0x7172000500, False, False)]
        self.assertEqual(self.pair(ours, theirs), {})

    def test_two_addends_must_agree_on_one_address(self):
        ours = [(self.OBJ, 0, False), (self.OBJ, 0x10, False)]
        self.assertEqual(self.pair(ours, [(0x7172000400, False, False), (0x7172000410, False, False)]),
                         {self.OBJ: 0x7172000400})
        self.assertEqual(self.pair(ours, [(0x7172000400, False, False), (0x7172000420, False, False)]), {})

    def test_a_guard_pairs_only_with_an_acquire_loaded_address(self):
        ours = [(self.GUARD, 0, True)]
        self.assertEqual(self.pair(ours, [(0x7172000358, True, False)]), {})

    def test_a_destructor_through_the_got_pairs_with_a_function(self):
        ours = [(self.GUARD, 0, True), (self.DTOR, 0, True)]
        theirs = [(0x7172000358, True, True), (0x7100123450, True, False)]
        self.assertEqual(self.pair(ours, theirs), {self.GUARD: 0x7172000358})   # (not a function start)
        self.assertEqual(self.pair(ours, theirs, lambda t: t == 0x7100123450),
                         {self.GUARD: 0x7172000358, self.DTOR: 0x7100123450})


class GuardRegions(unittest.TestCase):
    """A static belongs to the guard whose acquire and release calls its initialisation sits between."""
    G1, O1, G2, O2 = "_ZGVZ1avE1s", "_ZZ1avE1s", "_ZGVZ1bvE1s", "_ZZ1bvE1s"

    def regions(self, events):
        return equiv_test.guard_regions(events, "acq", "rel", lambda k: equiv_test.is_guard(k[0]))

    def ours(self):
        f = lambda s: ("form", (s, 0, True))   # noqa: E731
        return [f(self.G1), f(self.G2), f(self.G1), ("call", "acq"), f(self.O1), ("call", "ctor"), f(self.G1),
                ("call", "rel"), f(self.G2), ("call", "acq"), f(self.O2), f(self.G2), ("call", "rel")]

    def test_each_guard_s_initialisation(self):
        self.assertEqual(self.regions(self.ours()), {(self.G1, 0, True): {(self.O1, 0, True), (self.G1, 0, True)},
                                                     (self.G2, 0, True): {(self.O2, 0, True), (self.G2, 0, True)}})

    def test_statics_paired_crosswise_pair_through_their_guards(self):
        ours = [(self.G1, 0, True), (self.G2, 0, True), (self.O1, 0, True), (self.O2, 0, True)]
        theirs = [(0x7172000100, True, True), (0x7172000200, True, True), (0x7172000110, True, False),
                  (0x7172000210, True, False)]
        writable = lambda t: True   # noqa: E731
        right = {(0x7172000100, True): {(0x7172000110, True)}, (0x7172000200, True): {(0x7172000210, True)}}
        mine = self.regions(self.ours())
        got = equiv_test.pair_statics(ours, theirs, lambda s: None, writable, regions=(mine, right))
        self.assertEqual(got, {self.G1: 0x7172000100, self.G2: 0x7172000200, self.O1: 0x7172000110,
                               self.O2: 0x7172000210})
        # The original initialises the objects the other way round (its first-formed order is not the guards'):
        # each object is the one its guard's initialisation forms (since 2026-12-02; before, nothing was paired).
        crossed = {(0x7172000100, True): {(0x7172000210, True)}, (0x7172000200, True): {(0x7172000110, True)}}
        self.assertEqual(equiv_test.pair_statics(ours, theirs, lambda s: None, writable, regions=(mine, crossed)),
                         {self.G1: 0x7172000100, self.G2: 0x7172000200, self.O1: 0x7172000210,
                          self.O2: 0x7172000110})
        # ... and when a guard's initialisation forms no object of the original's, nothing is paired.
        empty = {(0x7172000100, True): set(), (0x7172000200, True): {(0x7172000110, True)}}
        self.assertEqual(equiv_test.pair_statics(ours, theirs, lambda s: None, writable, regions=(mine, empty)), {})


class _Rel:
    def __init__(self, type, symbol, addend=0):
        self.type, self.symbol, self.addend = type, symbol, addend


class ObjectTargets(unittest.TestCase):
    def test_first_use_order_without_branches_and_calls(self):
        relocs = {0x10: _Rel(311, "_ZGVZ3foovE1s"), 0x14: _Rel(312, "_ZGVZ3foovE1s"), 0x18: _Rel(283, "__cxa_guard_acquire"),
                  0x1c: _Rel(275, "_ZZ3foovE1s", 8), 0x20: _Rel(277, "_ZZ3foovE1s", 8), 0x30: _Rel(311, "_ZGVZ3foovE1s")}
        self.assertEqual(equiv_test.object_targets(relocs),
                         [("_ZGVZ3foovE1s", 0, True), ("_ZZ3foovE1s", 8, False)])
        self.assertEqual(equiv_test.object_events(relocs),
                         [("form", ("_ZGVZ3foovE1s", 0, True)), ("call", "__cxa_guard_acquire"),
                          ("form", ("_ZZ3foovE1s", 8, False)), ("form", ("_ZGVZ3foovE1s", 0, True))])
        self.assertTrue(equiv_test.is_guard("_ZGVZ3foovE1s"))
        self.assertTrue(equiv_test.is_static("_ZZ3foovE1s"))
        self.assertFalse(equiv_test.is_static("_ZN3BarD1Ev"))


@unittest.skipIf(port_lift is None, "pyelftools or capstone is not installed")
class TargetedInputs(unittest.TestCase):
    """Inputs aimed at a compare: the word or call result holding one side set to the other, or just past."""

    def test_float_neighbours_step_one_ulp_either_way(self):
        import pcode_emu
        one = pcode_emu.f_to(1.0, 4)
        self.assertEqual(equiv_test.neighbours(one, 4, True), [one, one + 1, one - 1])
        self.assertEqual(equiv_test.neighbours(5, 4, False), [5, 6, 4])
        self.assertEqual(equiv_test.neighbours(0, 4, False), [0, 1, 0xFFFFFFFF])

    def test_a_float_in_the_high_half_of_a_word_is_set_alone(self):
        import pcode_emu
        x, y = pcode_emu.f_to(2.5, 4), pcode_emu.f_to(7.0, 4)
        word = 0x11223344 | (x << 32)                      # an unrelated field, then the compared float
        out = equiv_test.placed_variants([(x, y, 4, True)], [0x100], {0x100: word}.get)
        self.assertEqual(out[0], (0x100, 0x11223344 | (y << 32)))
        self.assertEqual([v >> 32 for _, v in out], equiv_test.neighbours(y, 4, True))
        self.assertTrue(all(v & 0xFFFFFFFF == 0x11223344 for _, v in out))

    def test_an_integer_side_already_equal_gives_only_its_neighbours(self):
        out = equiv_test.placed_variants([(5, 5, 4, False)], [0x100], {0x100: 5}.get)
        self.assertEqual(out, [(0x100, 6), (0x100, 4)])

    def test_bounded(self):
        out = equiv_test.placed_variants([(1, 9, 4, False)], [8 * i for i in range(100)], lambda w: 1, limit=10)
        self.assertEqual(len(out), 10)

    def test_a_call_result_compared_is_set_through_its_override(self):
        import pcode_emu
        f2 = pcode_emu.f_to(2.5, 4)            # the second call's f32 result (n + 0.5)
        zero = pcode_emu.f_to(0.0, 4)
        out = equiv_test.result_variants([(f2, zero, 4, True)], [0x55, 0x66], [pcode_emu.f_to(1.5, 4), f2])
        self.assertEqual(out[0], (("f", 2), zero))
        self.assertIn((("f", 2), 1), out)      # (the smallest float above 0.0: b.ls's other way)
        out = equiv_test.result_variants([(0x66, 0x80, 4, False)], [0x55, 0x66], [])
        self.assertEqual(out, [(("c", 2), 0x80), (("c", 2), 0x81), (("c", 2), 0x7F)])
        # an out-parameter word the callee filled, compared with a pointer the function made (p == &pool->empty)
        out = equiv_test.result_variants([(0x5000AB, 0x7100C010, 8, False)], [], [], [((1, 0, 8), 0x5000AB)])
        self.assertEqual(out[0], (("o", (1, 0, 8)), 0x7100C010))

    def test_compares_outside_the_function_are_left_out(self):
        base = type("R", (), {"compares": [(0x104, 1, 2), (0x904, 3, 4)], "fcompares": [(0x108, 5, 6, 4)]})
        self.assertEqual(equiv_test.compared(base, lambda pc: 0x100 <= pc < 0x200),
                         [(1, 2, 4, False), (5, 6, 4, True)])

    def test_the_compares_of_a_branch_still_one_way_come_first_and_once(self):
        base = type("R", (), {"compares": [(0x104, 1, 2), (0x104, 1, 2)], "fcompares": [(0x108, 5, 6, 4)]})
        self.assertEqual(equiv_test.compared(base, lambda pc: True, {0x108}), [(5, 6, 4, True), (1, 2, 4, False)])

    def test_the_compares_that_feed_each_branch(self):
        # cmp w8, #5; b.hi; fcmp s0, s1; fccmp s1, s3, #8, ls; b.lt; cbz x0
        code = words(CMP_W8_5, B_HI, 0x1E212000, 0x1E239428, 0x5400000B, 0xB4000040)
        self.assertEqual(equiv_test.feeding(code, 0x100), {0x104: [0x100], 0x110: [0x108, 0x10C], 0x114: []})


@unittest.skipIf(port_lift is None, "pyelftools or capstone is not installed")
class MachineInputs(unittest.TestCase):
    """The emulator's new inputs: a call's f32 result, a callee's write, and the words loaded again after a
    call (pcode_emu.Machine); fcmp_regs on made-up instruction words."""
    W = 0x7200000000

    def machine(self, overrides=None):
        import types
        import pcode_emu
        db = {"ops": {}, "userops": {}, "opcodes": {}}
        image = types.SimpleNamespace(end=pcode_emu.BASE, bss_end=pcode_emu.BASE, text=(pcode_emu.BASE,) * 2, data=b"")
        facts = types.SimpleNamespace(args=frozenset({0}), wide=frozenset({0}), stack_slots=0)
        m = pcode_emu.Machine(db, image, 2, lambda a: False, lambda a: 0, None, lambda t: None, lambda t: facts, {},
                              overrides=overrides or {}, track=True)
        m.setup()
        return m

    def test_a_call_s_f32_result(self):
        import pcode_emu
        m = self.machine()
        m.call(0x7100001000)
        self.assertEqual(m.reg(pcode_emu.Q0, 4), pcode_emu.f_to(1.5, 4))
        m = self.machine({("f", 1): pcode_emu.f_to(-1.0, 4)})
        m.call(0x7100001000)
        self.assertEqual(m.reg(pcode_emu.Q0, 4), pcode_emu.f_to(-1.0, 4))

    def test_a_callee_s_write_and_the_word_loaded_again(self):
        m = self.machine({("w", (2, self.W)): 0x1234})
        before = m.load(self.W, 8)
        m.call(0x7100001000)
        self.assertEqual(m.load(self.W, 8), before)           # call 1 leaves it
        m.call(0x7100001000)
        self.assertEqual(m.load(self.W, 8), 0x1234)           # call 2 writes it
        self.assertEqual(m.reloads, [(1, self.W, 0), (2, self.W, 0)])
        self.assertEqual(m.read_words, [self.W])              # (an input once, as before)

    def test_fcmp_forms(self):
        import pcode_emu
        self.assertEqual(pcode_emu.fcmp_regs(0x1E212000), (0, 1, 4))        # fcmp s0, s1
        self.assertEqual(pcode_emu.fcmp_regs(0x1E202008), (0, None, 4))     # fcmp s0, #0.0
        self.assertEqual(pcode_emu.fcmp_regs(0x1E202018), (0, None, 4))     # fcmpe s0, #0.0
        self.assertEqual(pcode_emu.fcmp_regs(0x1E612000), (0, 1, 8))        # fcmp d0, d1
        self.assertEqual(pcode_emu.fcmp_regs(0x1E239428), (1, 3, 4))        # fccmp s1, s3, #8, ls
        self.assertIsNone(pcode_emu.fcmp_regs(0x1E212800))                  # fadd s0, s0, s1
        self.assertIsNone(pcode_emu.fcmp_regs(0x6B01001F))                  # cmp w0, w1


class PartingWords(unittest.TestCase):
    """Where a mutant's run and the original's read different words (equiv_test.parting_words)."""

    def test_a_word_only_one_run_read_in_the_order_read(self):
        self.assertEqual(equiv_test.parting_words([1, 2, 3], [1, 2, 3, 4, 5]), [4, 5])   # one element further
        self.assertEqual(equiv_test.parting_words([1, 2, 3, 4], [1, 2, 3]), [4])          # one short
        self.assertEqual(equiv_test.parting_words([1, 2], [2, 1]), [])


@unittest.skipIf(port_lift is None, "pyelftools or capstone is not installed")
class KillFocus(unittest.TestCase):
    A = _Oracle.A

    def test_the_parting_words_come_first_and_late_words_are_set_too(self):
        import pcode_emu
        late = [pcode_emu.BASE + 0x40000 + 8 * i for i in range(40)]
        base = _Run({self.A}, set(), read_words=late)
        oracle = _Oracle([(0, {}, base)])
        got = list(equiv_test.kill_candidates(oracle, self.A, oracle.runs, [7], {id(base): [late[-1]]}))
        self.assertEqual(got[0][1], {("m", late[-1]): 7})
        self.assertIn({("m", late[35]): 7}, [o for _, o in got])   # past the first SYS_READ words


class MinorShards(unittest.TestCase):
    """--minor --shard K/N: every function in exactly one part, the parts of similar size."""

    def test_disjoint_and_covering(self):
        addresses = [0x7100000000 + 16 * i for i in range(2000)]   # (16-aligned: no part may be left empty)
        for n in (1, 2, 4, 7):
            parts = [{a for a in addresses if equiv_test.in_shard(a, (k, n))} for k in range(1, n + 1)]
            self.assertEqual(sum(len(p) for p in parts), len(addresses))
            self.assertEqual(set().union(*parts), set(addresses))
            for p in parts:
                self.assertGreater(len(p), len(addresses) / n / 2)

    def test_deterministic(self):
        self.assertEqual([equiv_test.in_shard(0x7100123450, (k, 4)) for k in range(1, 5)].count(True), 1)
        self.assertEqual(equiv_test.in_shard(0x7100123450, (2, 4)), equiv_test.in_shard(0x7100123450, (2, 4)))


class Resume(unittest.TestCase):
    """--json's .jsonl companion, one verdict per line as it is reached, and --resume reading it back."""

    def setUp(self):
        self.saved = dict(equiv_test.DONE)

    def tearDown(self):
        equiv_test.DONE.clear()
        equiv_test.DONE.update(self.saved)

    def test_progress_path(self):
        self.assertEqual(equiv_test.progress_path(Path("b/anykind_1.json")), Path("b/anykind_1.jsonl"))
        self.assertIsNone(equiv_test.progress_path(None))

    def test_round_trip_and_half_line(self):
        with tempfile.TemporaryDirectory() as tmp:
            p = Path(tmp) / "run.jsonl"
            p.write_text("", encoding="utf-8")
            equiv_test.append_verdict(p, {"file": "src/a.cpp", "address": "0x7100000100", "digest": "a1:x",
                                          "verdict": "behaves", "detail": "d", "_src": object()})
            equiv_test.append_verdict(p, {"file": "src/a.cpp", "address": "", "verdict": "inconclusive",
                                          "detail": "does not compile"})
            equiv_test.append_verdict(None, {"address": "0x1"})   # no --json: nothing written, no error
            with p.open("a", encoding="utf-8") as fh:
                fh.write('{"file": "src/b.cpp", "address": "0x71000')   # a run stopped mid-line
            done = equiv_test.read_resume([p])
            self.assertEqual(list(done), [0x7100000100])
            self.assertEqual(done[0x7100000100]["verdict"], "behaves")
            self.assertNotIn("_src", done[0x7100000100])
            self.assertEqual(done[0x7100000100]["rules"], equiv_test.RULES)

    def test_json_list_and_later_file_wins(self):
        with tempfile.TemporaryDirectory() as tmp:
            a, b = Path(tmp) / "a.json", Path(tmp) / "b.jsonl"
            a.write_text('[{"address": "0x10", "digest": "a1:x", "verdict": "fail", "detail": ""}]',
                         encoding="utf-8")
            b.write_text('{"address": "0x10", "digest": "a1:y", "verdict": "behaves", "detail": ""}\n',
                         encoding="utf-8")
            self.assertEqual(equiv_test.read_resume([a, b])[0x10]["verdict"], "behaves")
            self.assertEqual(equiv_test.read_resume([b, a])[0x10]["verdict"], "fail")

    def test_release_drops_one_function_s_state_and_no_other(self):
        # (a run over a long list holds steady memory: what judging a function left is dropped after its verdict)
        import gc
        import types
        import weakref

        class Run:   # stands for an emulator machine and the memory it holds
            pass
        done, next_one = Run(), Run()
        gone = weakref.ref(done)
        oracle = types.SimpleNamespace(orig_runs={0x10: [(0, {}, done)], 0x20: [(0, {}, next_one)]},
                                       retry_runs={(0x10, 0, ()): done}, dicts={0x10: (1,), 0x20: (2,)})
        tables = (equiv_test.LAST, equiv_test.EXTRA, equiv_test.EQUIVALENT, equiv_test.ALIAS_STATS)
        saved = [dict(t) for t in tables]
        try:
            for t in tables:
                t[0x10] = ([(0, {}, done)], None)
                t[0x20] = ([(0, {}, next_one)], None)
            equiv_test.release(oracle, 0x10)
            del done
            gc.collect()
            self.assertIsNone(gone())
            self.assertEqual((list(oracle.orig_runs), oracle.retry_runs, list(oracle.dicts)), ([0x20], {}, [0x20]))
            for t in tables:
                self.assertNotIn(0x10, t)
                self.assertIn(0x20, t)
        finally:
            for t, s in zip(tables, saved):
                t.clear()
                t.update(s)

    def test_resumed_needs_same_code_and_rules(self):
        equiv_test.DONE.clear()
        equiv_test.DONE[0x10] = {"address": "0x10", "digest": "a1:x", "verdict": "behaves", "rules": equiv_test.RULES}
        equiv_test.DONE[0x20] = {"address": "0x20", "digest": "a1:x", "verdict": "fail",
                                 "rules": equiv_test.RULES - 1}
        self.assertEqual(equiv_test.resumed(0x10, "a1:x")["verdict"], "behaves")
        self.assertIsNone(equiv_test.resumed(0x10, "a1:changed"))
        self.assertIsNone(equiv_test.resumed(0x20, "a1:x"))   # reached under older rules: judged again
        self.assertIsNone(equiv_test.resumed(0x30, "a1:x"))


# A stand-in for a supervised worker (equiv_test.supervise): it judges 0x10, 0x20 and 0x30 in order, takes the
# verdicts its progress file holds as resumed, says which function it starts and appends each verdict, as main()
# does under WORKER. The function at 0x20 is the heavy one: argv[1] says how ("sleep", "exit" or "light").
FAKE_WORKER = r"""
import json, os, sys, time
files = json.loads(os.environ["DREAD_EQUIV_WORKER"])
done = {}
for line in open(files["progress"], encoding="utf-8"):
    o = json.loads(line)
    done[o["address"]] = o
out = []
for a in ("0x10", "0x20", "0x30"):
    if a in done:
        out.append(done[a])
        continue
    row = {"file": "src/a.cpp", "address": a, "digest": "a2:" + a, "size": 8, "kind": "calls"}
    with open(files["starts"], "a", encoding="utf-8") as fh:
        fh.write(json.dumps(row) + "\n")
    if a == "0x20" and sys.argv[1] == "sleep":
        time.sleep(60)
    if a == "0x20" and sys.argv[1] == "exit":
        sys.exit(7)
    if a == "0x20" and sys.argv[1] == "heavy":
        time.sleep(0.5)   # (the supervisor's measure() says it is past the limit meanwhile)
    v = {**row, "verdict": "behaves", "detail": ""}
    with open(files["progress"], "a", encoding="utf-8") as fh:
        fh.write(json.dumps(v) + "\n")
    out.append(v)
with open(files["out"], "w", encoding="utf-8") as fh:
    json.dump(out, fh)
"""


class Limits(unittest.TestCase):
    """--max-seconds-per-function and --max-memory-mb: a function past a limit is `inconclusive`, never recorded,
    and the run goes on with the next one in a new worker (no game files: a stand-in worker)."""

    def run_workers(self, how, **kw):
        import sys
        with tempfile.TemporaryDirectory() as tmp:
            tmp = Path(tmp)
            script = tmp / "worker.py"
            script.write_text(FAKE_WORKER, encoding="utf-8")
            files = equiv_test.WorkerFiles(str(tmp / "progress.jsonl"), str(tmp / "starts.jsonl"),
                                           str(tmp / "out.json"))
            Path(files.progress).write_text("", encoding="utf-8")
            kw.setdefault("measure", lambda pid: 0)
            got = equiv_test.supervise(kw.pop("seconds", None), kw.pop("memory", None), files,
                                       command=[sys.executable, str(script), how], poll=0.05, **kw)
            progress = equiv_test.read_jsonl(Path(files.progress))
        return got, progress

    def verdicts(self, got):
        return [(o["address"], o["verdict"], o.get("limit")) for o in got]

    def test_a_function_past_the_time_limit_is_stopped_and_the_run_goes_on(self):
        got, progress = self.run_workers("sleep", seconds=1.0)
        self.assertEqual(self.verdicts(got), [("0x10", "behaves", None), ("0x20", "inconclusive", "time"),
                                              ("0x30", "behaves", None)])
        self.assertTrue(got[1]["detail"].startswith("limit: time ("))
        self.assertEqual(got[1]["digest"], "a2:0x20")   # (the row the worker started it with)
        self.assertEqual([o["address"] for o in progress], ["0x10", "0x20", "0x30"])   # each once

    def test_a_function_past_the_memory_limit_is_stopped_and_the_run_goes_on(self):
        holder = {}

        def measure(pid):   # past the limit while the worker judges 0x20
            lines = equiv_test.read_jsonl(Path(holder["starts"]))
            return 2 ** 40 if lines and lines[-1]["address"] == "0x20" else 2 ** 20
        orig = equiv_test.supervise

        def spy(seconds, memory, files, **kw):
            holder["starts"] = files.starts
            return orig(seconds, memory, files, **kw)
        from unittest import mock
        with mock.patch.object(equiv_test, "supervise", spy):
            got, _ = self.run_workers("heavy", memory=1000, measure=measure)
        self.assertEqual(self.verdicts(got), [("0x10", "behaves", None), ("0x20", "inconclusive", "memory"),
                                              ("0x30", "behaves", None)])
        self.assertIn("past 1000 MB", got[1]["detail"])

    def test_a_worker_that_dies_on_a_function_gives_it_a_limit_verdict(self):
        got, _ = self.run_workers("exit", seconds=60.0)
        self.assertEqual(self.verdicts(got), [("0x10", "behaves", None), ("0x20", "inconclusive", "exit"),
                                              ("0x30", "behaves", None)])
        self.assertIn("exit code 7", got[1]["detail"])

    def test_under_the_limits_nothing_changes(self):
        got, _ = self.run_workers("light", seconds=60.0, memory=10 ** 6)
        self.assertEqual(self.verdicts(got), [(a, "behaves", None) for a in ("0x10", "0x20", "0x30")])

    def test_a_limit_verdict_grants_nothing_and_is_not_resumed(self):
        row = {"file": "src/a.cpp", "address": "0x7100000100", "digest": "a2:x", "_src": Path("x")}
        o = equiv_test.limit_verdict(row, "memory", "past 6000 MB after 300 s")
        self.assertEqual(o["verdict"], "inconclusive")
        self.assertNotIn("_src", o)
        self.assertNotIn(o["verdict"], (equiv_test.PROVED, equiv_test.TESTED, equiv_test.BEHAVES))
        p = equiv_test.limit_verdict({**row, "proof": "walk"}, "time", "past 1200 s")   # (its cross-check stopped)
        self.assertEqual((p["verdict"], p["limit"]), ("inconclusive", "time"))
        self.assertNotIn("proof", p)
        self.assertIn("walk proof holds", p["detail"])
        with tempfile.TemporaryDirectory() as tmp:
            p = Path(tmp) / "run.jsonl"
            equiv_test.append_verdict(p, o)
            self.assertEqual(equiv_test.read_resume([p]), {})   # (judged again by a later run)
            self.assertEqual(equiv_test.read_resume([p], limits=True)[0x7100000100]["limit"], "memory")

    def test_a_limit_verdict_is_not_written_and_leaves_the_row_it_had(self):
        with tempfile.TemporaryDirectory() as tmp:
            path = Path(tmp) / "equivalence.csv"
            old = {"address": "0x7100000100", "digest": "aa", "verdict": "behaves", "rules": "11", "detail": "x",
                   "proof": "", "crosscheck": ""}
            equiv_test.write_table({0x7100000100: old}, path)
            out = [equiv_test.limit_verdict({"file": "src/a.cpp", "address": "0x7100000100", "digest": "bb"},
                                            "time", "past 1200 s"),
                   equiv_test.limit_verdict({"file": "src/a.cpp", "address": "0x7100000200", "digest": "cc"},
                                            "memory", "past 6000 MB")]
            equiv_test.record(out, path, drop=equiv_test.read_table(path))   # (--rejudge --write: kept too)
            self.assertEqual(equiv_test.read_table(path), {0x7100000100: old})

    def test_another_process_s_memory_is_measured(self):
        import os
        import subprocess
        import sys
        import time
        p = subprocess.Popen([sys.executable, "-c", "import time; b = bytearray(64 << 20); time.sleep(30)"])
        try:
            deadline = time.monotonic() + 20
            # (the process and what it started: a venv's interpreter on Windows is a launcher of the real one)
            while equiv_test.tree_memory(p.pid) < 64 << 20 and time.monotonic() < deadline:
                time.sleep(0.1)
            self.assertGreaterEqual(equiv_test.tree_memory(p.pid), 64 << 20)
            tree = equiv_test.process_tree(p.pid)
            self.assertEqual(tree[0], p.pid)
            equiv_test.kill_tree(p.pid)
            p.wait(10)
            time.sleep(0.5)
            running = equiv_test.process_tree(os.getpid())
            self.assertEqual([q for q in tree if q in running], [])   # all of it stopped
        finally:
            p.kill()
            p.wait()
        self.assertGreater(equiv_test.process_memory(), 0)
        self.assertGreater(equiv_test.process_memory(os.getpid()), 0)
