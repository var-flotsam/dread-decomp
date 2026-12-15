"""The mutation gate of a `behaves` verdict fails closed (equiv_test.survivor and Gate; 2026-12-02, the review's
V6). No game data, no compiler and no emulator: building and judging a mutant are replaced by fakes."""
import tempfile
import time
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
MADE = 14   # the mutants TEXT's body makes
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

    def run_gate(self, outcomes, text=TEXT, src_name="fn.cpp", root=None, budget=77.0, oracle=None):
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
            if outcomes.get(n) == "stopped":   # a limit stopped its compile (tools/dread/limited.py)
                raise equiv_test.MutantStopped("exceeded the memory limit (4096 MiB)")
            return None if outcomes.get(n) == "nobuild" else (src_, [])

        def read_object(mobj):
            o = outcomes.get(nth(mobj))
            if o == "same":
                return [_Func(OWN_CODE)]
            if o == "reloc":   # the same bytes, a relocation's addend moved: another digest
                return [_Func(OWN_CODE, {0: RELOC})]
            return [_Func(bytes([nth(mobj) + 1]) * 8)]

        self.given_pcode = []

        def ensure_pcode(ctx, oracle, a, objects):
            self.given_pcode += [nth(o) for o in objects]

        def judge(ctx, oracle_, mobj, a, text_, budget_):
            self.current = nth(mobj)
            self.assertIn(self.current, self.given_pcode)   # (its words had P-code before it ran)
            self.budgets.append(budget_)
            self.judged_texts.append(text_)
            o = outcomes.get(self.current, "inconclusive")
            if o == "bound-then-fail":   # (a bound-only input, then a failing one: Oracle.check's bound_stops decides)
                return ("inconclusive", "a register only the bound holds: call 1") \
                    if getattr(oracle_, "bound_stops", False) else ("fail", "")
            return ("pass", "") if o in ("pass", "killed", "equivalent") else \
                ("fail", "") if o == "reloc" else \
                (o, f"covered {self.current} of 9 branches") if o == "inconclusive" else (o, "")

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
                mock.patch.object(equiv_test, "ensure_pcode", ensure_pcode), \
                mock.patch.object(equiv_test, "kill_values", lambda *a: []), \
                mock.patch.object(equiv_test, "same_program", same_program):
            return equiv_test.survivor(_Ctx(), oracle, src, A, "fn_7100000100", OWN_CODE,
                                       src.read_text(encoding="utf-8"), budget, equiv_test.code_identity(OWN_CODE, {}))

    def test_the_body_makes_fourteen_mutants(self):
        # (constants 6, comparison 1, operands 1, operator 1, return 4, condition 1)
        self.assertEqual(len(equiv_test.mutants(TEXT, equiv_test.body_span(TEXT, A))), MADE)

    def test_no_body_found_is_inconclusive(self):
        g = self.run_gate({}, text="int fn_7100000200(int a) { return a < 3; }\n")
        self.assertEqual(g.where, "")
        self.assertIn("no body of the function found", g.refusal())

    def test_no_mutant_is_inconclusive(self):
        g = self.run_gate({}, text="void fn_7100000100(int a) {\n}\n")
        self.assertEqual(g.made, 0)
        self.assertIn("no mutant can be made", g.refusal())

    def test_enough_rejected_mutants_let_behaves_stand(self):
        g = self.run_gate({n: "fail" for n in range(MADE)})
        self.assertIsNone(g.refusal())
        self.assertEqual((g.made, g.tried, g.rejected, g.unjudged), (MADE, 8, 8, 0))

    def test_an_unjudged_mutant_is_not_rejected(self):
        g = self.run_gate({n: "inconclusive" for n in range(MADE)})
        self.assertEqual((g.rejected, g.unjudged), (0, MADE))
        self.assertIn("only 0 mutants rejected", g.refusal())

    def test_the_reasons_a_mutant_was_not_judged_are_kept(self):
        g = self.run_gate({n: "inconclusive" for n in range(MADE)})
        self.assertEqual(g.why_unjudged, ["covered N of N branches"])
        self.assertIn("(unjudged: covered N of N branches)", g.summary())

    def test_a_mutant_a_bound_only_input_left_unjudged_stays_unjudged(self):
        """#1170: the function's own judgment compares the inputs after a bound-only one, and a later `fail` is its
        verdict; a mutant's does not (equiv_test.gate_judging), so the gate is as strict as before. Mutant 3 meets a
        bound-only input and then a failing one, mutant 8 passes: counted unjudged, mutant 3 leaves the gate at 7
        rejected, so it goes on to mutant 8, the survivor, and refuses; counted rejected, the gate would have stopped
        at 8 rejected after mutant 7 and let `behaves` stand."""
        oracle = type("Oracle", (), {"bound_stops": False})()
        outcomes = {n: "fail" for n in range(8)}
        outcomes[3], outcomes[8] = "bound-then-fail", "pass"
        g = self.run_gate(outcomes, oracle=oracle)
        self.assertEqual((g.tried, g.rejected, g.unjudged), (9, 7, 1))
        self.assertIn("mutant 8 passes too", g.survivor)
        self.assertIsNotNone(g.refusal())
        self.assertEqual(g.why_unjudged, ["a register only the bound holds: call N"])
        self.assertFalse(oracle.bound_stops)   # (set only while the gate judges)

    def test_too_few_rejected_is_inconclusive(self):
        few = equiv_test.MIN_REJECTED - 1
        g = self.run_gate({n: "fail" if n < few else "inconclusive" for n in range(8)})
        self.assertEqual(g.rejected, few)
        self.assertIn(f"only {few} mutants rejected", g.refusal())

    def test_a_mutant_with_the_function_s_own_code_is_not_counted(self):
        g = self.run_gate({n: "same" for n in range(MADE)})
        self.assertEqual((g.same_code, g.tried, g.rejected), (MADE, 0, 0))
        self.assertIsNotNone(g.refusal())

    def test_same_bytes_other_relocations_is_another_mutant(self):
        # (a constant index into a global moves a relocation's addend and leaves the bytes alone: the digest
        # tells the mutant apart from the function, its bytes alone would not)
        g = self.run_gate({n: "reloc" for n in range(8)})
        self.assertEqual((g.same_code, g.tried, g.rejected), (0, 8, 8))

    def test_a_mutant_that_does_not_build_is_not_counted(self):
        g = self.run_gate({n: "nobuild" for n in range(MADE)})
        self.assertEqual((g.no_build, g.tried, g.rejected), (MADE, 0, 0))
        self.assertIsNotNone(g.refusal())

    def test_an_equivalent_mutant_is_not_counted(self):
        g = self.run_gate({n: "equivalent" for n in range(8)})
        self.assertEqual((g.equivalent, g.rejected), (8, 0))
        self.assertIsNone(g.survivor)
        self.assertIn("only 0 mutants rejected", g.refusal())

    # --- the helper phase (2026-12-14, #1171, R2-17 steps 1-2) ---
    TEXT_H = ("static int Helper(int a) {\n"
              "    return a + 1;\n"
              "}\n"
              "static int Unrelated(int a) {\n"
              "    return a * 7;\n"
              "}\n"
              "int fn_7100000100(int a) {\n"
              "    if (a < 3) return Helper(a) - 1;\n"
              "    return 2;\n"
              "}\n")

    def made_h(self) -> tuple[int, int]:
        """(body mutants, helper mutants) TEXT_H makes."""
        span = equiv_test.body_span(self.TEXT_H, A)
        spans = equiv_test.helper_spans(self.TEXT_H, span)
        return len(equiv_test.mutants(self.TEXT_H, span)), \
            len(equiv_test.helper_mutants(self.TEXT_H, spans, equiv_test.HELPER_MUTANTS))

    def test_helper_spans_take_what_the_body_names(self):
        span = equiv_test.body_span(self.TEXT_H, A)
        self.assertEqual([n for n, _ in equiv_test.helper_spans(self.TEXT_H, span)], ["Helper"])
        # transitively, and a function the object runs in place though the body does not spell it
        text = self.TEXT_H.replace("return a + 1;", "return Unrelated(a) + 1;")
        self.assertEqual([n for n, _ in equiv_test.helper_spans(text, equiv_test.body_span(text, A))],
                         ["Helper", "Unrelated"])
        self.assertEqual([n for n, _ in equiv_test.helper_spans(self.TEXT_H, span, {"ns::Unrelated"})],
                         ["Helper", "Unrelated"])

    def test_file_bodies_finds_members_and_skips_nested_blocks(self):
        text = ("struct S {\n  int Get() const { return a; }\n  int a;\n};\n"
                "S::S() : a(1) {\n  if (a) { a = 2; }\n}\n"
                "S::~S() {}\n"
                "int g = f(1);\n")
        self.assertEqual([n for n, _ in equiv_test.file_bodies(text)], ["Get", "S", "S"])

    def test_a_surviving_helper_mutant_refuses(self):
        made, helpers = self.made_h()
        self.assertGreater(helpers, 0)
        outcomes = {n: "fail" for n in range(made)}
        outcomes.update({made + n: "fail" for n in range(helpers)})
        outcomes[made + 1] = "pass"
        g = self.run_gate(outcomes, text=self.TEXT_H)
        self.assertEqual((g.rejected, g.helper_rejected), (8, 1))
        self.assertIn("helper mutant 1 passes too", g.refusal())
        self.assertIn("helper mutants of Helper", g.summary())

    def test_rejected_helper_mutants_leave_the_verdict_and_its_summary_as_before(self):
        made, helpers = self.made_h()
        outcomes = {n: "fail" for n in range(made + helpers)}
        g = self.run_gate(outcomes, text=self.TEXT_H)
        self.assertIsNone(g.refusal())
        self.assertEqual((g.rejected, g.tried), (8, 8))            # (the body's counts, as before)
        self.assertEqual(g.helper_rejected, min(helpers, equiv_test.HELPER_TRIES))
        self.assertEqual(g.helpers, ["Helper"])
        self.assertNotIn("helper", g.summary())

    def test_helper_mutants_never_count_toward_the_minimum(self):
        made, helpers = self.made_h()
        outcomes = {n: "fail" if n < 2 else "inconclusive" for n in range(made)}
        outcomes.update({made + n: "fail" for n in range(helpers)})
        g = self.run_gate(outcomes, text=self.TEXT_H)
        self.assertIn("only 2 mutants rejected", g.refusal())
        self.assertEqual(g.helper_made, 0)   # (the body's refusal stands: the phase does not run)

    def test_a_helper_mutant_of_the_same_code_is_no_evidence(self):
        made, helpers = self.made_h()
        outcomes = {n: "fail" for n in range(made)}
        outcomes.update({made + n: "same" for n in range(helpers)})
        g = self.run_gate(outcomes, text=self.TEXT_H)
        self.assertIsNone(g.refusal())
        self.assertEqual((g.helper_same_code, g.helper_tried), (helpers, 0))

    def test_a_helper_mutant_a_limit_stopped_refuses(self):
        made, helpers = self.made_h()
        outcomes = {n: "fail" for n in range(made)}
        outcomes[made] = "stopped"
        g = self.run_gate(outcomes, text=self.TEXT_H)
        self.assertIn("helper mutant 0", g.refusal())

    def test_a_helper_input_is_not_counted_among_the_body_s(self):
        made, helpers = self.made_h()
        outcomes = {n: "fail" for n in range(made)}
        outcomes.update({made + n: "killed" for n in range(helpers)})
        g = self.run_gate(outcomes, text=self.TEXT_H)
        self.assertIsNone(g.refusal())
        self.assertEqual(g.told_apart, 0)
        self.assertEqual(len(equiv_test.EXTRA[A]) - equiv_test.HELPER_FOUND[A], 0)
        equiv_test.HELPER_FOUND.pop(A, None)

    def test_header_helpers(self):
        tmp = Path(self.enterContext(tempfile.TemporaryDirectory()))
        (tmp / "include" / "g").mkdir(parents=True)
        (tmp / "src").mkdir()
        (tmp / "include" / "g" / "plain.h").write_text(
            "#pragma once\n#ifndef PLAIN_H\n#define PLAIN_H\nstruct P { int a; int Get(); };\n#endif\n", encoding="utf-8")
        (tmp / "include" / "g" / "code.h").write_text(
            "#pragma once\n#include \"g/plain.h\"\ninline int Twice(int x) { return x * 2; }\n", encoding="utf-8")
        (tmp / "include" / "g" / "macro.h").write_text("#define SCALE(x) ((x) * 3)\n", encoding="utf-8")
        with mock.patch.object(equiv_test, "ROOT", tmp):
            at = tmp / "src" / "a.cpp"
            self.assertEqual(equiv_test.header_helpers('#include "g/plain.h"\n#include <cstdint>\n', at), [])
            got = equiv_test.header_helpers('#include "g/plain.h"\n#include "g/code.h"\n', at)
            self.assertEqual(len(got), 1)
            self.assertIn("Twice, defined in include/g/code.h (line 3)", got[0])
            self.assertIn("the macro SCALE", equiv_test.header_helpers('#include "g/macro.h"\n', at)[0])
            self.assertIn("was not found", equiv_test.header_helpers('#include "g/none.h"\n', at)[0])
        g = equiv_test.Gate(where="a", made=2, tried=2, rejected=2, exhausted=True, header_helpers=["Twice"])
        self.assertFalse(g.small_body())
        self.assertIn("as it includes Twice", g.refusal())
        self.assertTrue(equiv_test.Gate(where="a", made=2, tried=2, rejected=2, exhausted=True).small_body())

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
                mock.patch.object(equiv_test, "compile_run", lambda cmd, **kw: (seen.append(cmd) or ok, None)):
            msrc, extra = equiv_test.compile_mutant(src, header, "mutated", tmp / "work" / "m.o", 3, A)
        inc = tmp / "work" / "mutants" / f"{A:x}_3_inc"
        self.assertEqual(msrc, src)
        self.assertEqual(extra[:2], ["-iquote", str(inc)])
        self.assertEqual((inc / "game" / "Box.h").read_text(encoding="utf-8"), "mutated")

    def test_a_small_body_with_every_mutant_rejected_may_stand(self):
        small = dict(where="src/x.cpp", made=4, no_build=1, exhausted=True)
        self.assertIsNone(equiv_test.Gate(**small, tried=3, rejected=3).refusal())
        self.assertIsNone(equiv_test.Gate(**small, tried=2, rejected=2).refusal())
        # (one only, one not rejected, or a body the gate did not finish: refused)
        self.assertIn("only 1", equiv_test.Gate(**small, tried=1, rejected=1).refusal())
        self.assertIn("only 2", equiv_test.Gate(**small, tried=3, rejected=2, unjudged=1).refusal())
        self.assertIn("only 3", equiv_test.Gate(**{**small, "exhausted": False}, tried=3, rejected=3).refusal())

    def test_a_mutant_a_limit_stopped_makes_the_verdict_inconclusive(self):
        # (#1251's review: were it counted as `no_build`, a small body could keep its exception, and a mutant that
        # might have survived would be skipped by how loaded the machine is. It closes the gate instead.)
        small = "int fn_7100000100(int a) {\n    return 2;\n}\n"   # 4 mutants
        g = self.run_gate({0: "nobuild", 1: "fail", 2: "fail", 3: "fail"}, text=small)
        self.assertIsNone(g.refusal())   # a real compile error: no evidence, and the small body stands
        g = self.run_gate({0: "stopped", 1: "fail", 2: "fail", 3: "fail"}, text=small)
        self.assertEqual((g.no_build, g.tried, g.stopped, g.exhausted),
                         (0, 0, "mutant 0: exceeded the memory limit (4096 MiB)", False))
        self.assertFalse(g.small_body())
        self.assertEqual(g.refusal(), "mutant 0: exceeded the memory limit (4096 MiB), so whether that mutant would "
                                      "survive is not known")
        self.assertIn("(stopped: mutant 0: exceeded the memory limit (4096 MiB))", g.summary())
        # later, after enough mutants were rejected to let a `behaves` stand: refused all the same
        g = self.run_gate({**{n: "fail" for n in range(7)}, 7: "stopped"})
        self.assertEqual((g.rejected, g.no_build), (0, 0))   # (the batch it was in is not judged either)
        self.assertIn("mutant 7: exceeded the memory limit", g.refusal())
        # (a mutant the gate never builds, past the MUTANTS it judges, is never compiled: nothing to stop)
        g = self.run_gate({**{n: "fail" for n in range(8)}, 9: "stopped"})
        self.assertEqual((g.rejected, g.stopped), (8, ""))
        self.assertIsNone(g.refusal())

    def test_the_gate_says_when_it_saw_every_mutant(self):
        g = self.run_gate({n: "fail" for n in range(MADE)}, text="int fn_7100000100(int a) {\n    return 2;\n}\n")
        self.assertTrue(g.exhausted)   # (constant 2 up and down, return 0 and !(2))
        self.assertEqual((g.made, g.tried, g.rejected), (4, 4, 4))
        g = self.run_gate({n: "fail" for n in range(MADE)})
        self.assertFalse(g.exhausted)

    def test_the_summary_counts_every_class(self):
        g = equiv_test.Gate(where="src/x.cpp", made=10, tried=6, no_build=1, same_code=2, rejected=4, told_apart=1,
                            unjudged=1, equivalent=1)
        self.assertEqual(g.summary(), "mutants 10 made, 6 tried, 4 rejected, 1 unjudged, 2 same code, 1 no build, "
                                      "1 equivalent (1 told apart by a targeted input)")

    def test_a_mutant_s_new_instruction_words_get_p_code(self):
        # (a mutant's constant makes a word the P-code made at the start lacks: without it every run of the
        # mutant stops at that word and the mutant is unjudged)
        import pcode_emu
        import port_lift
        oracle = type("O", (), {"db": {"ops": {1: "old"}}})()
        asked = []

        def pcode_db(words, cache):
            asked.append(set(words))
            return {"ops": {w: f"new {w}" for w in words}}
        with mock.patch.object(equiv_test, "words_of", lambda ctx, pairs: {1, 2, 3}), \
                mock.patch.object(pcode_emu, "native", lambda w: w == 3), \
                mock.patch.object(port_lift, "pcode_db", pcode_db):
            equiv_test.ensure_pcode(None, oracle, A, [Path("m.o")])
            equiv_test.ensure_pcode(None, oracle, A, [Path("m.o")])
        self.assertEqual(asked, [{2}])   # only the word it lacked, not a native one, and once
        self.assertEqual(oracle.db["ops"], {1: "old", 2: "new 2"})

    def test_a_template_instance_s_alias_reaches_its_libcxx_body(self):
        # (a source names libc++'s std::__sort3 instance fn_<addr> by an alias; its body is in <algorithm>)
        tmp = Path(self.enterContext(tempfile.TemporaryDirectory()))
        libcxx = tmp / "libcxx"
        libcxx.mkdir()
        (libcxx / "algorithm").write_text(
            "template <class C, class I>\nunsigned\n__sort3(I x, I y, I z, C c)\n{\n    unsigned r = 0;\n"
            "    if (c(*y, *x))\n        r = 1;\n    return r;\n}\n", encoding="utf-8")
        text = ('#include <algorithm>\ntemplate unsigned std::__sort3<C&, E*>(E*, E*, E*, C&);\nextern "C" {\n'
                'void fn_7100000100()\n    __attribute__((alias("_ZNSt3__17__sort3IR1CP1EEEjT0_S5_S5_T_")));\n}\n')
        with mock.patch.object(equiv_test, "libcxx_dir", lambda: libcxx):
            g = self.run_gate({n: "fail" for n in range(64)}, text=text)
        self.assertEqual(g.where, "<libc++>/algorithm")
        self.assertGreaterEqual(g.rejected, equiv_test.MIN_REJECTED)

    def test_a_libcxx_header_s_mutant_is_found_first_on_the_include_path(self):
        import buildcfg
        tmp = Path(self.enterContext(tempfile.TemporaryDirectory()))
        libcxx, src = tmp / "libcxx", tmp / "src" / "user.cpp"
        libcxx.mkdir()
        src.parent.mkdir(parents=True)
        ok = type("Done", (), {"returncode": 0})()
        with mock.patch.object(equiv_test, "WORK", tmp / "work"), mock.patch.object(equiv_test, "ROOT", tmp), \
                mock.patch.object(equiv_test, "libcxx_dir", lambda: libcxx), \
                mock.patch.object(buildcfg, "cxx_command", lambda s, o, extra: [str(s), *extra]), \
                mock.patch.object(equiv_test, "compile_run", lambda cmd, **kw: (ok, None)):
            msrc, extra = equiv_test.compile_mutant(src, libcxx / "algorithm", "mutated", tmp / "m.o", 2, A)
        inc = tmp / "work" / "mutants" / f"{A:x}_2_inc"
        self.assertEqual((msrc, extra[:2]), (src, ["-I", str(inc)]))
        self.assertEqual((inc / "algorithm").read_text(encoding="utf-8"), "mutated")


