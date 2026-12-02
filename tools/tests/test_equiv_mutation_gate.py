"""The mutation gate of a `behaves` verdict fails closed (equiv_test.survivor and Gate; 2026-12-02, the review's
V6). No game data, no compiler and no emulator: building and judging a mutant are replaced by fakes."""
import tempfile
import unittest
from pathlib import Path
from unittest import mock

from tools.tests import _path  # noqa: F401
import asmdiff
import equiv_test

A = 0x7100000100
TEXT = ("int fn_7100000100(int a) {\n"
        "    if (a < 3) return a - 1;\n"
        "    return 2;\n"
        "}\n")
OWN_CODE = b"\x00" * 8
RELOC = type("Reloc", (), {"section": None, "symbol": "g_unk_7100900000", "type": 275, "addend": 4, "data": None})()


class _Func:
    def __init__(self, code, relocs=None):
        self.symbol, self.code, self.relocs = "fn_7100000100", code, relocs or {}


class _Orig:
    def function(self, a):
        return b""


class _Ctx:
    orig = _Orig()

    def name_of(self, a):
        return None


class Gate(unittest.TestCase):
    """survivor() with each mutant's build and verdict set by the test: `outcomes[n]` is mutant n's, one of
    'fail', 'pass', 'inconclusive', 'same' (builds to the function's own code), 'nobuild', 'killed' (passes, a
    targeted input tells it apart), 'equivalent' (passes, the compiler shows it the same program)."""

    def run_gate(self, outcomes, text=TEXT, src_name="fn.cpp", root=None, budget=77.0):
        tmp = Path(self.enterContext(tempfile.TemporaryDirectory()))
        root = root or tmp
        src = root / "src" / src_name
        src.parent.mkdir(parents=True, exist_ok=True)
        src.write_text(text, encoding="utf-8")
        self.budgets = []
        self.judged_texts = []

        def nth(path):
            return int(Path(path).stem.split("_")[1])

        def compile_mutant(src_, at, mtext, mobj, n, a):
            return None if outcomes.get(n) == "nobuild" else (src_, [])

        def read_object(mobj):
            o = outcomes.get(nth(mobj))
            if o == "same":
                return [_Func(OWN_CODE)]
            if o == "reloc":   # the same bytes, a relocation's addend moved: another digest
                return [_Func(OWN_CODE, {0: RELOC})]
            return [_Func(bytes([nth(mobj) + 1]) * 8)]

        def judge(ctx, oracle, mobj, a, text_, budget_):
            self.current = nth(mobj)
            self.budgets.append(budget_)
            self.judged_texts.append(text_)
            o = outcomes.get(self.current, "inconclusive")
            return ("pass", "") if o in ("pass", "killed", "equivalent") else \
                ("fail", "") if o == "reloc" else (o, "")

        def kill(ctx, oracle, a, mobj, ret, runs, values, budget_):
            return (1, {}) if outcomes.get(nth(mobj)) == "killed" else None

        def same_program(src_, msrc, symbol, minc=None):
            return "the same optimised IR" if outcomes.get(self.current) == "equivalent" else None
        equiv_test.EXTRA.pop(A, None)
        equiv_test.EQUIVALENT.pop(A, None)
        with mock.patch.object(equiv_test, "WORK", tmp / "work"), \
                mock.patch.object(equiv_test, "ROOT", root), \
                mock.patch.object(equiv_test, "compile_mutant", compile_mutant), \
                mock.patch.object(asmdiff, "read_object", read_object), \
                mock.patch.object(equiv_test, "judge", judge), \
                mock.patch.object(equiv_test, "kill", kill), \
                mock.patch.object(equiv_test, "kill_values", lambda *a: []), \
                mock.patch.object(equiv_test, "same_program", same_program):
            return equiv_test.survivor(_Ctx(), None, src, A, "fn_7100000100", OWN_CODE,
                                       src.read_text(encoding="utf-8"), budget, equiv_test.digest(OWN_CODE, {}))

    def test_the_body_makes_eight_mutants(self):
        self.assertEqual(len(equiv_test.mutants(TEXT, equiv_test.body_span(TEXT, A))), 8)

    def test_no_body_found_is_inconclusive(self):
        g = self.run_gate({}, text="int fn_7100000200(int a) { return a < 3; }\n")
        self.assertEqual(g.where, "")
        self.assertIn("no body of the function found", g.refusal())

    def test_no_mutant_is_inconclusive(self):
        g = self.run_gate({}, text="int fn_7100000100(int a) {\n    return a;\n}\n")
        self.assertEqual(g.made, 0)
        self.assertIn("no mutant can be made", g.refusal())

    def test_enough_rejected_mutants_let_behaves_stand(self):
        g = self.run_gate({n: "fail" for n in range(8)})
        self.assertIsNone(g.refusal())
        self.assertEqual((g.made, g.tried, g.rejected, g.unjudged), (8, 8, 8, 0))

    def test_an_unjudged_mutant_is_not_rejected(self):
        g = self.run_gate({n: "inconclusive" for n in range(8)})
        self.assertEqual((g.rejected, g.unjudged), (0, 8))
        self.assertIn("only 0 mutants rejected", g.refusal())

    def test_too_few_rejected_is_inconclusive(self):
        few = equiv_test.MIN_REJECTED - 1
        g = self.run_gate({n: "fail" if n < few else "inconclusive" for n in range(8)})
        self.assertEqual(g.rejected, few)
        self.assertIn(f"only {few} mutants rejected", g.refusal())

    def test_a_mutant_with_the_function_s_own_code_is_not_counted(self):
        g = self.run_gate({n: "same" for n in range(8)})
        self.assertEqual((g.same_code, g.tried, g.rejected), (8, 0, 0))
        self.assertIsNotNone(g.refusal())

    def test_same_bytes_other_relocations_is_another_mutant(self):
        # (a constant index into a global moves a relocation's addend and leaves the bytes alone: the digest
        # tells the mutant apart from the function, its bytes alone would not)
        g = self.run_gate({n: "reloc" for n in range(8)})
        self.assertEqual((g.same_code, g.tried, g.rejected), (0, 8, 8))

    def test_a_mutant_that_does_not_build_is_not_counted(self):
        g = self.run_gate({n: "nobuild" for n in range(8)})
        self.assertEqual((g.no_build, g.tried, g.rejected), (8, 0, 0))
        self.assertIsNotNone(g.refusal())

    def test_an_equivalent_mutant_is_not_counted(self):
        g = self.run_gate({n: "equivalent" for n in range(8)})
        self.assertEqual((g.equivalent, g.rejected), (8, 0))
        self.assertIsNone(g.survivor)
        self.assertIn("only 0 mutants rejected", g.refusal())

    def test_a_mutant_told_apart_by_a_targeted_input_is_rejected(self):
        g = self.run_gate({n: "killed" for n in range(8)})
        self.assertEqual((g.rejected, g.told_apart), (8, 8))
        self.assertIsNone(g.refusal())
        self.assertEqual(len(equiv_test.EXTRA[A]), 8)

    def test_a_survivor_ends_the_gate(self):
        g = self.run_gate({0: "fail", 1: "fail", 2: "fail", 3: "fail", 4: "pass", 5: "fail"})
        self.assertIn("mutant 4 passes too", g.refusal())
        self.assertEqual(g.tried, 5)

    def test_mutants_get_the_function_s_own_budget(self):
        self.run_gate({n: "fail" for n in range(8)}, budget=123.0)
        self.assertEqual(set(self.budgets), {123.0})

    def test_the_tries_are_bounded(self):
        with mock.patch.object(equiv_test, "MUTANT_TRIES", 3):
            g = self.run_gate({n: "inconclusive" for n in range(8)})
        self.assertEqual(g.tried, 3)

    def test_the_gate_stops_at_mutants_rejected(self):
        with mock.patch.object(equiv_test, "MUTANTS", 5):
            g = self.run_gate({n: "fail" for n in range(8)})
        self.assertEqual((g.tried, g.rejected), (5, 5))

    def test_a_body_in_a_header_reaches_the_mutator(self):
        tmp = Path(self.enterContext(tempfile.TemporaryDirectory()))
        (tmp / "include" / "game").mkdir(parents=True)
        (tmp / "include" / "game" / "Box.h").write_text(
            "template <class T> struct Box {\n    int fn_7100000100(int a) {\n        return a < 3 ? 1 : 2;\n"
            "    }\n};\n", encoding="utf-8")
        g = self.run_gate({n: "fail" for n in range(8)}, text='#include "game/Box.h"\nint user() { return 0; }\n',
                          root=tmp)
        self.assertEqual(g.where, "include/game/Box.h")
        self.assertGreater(g.made, 0)
        self.assertEqual(g.rejected, min(g.made, equiv_test.MUTANTS))
        # (each mutant is judged with the header's text mutated in place of the header's own)
        self.assertEqual(len(set(self.judged_texts)), len(self.judged_texts))
        self.assertTrue(all("struct Box" in t and "return a < 3 ? 1 : 2;" not in t for t in self.judged_texts))

    def test_a_header_s_mutant_is_found_first_on_the_quote_path(self):
        import buildcfg
        tmp = Path(self.enterContext(tempfile.TemporaryDirectory()))
        header, src = tmp / "include" / "game" / "Box.h", tmp / "src" / "user.cpp"
        header.parent.mkdir(parents=True)
        src.parent.mkdir(parents=True)
        seen = []
        ok = type("Done", (), {"returncode": 0})()
        with mock.patch.object(equiv_test, "WORK", tmp / "work"), mock.patch.object(equiv_test, "ROOT", tmp), \
                mock.patch.object(buildcfg, "cxx_command", lambda s, o, extra: [str(s), *extra]), \
                mock.patch.object(equiv_test.subprocess, "run", lambda cmd, **kw: seen.append(cmd) or ok):
            msrc, extra = equiv_test.compile_mutant(src, header, "mutated", tmp / "work" / "m.o", 3, A)
        inc = tmp / "work" / "mutants" / f"{A:x}_3_inc"
        self.assertEqual(msrc, src)
        self.assertEqual(extra[:2], ["-iquote", str(inc)])
        self.assertEqual((inc / "game" / "Box.h").read_text(encoding="utf-8"), "mutated")

    def test_the_summary_counts_every_class(self):
        g = equiv_test.Gate(where="src/x.cpp", made=10, tried=6, no_build=1, same_code=2, rejected=4, told_apart=1,
                            unjudged=1, equivalent=1)
        self.assertEqual(g.summary(), "mutants 10 made, 6 tried, 4 rejected, 1 unjudged, 2 same code, 1 no build, "
                                      "1 equivalent (1 told apart by a targeted input)")


if __name__ == "__main__":
    unittest.main()