class Mutator(unittest.TestCase):
    """mutant_edits(): each kind of change, on bodies written for the test (2026-12-03, V6 round 2)."""

    def changes(self, body: str, kind: str) -> list[str]:
        return [body[:a] + new + body[b:] for k, a, b, new in equiv_test.mutant_edits(body) if k == kind]

    def test_a_subtraction_swaps_whole_operands(self):
        self.assertEqual(self.changes("    f32 ox = from->x - to->x;\n", "operands"),
                         ["    f32 ox = to->x - from->x;\n"])
        self.assertEqual(self.changes("    f32 dx = seg->end.x - seg->start.x;\n", "operands"),
                         ["    f32 dx = seg->start.x - seg->end.x;\n"])

    def test_a_case_label_keeps_its_value(self):
        self.assertEqual(self.changes("    switch (a) {\n    case 1:\n        return 2;\n    }\n", "constant"),
                         ["    switch (a) {\n    case 1:\n        return 3;\n    }\n",
                          "    switch (a) {\n    case 1:\n        return 1;\n    }\n"])

    def test_binary_operators_are_swapped(self):
        got = self.changes("    r = a && b || c + d - e & f | g << h >> i;\n    r += 1;\n", "operator")
        self.assertEqual(len(got), 9)
        self.assertIn("    r = a || b || c + d - e & f | g << h >> i;\n    r += 1;\n", got)
        self.assertIn("    r = a && b || c + d - e & f | g << h >> i;\n    r -= 1;\n", got)
        self.assertEqual(self.changes("    const E& x = *p;\n    T* q = &y;\n", "operator"), [])

    def test_a_store_or_a_call_statement_is_dropped(self):
        body = ("    self->count = 0;\n    *out = x;\n    ++n;\n    Push(mesh, v);\n    obj->Draw(1);\n"
                "    f32 t = x;\n    E box(a, b);\n    return x;\n    if (x) y();\n")
        got = self.changes(body, "statement")
        self.assertEqual(len(got), 5)
        for gone in ("self->count = 0;", "*out = x;", "++n;", "Push(mesh, v);", "obj->Draw(1);"):
            self.assertIn(body.replace(gone, ";"), got)

    def test_a_returned_value_becomes_zero_or_its_negation(self):
        self.assertEqual(self.changes("    return a < b;\n", "return"), ["    return 0;\n", "    return !(a < b);\n"])
        self.assertEqual(self.changes("    return !ok;\n", "return"), ["    return 0;\n", "    return ok;\n"])

    def test_a_condition_is_negated_as_a_whole(self):
        body = "    if (a < b) x();\n    while (p) p = p->next;\n    for (i = 0; i < n; ++i) y();\n"
        got = self.changes(body, "condition")
        self.assertEqual(got, [body.replace("(a < b)", "(!(a < b))"), body.replace("(p)", "(!(p))"),
                               body.replace("; i < n;", "; !(i < n);")])

    def test_an_else_arm_is_dropped(self):
        body = "    if (a) {\n        x();\n    } else if (b) {\n        y();\n    } else {\n        z();\n    }\n"
        got = self.changes(body, "else")
        # (an `else if` arm goes with its block: the last else then belongs to the first if)
        self.assertEqual(got, ["    if (a) {\n        x();\n    }  else {\n        z();\n    }\n",
                               "    if (a) {\n        x();\n    } else if (b) {\n        y();\n    } \n"])

    def test_a_call_argument_becomes_zero_or_trades_places(self):
        got = self.changes("    Push(mesh, v);\n", "argument")
        self.assertEqual(got, ["    Push(0, v);\n", "    Push(v, mesh);\n", "    Push(mesh, 0);\n"])
        self.assertEqual(self.changes("    E box(a, b);\n", "argument"), [])

    def test_mutants_take_turns_by_kind(self):
        body = "int fn_7100000100(int a) {\n    if (a < 3)\n        Push(a, 2);\n    return a - 1;\n}\n"
        lo, hi = equiv_test.body_span(body, A)
        inner = body[lo:hi]
        kind = {body[:lo] + inner[:a] + new + inner[b:] + body[hi:]: k
                for k, a, b, new in equiv_test.mutant_edits(inner)}
        made = equiv_test.mutants(body, (lo, hi))
        firsts = [kind[t] for t in made[:len(set(kind.values()))]]
        self.assertEqual(sorted(firsts), sorted(set(kind.values())))   # one of each kind first
        self.assertEqual(len(made), len(set(made)))

    def test_an_alias_names_its_template(self):
        self.assertEqual(equiv_test.alias_target(
            'void fn_7100000100()\n    __attribute__((alias("_ZNSt3__17__sort3IR1CP1EEEjT0_S5_S5_T_")));', A),
            "__sort3")
        self.assertEqual(equiv_test.alias_target('void fn_7100000100() __attribute__((alias("_Z3fooi")));', A),
                         "foo")
        self.assertIsNone(equiv_test.alias_target("void fn_7100000100() {}", A))


class CrossCheck(unittest.TestCase):
    """The emulator cross-check of a proved function, bounded (equiv_test.cross_check; round 3 of V6): stopped, the
    proof's verdict stands and says so; finished, it is settled exactly as settle() always did."""

    KIND = "registers"

    def run_check(self, call, measure=lambda: 0, seconds=30.0):
        return equiv_test.cross_check(self.KIND, "symbolic", call, 1.0, seconds, measure=measure, poll=0.01)

    @staticmethod
    def forever():
        while True:
            time.sleep(0.001)

    def test_the_memory_limit_keeps_proved_and_says_so(self):
        v, d = self.run_check(self.forever, measure=lambda: 2 ** 31)
        self.assertEqual(v, equiv_test.PROVED)
        self.assertTrue(d.startswith("symbolic: cross-check not completed (memory limit, 1 GB)"), d)
        self.assertIn("cross-check not completed", equiv_test.short(d))   # (kept in data/equivalence.csv)

    def test_the_time_limit_keeps_proved_and_says_so(self):
        v, d = self.run_check(self.forever, seconds=0.05)
        self.assertEqual(v, equiv_test.PROVED)
        self.assertTrue(d.startswith("symbolic: cross-check not completed (time limit, 0.05 s)"), d)

    def test_a_stop_reaches_past_a_broad_except(self):
        def swallowing():
            while True:
                try:
                    time.sleep(0.001)
                except Exception:   # noqa: BLE001 (the emulator's kind)
                    continue
        self.assertEqual(self.run_check(swallowing, measure=lambda: 2 ** 31)[0], equiv_test.PROVED)

    def test_a_difference_is_still_a_contradiction(self):
        for measure in (lambda: 0, lambda: 2 ** 31):   # (a check that finishes is settled, over the bound or not)
            got = self.run_check(lambda: ("fail", "x0 differs"), measure=measure)
            self.assertEqual(got, equiv_test.settle(self.KIND, "symbolic", "fail", "x0 differs"))
            self.assertEqual(got[0], "contradiction")

    def test_a_finished_check_is_settled_as_before(self):
        for result in (("pass", ""), ("inconclusive", "a run made too many accesses")):
            self.assertEqual(self.run_check(lambda: result),
                             equiv_test.settle(self.KIND, "symbolic", *result))

    def test_no_stop_arrives_after_the_check(self):
        equiv_test.bounded(lambda: time.sleep(0.05), 1.0, 0.02, measure=lambda: 0, poll=0.01)
        time.sleep(0.05)   # (a stop raised late would land here)

    def test_the_process_is_measured(self):
        self.assertGreater(equiv_test.process_memory(), 0)


if __name__ == "__main__":
    unittest.main()
