"""tools/batch/lean/coord.py and try.py: which job a function gets next, what its worker is told, and the
attempt cap (no agents, no game data)."""
import contextlib
import importlib.util
import io
import json
import re
import sys
import tempfile
import unittest
from pathlib import Path
from unittest import mock

from tools.tests import _path  # noqa: F401

KIT = Path(__file__).resolve().parents[1] / "batch" / "lean"


def load(name):
    spec = importlib.util.spec_from_file_location(f"lean_{name}", KIT / f"{name}.py")
    module = importlib.util.module_from_spec(spec)
    spec.loader.exec_module(module)
    return module


coord = load("coord")
grader = load("try")


def entry(tier="small", prior=None, attempts=()):
    return {"addr": "7100000100", "size": 200, "tier": tier, "prior": prior, "attempts": list(attempts),
            "file": "src/game/CFoo/CFoo_<What>_l000100.cpp", "status": "queued"}


def attempt(outcome, best=0, model="sonnet"):
    return {"outcome": outcome, "best": best, "model": model, "blocker": "x9 and x10 swapped"}


def counted(outcome, best=0, model="sonnet"):
    """A closed job as fold() leaves it: the worker's report and try.py's graded scores, whose best is `best`."""
    return dict(attempt(outcome, best, model), graded=[best / 2, best])


class Listing(unittest.TestCase):
    """context.py's annotated listing, on three made-up instructions (no game bytes)."""

    def test_written_registers(self):
        context = load("context")
        self.assertEqual(context.written("ldr", "x8, [x8, #0x488]"), ["x8"])
        self.assertEqual(context.written("ldr", "w9, [x8, #0x10]"), ["x9"])
        self.assertEqual(context.written("ldp", "x9, x10, [x8]"), ["x9", "x10"])
        self.assertEqual(context.written("str", "x8, [x9, #0x10]"), [])
        self.assertEqual(context.written("cmp", "x8, x9"), [])
        self.assertIn("x8", context.written("bl", "#0x7100000000"))
        self.assertNotIn("x19", context.written("bl", "#0x7100000000"))

    def test_a_register_loaded_from_its_page_is_no_longer_the_page(self):
        try:
            import capstone  # noqa: F401
        except ImportError:
            self.skipTest("capstone is not installed")
        context = load("context")
        # adrp x8, <page>; ldr x8, [x8, #0x488]; add x8, x8, #0x10
        code = b"".join(w.to_bytes(4, "little") for w in (0xB0000008, 0xF9424508, 0x91004108))
        binary = object.__new__(context.Binary)
        binary.read = lambda a, n: code[:n] if a == 0x7100000000 else b""
        binary.slots = {0x7100001488: 0x7100300000}
        text, _ = binary.disasm(0x7100000000, 12, {})
        lines = text.split("\n")
        self.assertIn("GOT slot -> g_unk_7100300000", lines[1])
        self.assertNotIn(";", lines[2])      # the add offsets the loaded pointer, not the page


class Plan(unittest.TestCase):
    def test_the_first_pass_is_the_cheaper_model_whatever_the_size(self):
        # #1184: Opus only on an answer that came close
        self.assertEqual(coord.plan(entry(), {}), ("sonnet", 2))
        self.assertEqual(coord.plan(entry("large"), {}), ("sonnet", 3))
        self.assertEqual(coord.plan(entry("large", prior={"best": 40, "blocker": ""}), {}), ("sonnet", 2))

    def test_a_prior_function_that_came_close_gets_the_retry_too(self):
        e = entry(prior={"best": 40, "blocker": ""}, attempts=[counted("differs", 80)])
        self.assertEqual(coord.plan(e, {}), ("opus", 2))

    def test_the_run_sets_how_close_is_close(self):
        self.assertIsNone(coord.plan(entry(attempts=[counted("differs", 80)]), {"retry_at": 85}))
        self.assertEqual(coord.plan(entry(attempts=[counted("differs", 60)]), {"retry_at": 50}), ("opus", 2))

    def test_the_retry_is_bought_on_the_kit_s_count_not_the_worker_s_word(self):
        # the worker reports 90, try.py graded 40 and 50: no retry
        said_more = dict(attempt("differs", 90), graded=[40.0, 50.0])
        self.assertIsNone(coord.plan(entry(attempts=[said_more]), {}))
        # the worker reports 10, try.py graded 80: the retry
        said_less = dict(attempt("differs", 10), graded=[30.0, 80.0])
        self.assertEqual(coord.plan(entry(attempts=[said_less]), {}), ("opus", 2))
        self.assertEqual(coord.counted_best(said_less), 80.0)

    def test_no_count_means_no_retry(self):
        self.assertIsNone(coord.plan(entry(attempts=[attempt("differs", 95)]), {}))
        self.assertIsNone(coord.plan(entry(attempts=[dict(attempt("differs", 95), graded=[])]), {}))
        self.assertIsNone(coord.counted_best(attempt("differs", 95)))

    def test_fold_takes_the_count_the_retry_reads(self):
        e = dict(entry(), status="running", running_model="sonnet")
        state = {"graded": [{"score": 70.0, "match": False}, {"score": 82.0, "match": False}], "budget": 2}
        with mock.patch.object(coord, "CFG", {}):   # the tiered recipe, not a checkout's own run
            coord.fold(e, {"addr": e["addr"], "outcome": "differs", "best": 10}, state)
        self.assertEqual(e["attempts"][0]["graded"], [70.0, 82.0])
        self.assertEqual(e["status"], "queued")   # 82 counted, whatever the worker said


class Queue(unittest.TestCase):
    """prepare.py: the addresses a run takes and the order it takes them in."""

    @classmethod
    def setUpClass(cls):
        cls.prepare = load("prepare")

    def test_an_address_list_is_one_per_line_or_a_csv_with_an_address_column(self):
        self.assertEqual(self.prepare.read_addresses("7100000100\n0x7100000200\n\nfn_7100000300\n"),
                         [0x7100000100, 0x7100000200, 0x7100000300])
        ranked = "address,size,subsystem,p_match\n0x7100000400,1416,unknown,0.739\n0x7100000500,96,game,0.5\n"
        self.assertEqual(self.prepare.read_addresses(ranked), [0x7100000400, 0x7100000500])

    def queue(self):
        def e(addr, size, lined=None, prior=None):
            x = dict(entry("small" if size <= 600 else "large", prior), addr=addr, size=size)
            if lined is not None:
                x["nearest"] = {"lined": lined, "ref": "7100009000"}
            return x
        return [e("a", 900, 0.9), e("b", 100, 0.2), e("c", 300, 0.9), e("d", 50, None),
                e("e", 200, 0.95, prior={"best": 70, "blocker": ""}), e("f", 120, 0.9)]

    def test_the_default_order_is_unchanged(self):
        self.assertEqual([x["addr"] for x in self.prepare.sort_entries(self.queue())], ["d", "b", "f", "c", "e", "a"])

    def test_nearest_puts_the_best_score_first_and_size_breaks_ties(self):
        # prior failures still last; no score counts as 0
        self.assertEqual([x["addr"] for x in self.prepare.sort_entries(self.queue(), "nearest")],
                         ["f", "c", "a", "b", "d", "e"])

    def test_admission_keeps_out_what_has_no_reference_and_a_low_score(self):
        q = self.queue()   # lined: a .9, b .2, c .9, d none, e .95, f .9
        found = {"b": [{"addr": 0x7100009000, "kind": "names"}], "d": []}
        kept, out = self.prepare.admit(q, found, 0.5)
        self.assertEqual([e["addr"] for e in kept], ["a", "b", "c", "e", "f"])   # b has a reference
        self.assertEqual([e["addr"] for e in out], ["d"])                        # no score counts as 0
        kept, out = self.prepare.admit(q, {}, 0.95)
        self.assertEqual([e["addr"] for e in kept], ["e"])

    def test_the_refused_list_says_what_decided_it(self):
        q = [dict(entry(), addr="7100000100", unit=7, nearest={"lined": 0.31, "ref": "7100009000"}),
             dict(entry(), addr="7100000200", unit=8)]
        with tempfile.TemporaryDirectory() as d:
            path = Path(d) / "refused.csv"
            self.prepare.write_refused(q, path)
            self.assertEqual(path.read_text(encoding="utf-8").splitlines(),
                             ["address,size,unit,lined,nearest_ref", "0x7100000100,200,7,0.31,0x7100009000",
                              "0x7100000200,200,8,0.0,"])

    def test_from_src_finds_each_function_s_defining_files(self):
        grep = ("src/game/A/fn_7100000100.cpp:12:void fn_7100000100(UnkFoo* self) {\n"
                "src/game/B/fn_7100000200.cpp:3:u32 fn_7100000200(void) {\n"
                "src/game/C/fn_7100000200_dup.cpp:9:u32 fn_7100000200(void) {\n"
                "not a grep line\n")
        self.assertEqual(self.prepare.defining_files(grep),
                         {0x7100000100: {"src/game/A/fn_7100000100.cpp"},
                          0x7100000200: {"src/game/B/fn_7100000200.cpp", "src/game/C/fn_7100000200_dup.cpp"}})

    def test_a_from_src_context_opens_with_the_file_and_its_difference(self):
        text = "// one\n// NON_MATCHING(functional): x\nvoid fn_7100000100() {\n}\n"
        path = "src/game/A/fn_7100000100.cpp"
        lines = self.prepare.in_src_lines(path, text, "  87.5%  0x7100000100\n  KIND   operations\n")
        self.assertTrue(lines[0].startswith(f"ALREADY IN src/: this function is already in {path}"))
        self.assertIn('worker.md, "A target already in src/"', lines[0])
        self.assertEqual(lines[1:6], ["----- the current text -----", "// one", "// NON_MATCHING(functional): x",
                                      "void fn_7100000100() {", "}"])
        self.assertIn("  KIND   operations", lines)
        cut = self.prepare.in_src_lines("src/x.cpp", "a\n" * 50, "", limit=10)
        self.assertIn("[... 91 more characters not shown; read src/x.cpp for the rest]", cut)
        self.assertIn("(no grade)", cut)

    def test_the_brief_has_the_in_place_rules_its_context_names(self):
        brief = (KIT / "worker.md").read_text(encoding="utf-8")
        self.assertIn("## A target already in src/", brief)
        self.assertIn(f"`{self.prepare.IN_SRC}`", brief)
        self.assertIn("never delete it", brief)

    def test_a_from_src_function_is_never_filed_as_a_draft(self):
        e = dict(entry(attempts=[attempt("differs", 60)]), status="failed", in_src={"status": "M"},
                 file="src/game/A/fn_7100000100.cpp")
        fake = type(sys)("drafts")
        fake.init = lambda version: None
        fake.read_index = lambda: []
        fake.write_index = lambda rows: None
        fake.add = lambda *a, **k: self.fail("a from-src function was filed")
        with tempfile.TemporaryDirectory() as d, contextlib.redirect_stdout(io.StringIO()) as out:
            old_out, old_mod = coord.OUT, sys.modules.get("drafts")
            coord.OUT, sys.modules["drafts"] = Path(d), fake
            try:
                coord.file_drafts([e], "t")
            finally:
                coord.OUT = old_out
                if old_mod is None:
                    sys.modules.pop("drafts", None)
                else:
                    sys.modules["drafts"] = old_mod
        self.assertIn("IN SRC 0x7100000100: left in src/, not filed", out.getvalue())

    def test_a_match_is_finished(self):
        self.assertIsNone(coord.plan(entry(attempts=[attempt("match", 100)]), {}))

    def test_a_close_non_match_gets_one_retry(self):
        self.assertEqual(coord.plan(entry(attempts=[counted("differs", 80)]), {}), ("opus", 2))
        self.assertIsNone(coord.plan(entry(attempts=[counted("differs", 60)]), {}))
        self.assertIsNone(coord.plan(entry(attempts=[counted("differs", 80), counted("differs", 90, "opus")]), {}))

    def test_a_registers_only_result_gets_no_model_retry(self):
        # CLAUDE.md, tier 2: a permuter and the machine test take it from there, however close it is
        self.assertIsNone(coord.plan(entry(attempts=[attempt("registers", 98)]), {}))
        self.assertIsNone(coord.plan(entry(attempts=[attempt("minor", 98)]), {}))

    def test_one_model_means_one_job(self):
        cfg = {"model": "sonnet", "budget": 6}
        self.assertEqual(coord.plan(entry("large"), cfg), ("sonnet", 6))
        self.assertIsNone(coord.plan(entry(attempts=[attempt("differs", 90)]), cfg))


class Brief(unittest.TestCase):
    def test_the_worker_is_sent_to_the_tracked_brief(self):
        text = coord.prompt(entry(), "sonnet", 6, {})
        self.assertIn("Follow tools/batch/lean/worker.md exactly", text)
        self.assertIn("Address: 7100000100 (200 bytes); context build/lean/ctx/7100000100.txt", text)
        self.assertIn("Attempt budget: 6. It is a cap", text)
        self.assertIn("after the 6th", text)
        self.assertNotIn("reference matches", text)  # prepare.py --refs 0 wrote none
        self.assertNotIn("NON_MATCHING", text)       # a worker never leaves a non-match in src/
        self.assertNotIn("Ghidra", text)

    def test_ghidra_s_view_is_for_reading(self):
        with tempfile.TemporaryDirectory() as tmp, mock.patch.object(coord, "OUT", Path(tmp)):
            self.assertNotIn("Ghidra", coord.prompt(entry(), "sonnet", 6, {"ghidra": True}))   # prepare got none
            (Path(tmp) / "ghidra").mkdir()
            (Path(tmp) / "ghidra" / "7100000100.txt").write_text("view", encoding="utf-8")
            text = coord.prompt(entry(), "sonnet", 6, {"ghidra": True})
        self.assertIn("build/lean/ghidra/7100000100.txt", text)
        self.assertIn("Never copy its text", text)

    def test_the_reference_matches_are_announced(self):
        text = coord.prompt(entry(), "sonnet", 3, {"refs": 3})
        self.assertIn("The context ends with the reference matches", text)
        self.assertIn("after the 3rd", text)

    def test_an_earlier_run_s_result_is_passed_on(self):
        text = coord.prompt(entry(prior={"best": 71, "blocker": "loop form"}), "sonnet", 2, {})
        self.assertIn("An earlier run reached 71% (blocker: loop form).", text)

    def test_the_brief_keeps_non_matches_out_of_src_and_names_the_forms(self):
        brief = (KIT / "worker.md").read_text(encoding="utf-8")
        for needle in ('"match"|"order"|"registers"|"differs"|"skipped"', "build/lean/drafts/<addr>.cpp", "flatten",
                       "Readable first", "tools/batch/lean/try.py", "## Reference matches", "BUDGET SPENT",
                       "`ATTEMPT n of N`"):
            self.assertIn(needle, brief)


def running(budget=3, addr="7100000100", attempts=()):
    return dict(entry(attempts=attempts), addr=addr, status="running", budget=budget)


DIFFERS = ["  87.5%  0x7100000100  fn_7100000100  orig 200 B, ours 204 B, 6 differing insns",
           "  KIND   registers", "0/1 functions match"]
MATCH = [" MATCH  0x7100000100  fn_7100000100  orig 200 B, ours 200 B, 0 differing insns", "1/1 functions match"]


class Cap(unittest.TestCase):
    def state(self, budget=3):
        return {"addr": "7100000100", "job": 0, "budget": budget, "graded": [], "build_failures": 0, "confirm": 0}

    def test_each_graded_run_is_counted_and_the_worker_sees_what_is_left(self):
        s = self.state()
        self.assertEqual(grader.count(s, DIFFERS, 1), "ATTEMPT 1 of 3 graded (best 87.5%). 2 left.")
        self.assertIsNone(grader.spent(s))
        grader.count(s, DIFFERS, 1)
        last = grader.count(s, DIFFERS, 1)
        self.assertIn("ATTEMPT 3 of 3 graded (best 87.5%): the budget is spent.", last)
        self.assertEqual(grader.spent(s), "3 of 3 attempts are graded")
        self.assertIn("BUDGET SPENT: 3 of 3 attempts are graded (best 87.5%, last KIND registers)",
                      grader.spent_line(s, grader.spent(s)))

    def test_a_crashed_run_is_not_an_attempt_and_is_not_cached(self):
        from unittest import mock
        import contextlib
        import io
        crash = ["Traceback (most recent call last):", "KeyError: 'gone'"]   # (a missing file is run again: below)
        self.assertTrue(grader.crashed(crash, "7100000100", 1))
        self.assertTrue(grader.crashed([], "7100000100", 139))
        self.assertFalse(grader.crashed(DIFFERS, "7100000100", 1))
        self.assertFalse(grader.crashed([], "7100000100", 2))
        self.assertFalse(grader.crashed([], "7100000100", 1))   # no traceback: graded as before
        with tempfile.TemporaryDirectory() as tmp:
            out = Path(tmp)
            (out / "queue.json").write_text(json.dumps([running(budget=2)]), encoding="utf-8")
            replies = [crash, DIFFERS]

            def fake(cmd, **kw):
                lines = replies.pop(0)
                return mock.Mock(returncode=1, stdout="\n".join(lines) + "\n", stderr="")

            printed = []
            with mock.patch.object(grader, "OUT", out), mock.patch.object(grader.subprocess, "run", fake):
                for _ in range(2):
                    buf = io.StringIO()
                    with mock.patch.object(grader.sys, "argv", ["try.py", "src/game/CFoo/CFoo_Get_l000100.cpp"]), \
                            contextlib.redirect_stdout(buf):
                        grader.main()
                    printed.append(buf.getvalue().strip().splitlines()[-1])
            self.assertTrue(printed[0].startswith("RUN CRASHED"))
            # the same text, rerun, is graded for the first time, not replayed as ALREADY GRADED 0
            self.assertEqual(printed[1], "ATTEMPT 1 of 2 graded (best 87.5%). 1 left.")

    def run_try(self, replies, budget=2, runs=1):
        """main() `runs` times on one file against stand-in trymatch runs (`replies`: (returncode, lines) each);
        the last line printed by each, every line of the last, and the replies left over."""
        import contextlib
        import io
        with tempfile.TemporaryDirectory() as tmp:
            out = Path(tmp)
            (out / "queue.json").write_text(json.dumps([running(budget=budget)]), encoding="utf-8")

            def fake(cmd, **kw):
                code, lines = replies.pop(0)
                return mock.Mock(returncode=code, stdout="\n".join(lines) + "\n", stderr="")

            last, codes = [], []
            with mock.patch.object(grader, "OUT", out), mock.patch.object(grader.subprocess, "run", fake):
                for _ in range(runs):
                    buf = io.StringIO()
                    with mock.patch.object(grader.sys, "argv", ["try.py", "src/game/CFoo/CFoo_Get_l000100.cpp"]), \
                            contextlib.redirect_stdout(buf):
                        codes.append(grader.main())
                    last.append(buf.getvalue().strip().splitlines())
            state = json.loads((out / "attempts" / "7100000100.json").read_text(encoding="utf-8"))
        return last, codes, state

    def test_a_run_that_fails_on_a_file_deleted_under_it_is_run_again_and_not_charged(self):
        # (another worker's draft under src/ deleted while trymatch's tree-wide checks read the tree)
        gone = ["  87.5%  0x7100000100  fn_7100000100  orig 200 B, ours 204 B, 6 differing insns",
                "Traceback (most recent call last):",
                "FileNotFoundError: [Errno 2] No such file or directory: 'src/game/CFoo/CFoo_Set_l000200.cpp'"]
        replies = [(1, gone), (1, DIFFERS)]
        printed, codes, state = self.run_try(replies)
        self.assertEqual(replies, [])                     # run once more at once
        self.assertTrue(printed[0][0].startswith("RETRIED: the first run failed on a file that was missing"))
        self.assertEqual(printed[0][-1], "ATTEMPT 1 of 2 graded (best 87.5%). 1 left.")
        self.assertEqual(len(state["graded"]), 1)
        # a build failure that names a missing file: the retry builds, and the free build failures are untouched
        replies = [(2, ["fatal error: no such file or directory: 'src/game/CFoo/CFoo_Set_l000200.cpp'"]),
                   (1, DIFFERS)]
        printed, codes, state = self.run_try(replies)
        self.assertEqual((replies, codes, state["build_failures"]), ([], [1], 0))
        self.assertEqual(len(state["graded"]), 1)

    def test_a_text_s_own_missing_include_is_graded_as_before(self):
        own = (2, ["src/game/CFoo/CFoo_Get_l000100.cpp:1:10: fatal error: 'game/Nope.h' file not found"])
        replies = [own, own]
        printed, codes, state = self.run_try(replies)
        self.assertEqual(replies, [])                      # one retry only
        self.assertEqual((codes, state["build_failures"]), ([2], 1))
        self.assertTrue(printed[0][-1].startswith("BUILD FAILURE 1 (not an attempt"))
        # an ordinary differs or match run is never run twice
        replies = [(1, DIFFERS + ["  note: file not found in the cache"]), (0, MATCH)]
        self.run_try(replies)
        self.assertEqual(replies, [(0, MATCH)])

    def test_no_early_stop_line_changes_nothing(self):
        s = self.state()
        s["early_stop"] = grader.early_line({})
        grader.count(s, ["  10.0%  0x7100000100  fn_7100000100  orig 200 B, ours 260 B, 40 differing insns"], 1)
        self.assertIsNone(grader.spent(s))

    def test_a_job_under_the_early_stop_line_ends_after_n(self):
        low = ["  30.0%  0x7100000100  fn_7100000100  orig 200 B, ours 260 B, 40 differing insns",
               "  KIND   operations"]
        s = self.state(budget=4)
        s["early_stop"] = grader.early_line({"early_stop": {"after": 2, "under": 50}})
        self.assertEqual(grader.count(s, low, 1), "ATTEMPT 1 of 4 graded (best 30.0%). 3 left.")
        last = grader.count(s, low, 1)
        self.assertIn("ATTEMPT 2 of 4 graded. EARLY STOP: the best after 2 graded attempt(s) is 30.0%", last)
        self.assertIn("its other 2 attempt(s) are not spent", last)
        self.assertEqual(s["ended_early"], {"after": 2, "best": 30.0, "under": 50.0})
        self.assertIn("under the run's early-stop line", grader.spent(s))
        self.assertTrue(grader.spent_line(s, grader.spent(s)).startswith("EARLY STOP: "))

    def test_a_close_job_goes_on_past_the_early_stop_line(self):
        s = self.state(budget=4)
        s["early_stop"] = grader.early_line({"early_stop": {"after": 1, "under": 50}})
        self.assertEqual(grader.count(s, DIFFERS, 1), "ATTEMPT 1 of 4 graded (best 87.5%). 3 left.")
        self.assertIsNone(grader.spent(s))

    def test_the_budget_still_ends_a_job_the_line_would_not(self):
        low = ["  30.0%  0x7100000100  fn_7100000100  orig 200 B, ours 260 B, 40 differing insns"]
        s = self.state(budget=1)
        s["early_stop"] = grader.early_line({"early_stop": {"after": 1, "under": 50}})
        self.assertIn("the budget is spent", grader.count(s, low, 1))
        self.assertNotIn("ended_early", s)

    def test_a_malformed_line_is_no_line(self):
        for cfg in ({"early_stop": {"after": 2}}, {"early_stop": {"after": 0, "under": 50}},
                    {"early_stop": "x"}, {"early_stop": None}):
            self.assertIsNone(grader.early_line(cfg))

    def test_a_build_failure_is_free_until_as_many_as_the_budget(self):
        s = self.state(budget=2)
        self.assertIn("BUILD FAILURE 1 (not an attempt; 1 more are free", grader.count(s, ["x.cpp:3: error: no"], 2))
        grader.count(s, ["error"], 2)
        self.assertEqual(s["graded"], [])
        self.assertIn("ATTEMPT 1 of 2 graded (best 0.0%). 1 left.", grader.count(s, ["error"], 2))
        self.assertEqual(s["graded"][0]["kind"], "build failure")

    def test_a_match_is_graded_again_after_the_declaration_fix_and_then_no_more(self):
        s = self.state()
        self.assertIn("ATTEMPT 1 of 3: MATCH.", grader.count(s, MATCH, 0))
        self.assertIsNone(grader.spent(s))
        self.assertIn("CONFIRM run 1 of 2", grader.count(s, MATCH, 0))
        grader.count(s, MATCH, 0)
        self.assertEqual(len(s["graded"]), 1)
        self.assertEqual(grader.spent(s), "the function matched and the confirmation runs are used")

    def test_a_wrong_callee_is_not_a_match(self):
        reloc = [MATCH[0], "  RELOC  call26 at +0x10: fn_7100000200, the original calls fn_7100000300",
                 "0/1 functions match; 1 with a wrong relocation target"]
        self.assertEqual(grader.grade_of(reloc, "7100000100", 1), (100.0, "", False))
        self.assertEqual(grader.grade_of(MATCH, "7100000100", 0), (100.0, "", True))

    def test_another_function_of_the_file_is_not_the_grade(self):
        lines = [" MATCH  0x7100000200  fn_7100000200  orig 8 B, ours 8 B, 0 differing insns", *DIFFERS]
        self.assertEqual(grader.grade_of(lines, "7100000100", 1), (87.5, "registers", False))

    def test_the_job_is_found_by_the_file_name_and_only_while_it_runs(self):
        q = [running(), running(addr="7100000200"), dict(running(addr="7100000300"), status="matched")]
        self.assertEqual(grader.job_of("src/game/CFoo/CFoo_Reset_l000100.cpp", q)["addr"], "7100000100")
        self.assertEqual(grader.job_of("build/lean/drafts/7100000200.cpp", q)["addr"], "7100000200")
        self.assertIsNone(grader.job_of("src/game/CFoo/CFoo_Init_l000300.cpp", q))   # coord.py land grades freely
        self.assertIsNone(grader.job_of("src/game/CFoo/CFoo.cpp", q))

    def test_a_renamed_copy_is_still_the_job_s(self):
        with tempfile.TemporaryDirectory() as tmp:
            f = Path(tmp) / "again.cpp"
            f.write_text("#include \"types.h\"\nvoid fn_7100000300(int);\n\nvoid fn_7100000100(int a) {\n"
                         "    fn_7100000300(a);\n}\n", encoding="utf-8")
            q = [running(), running(addr="7100000300")]
            self.assertEqual(grader.job_of(f, q)["addr"], "7100000100")

    def test_the_count_belongs_to_one_job(self):
        with tempfile.TemporaryDirectory() as tmp:
            out = Path(tmp)
            state, path = grader.load_state(running(), out)
            grader.count(state, DIFFERS, 1)
            path.parent.mkdir(parents=True)
            path.write_text(json.dumps(state), encoding="utf-8")
            again, _ = grader.load_state(running(), out)
            self.assertEqual(len(again["graded"]), 1)
            # coord.record reads the same file for the job it closes ...
            e = running()
            self.assertEqual(coord.graded(e, out)["graded"][0]["score"], 87.5)
            # ... and the retry job of the same function starts at nothing
            retry = running(budget=2, attempts=[attempt("differs", 88)])
            fresh, _ = grader.load_state(retry, out)
            self.assertEqual((fresh["graded"], fresh["budget"], fresh["job"]), ([], 2, 1))
            self.assertIsNone(coord.graded(retry, out))

    def test_try_py_counts_and_then_refuses_to_build(self):
        from unittest import mock
        import contextlib
        import io
        with tempfile.TemporaryDirectory() as tmp:
            out = Path(tmp)
            (out / "queue.json").write_text(json.dumps([running(budget=2)]), encoding="utf-8")
            runs = []

            def fake(cmd, **kw):
                runs.append(cmd)
                return mock.Mock(returncode=1, stdout="\n".join(DIFFERS) + "\n", stderr="")

            printed = []
            with mock.patch.object(grader, "OUT", out), mock.patch.object(grader.subprocess, "run", fake):
                for _ in range(3):
                    buf = io.StringIO()
                    with mock.patch.object(grader.sys, "argv", ["try.py", "src/game/CFoo/CFoo_Get_l000100.cpp"]), \
                            contextlib.redirect_stdout(buf):
                        printed.append((grader.main(), buf.getvalue().strip().splitlines()[-1]))
            self.assertEqual(len(runs), 2)   # the third run did not build
            self.assertEqual(printed[0], (1, "ATTEMPT 1 of 2 graded (best 87.5%). 1 left."))
            self.assertTrue(printed[1][1].startswith("ATTEMPT 2 of 2 graded (best 87.5%): the budget is spent."))
            self.assertEqual(printed[2][0], 3)
            self.assertTrue(printed[2][1].startswith("BUDGET SPENT: 2 of 2 attempts are graded"))
            state = json.loads((out / "attempts" / "7100000100.json").read_text(encoding="utf-8"))
            self.assertEqual([g["score"] for g in state["graded"]], [87.5, 87.5])

    def test_wave_writes_the_budget_try_py_enforces(self):
        from unittest import mock
        q = [entry(), entry("large")]
        q[1]["addr"], q[1]["unit"] = "7100000200", 2
        # the run's config.json from a directory of its own, not the checkout's build/lean/
        with tempfile.TemporaryDirectory() as tmp:
            Path(tmp, "config.json").write_text(json.dumps({"per_worker": 1}), encoding="utf-8")
            with mock.patch.object(coord, "CFG", coord.load_config(Path(tmp))):
                jobs = coord.wave(q, 8)
        self.assertEqual([e["budget"] for e in q], [2, 3])
        self.assertIn("Attempt budget: 2. It is a cap", jobs[0]["prompt"])

    def test_a_worker_takes_several_functions_of_one_unit(self):
        q = []
        for i, unit in enumerate([7, 7, 9, 7, 7]):
            e = entry()
            e["addr"], e["unit"] = f"71000001{i}0", unit
            q.append(e)
        jobs = coord.wave(q, 8, per_worker=3, cfg={"model": "sonnet", "budget": 3})
        # one job a unit a wave: unit 7's fourth function waits for a later wave
        self.assertEqual([j["addrs"] for j in jobs], [["7100000100", "7100000110", "7100000130"], ["7100000120"]])
        self.assertTrue(all(e["status"] == "running" and e["budget"] == 3 for e in q[:4]))
        self.assertEqual(q[4]["status"], "queued")
        text = jobs[0]["prompt"]
        self.assertEqual(text.count("Follow tools/batch/lean/worker.md"), 1)
        self.assertIn("You have 3 functions", text)
        self.assertIn("Function 3 of 3:", text)
        self.assertIn("Address: 7100000130", text)
        self.assertEqual(text.count("Attempt budget: 3. It is a cap"), 3)
        self.assertIn("Follow tools/batch/lean/worker.md exactly", jobs[1]["prompt"])   # one function: as before
        self.assertNotIn("You have", jobs[1]["prompt"])

    def test_the_job_count_caps_the_workers_not_the_functions(self):
        q = []
        for i in range(4):
            e = entry()
            e["addr"], e["unit"] = f"71000002{i}0", i
            q.append(e)
        jobs = coord.wave(q, 2, per_worker=10, cfg={"model": "sonnet", "budget": 3})
        self.assertEqual(len(jobs), 2)
        self.assertEqual([e["status"] for e in q], ["running", "running", "queued", "queued"])

    def test_one_function_per_worker_is_still_the_default(self):
        q = [entry(), entry()]
        q[1]["addr"], q[1]["unit"] = "7100000200", 2
        self.assertEqual([j["addrs"] for j in coord.wave(q, 8, cfg={})], [["7100000100"], ["7100000200"]])

    def test_a_unit_gets_no_job_while_one_of_it_runs(self):
        q = [dict(entry(), unit=7, status="running"), dict(entry(), addr="7100000200", unit=7),
             dict(entry(), addr="7100000300", unit=8)]
        self.assertEqual([j["addrs"] for j in coord.wave(q, 8, cfg={})], [["7100000300"]])
        self.assertEqual(q[1]["status"], "queued")
        q[0]["status"] = "matched"
        self.assertEqual([j["addrs"] for j in coord.wave(q, 8, cfg={})], [["7100000200"]])

    def test_stats_say_which_attempt_matched(self):
        q = [dict(entry(attempts=[dict(attempt("match", 100), graded=[60.0, 100.0], matched_on=2)]), status="matched",
                  refs=[{"addr": "7100000900", "score": 0.6}]),
             dict(entry(attempts=[dict(attempt("match", 100), graded=[100.0], matched_on=1)]), status="matched", refs=[]),
             dict(entry(attempts=[dict(attempt("differs", 70), graded=[50.0, 70.0, 70.0], matched_on=None)]),
                  status="failed", refs=[]),
             dict(entry(attempts=[attempt("match", 100)]), status="matched")]   # an older run: not counted
        self.assertEqual(coord.attempt_stats(q), {
            "matched_on_attempt": {"1": 1, "2": 1}, "graded_attempts": 6,
            "references": {"with a reference/matched": 1, "without a reference/failed": 1,
                           "without a reference/matched": 1}})

    def test_an_early_stop_passes_through_fold_into_the_stats(self):
        stopped = {"after": 2, "best": 20.0, "under": 30.0}
        e = dict(entry("large"), status="running", running_model="sonnet", refs=[])
        state = {"graded": [{"score": 10.0, "match": False}, {"score": 20.0, "match": False}], "budget": 3,
                 "ended_early": stopped}
        other = dict(entry(), addr="7100000200", status="running", running_model="sonnet", refs=[])
        with mock.patch.object(coord, "CFG", {}):
            coord.fold(e, {"addr": e["addr"], "outcome": "differs", "best": 20}, state)
            coord.fold(other, {"addr": other["addr"], "outcome": "differs", "best": 50},
                       {"graded": [{"score": 50.0, "match": False}], "budget": 2})
        self.assertEqual(e["attempts"][0]["ended_early"], stopped)
        self.assertEqual(e["status"], "failed")
        self.assertNotIn("ended_early", other["attempts"][0])
        st = coord.attempt_stats([e, other])
        self.assertEqual(st["ended_early"], {"jobs": 1, "attempts_not_spent": 1})
        self.assertEqual(st["graded_attempts"], 3)
        self.assertNotIn("ended_early", coord.attempt_stats([other]))


meter = load("usage")
START = {"input_tokens": 2, "cache_creation_input_tokens": 80_000, "cache_read_input_tokens": 0,
         "output_tokens": 100}
LATER = {"input_tokens": 2, "cache_creation_input_tokens": 1_000, "cache_read_input_tokens": 80_000,
         "output_tokens": 300}


def transcript(folder, name, addrs, requests, model="claude-sonnet-5-5"):
    """A worker transcript as Claude Code writes it: the brief, then for each request one line per content
    block, every line carrying the request's usage. `requests`: (usage, number of blocks)."""
    brief = "Follow tools/batch/lean/worker.md exactly.\n" + "\n".join(
        f"Address: {a} ({size} bytes); context build/lean/ctx/{a}.txt" for a, size in addrs)
    lines = [{"type": "user", "message": {"role": "user", "content": brief}}]
    for i, (use, blocks) in enumerate(requests):
        for _ in range(blocks):
            lines.append({"type": "assistant", "message": {"id": f"msg_{name}_{i}", "model": model, "usage": use,
                                                           "content": [{"type": "text", "text": "..."}]}})
        lines.append({"type": "user", "message": {"role": "user", "content": [{"type": "tool_result"}]}})
    path = Path(folder) / f"{name}.jsonl"
    path.write_text("\n".join(json.dumps(x) for x in lines), encoding="utf-8")
    return path


class Transcripts(unittest.TestCase):
    def setUp(self):
        self.tmp = tempfile.TemporaryDirectory()
        self.addCleanup(self.tmp.cleanup)

    def job(self, name="a", addrs=(("7100000100", 512),), requests=((START, 3), (LATER, 2)), **kw):
        return meter.read_job(transcript(self.tmp.name, name, addrs, requests, **kw))


class Meter(Transcripts):
    """usage.py on made-up transcripts: each request once, its dollars, and the run's rate per matched KB."""

    def test_each_request_is_counted_once_however_many_lines_it_has(self):
        job = self.job()
        self.assertEqual(job["addrs"], {"7100000100": 512})
        self.assertEqual(job["requests"], [START, LATER])
        self.assertEqual(meter.context(job["requests"][0]), 80_002)

    def test_dollars_are_at_the_model_s_prices(self):
        d = meter.dollars(self.job())   # Sonnet 5.5: input 2, output 10, cache read 0.10, 5-minute write 2.50
        self.assertAlmostEqual(d["cache write"], 81_000 * 2.50 / 1e6)
        self.assertAlmostEqual(d["cache read"], 80_000 * 0.10 / 1e6)
        self.assertAlmostEqual(d["output"], 400 * 10 / 1e6)
        self.assertAlmostEqual(d["input"], 4 * 2 / 1e6)
        self.assertAlmostEqual(d["total"], d["cache write"] + d["cache read"] + d["output"] + d["input"])
        self.assertAlmostEqual(d["of which the start"], 80_002 * (2.50 + 0.10) / 1e6)

    def test_a_one_hour_write_is_priced_as_one(self):
        start = dict(START, cache_creation={"ephemeral_5m_input_tokens": 30_000, "ephemeral_1h_input_tokens": 50_000})
        d = meter.dollars(self.job(requests=((start, 1),), model="claude-opus-5-5"))
        self.assertAlmostEqual(d["cache write"], (30_000 * 5.00 + 50_000 * 8.00) / 1e6)

    def test_a_brief_that_names_no_function_is_no_worker(self):
        self.assertIsNone(self.job(addrs=()))

    def test_a_brief_passed_as_a_file_is_read_from_its_printout(self):
        path = transcript(self.tmp.name, "f", (), [(START, 1), (LATER, 1)])
        lines = path.read_text(encoding="utf-8").splitlines()
        printed = {"type": "user", "message": {"role": "user", "content": [
            {"type": "tool_result", "content": [{"type": "text", "text": "Address: 7100000300 (96 bytes); ctx"}]}]}}
        lines[2] = json.dumps(printed)   # the result of the first request's command: the printed brief
        path.write_text("\n".join(lines), encoding="utf-8")
        job = meter.read_job(path)
        self.assertEqual((job["addrs"], len(job["requests"])), ({"7100000300": 96}, 2))

    def test_the_run_s_rate_is_per_matched_kb_and_the_waste_is_counted(self):
        q = [dict(entry(attempts=[attempt("match", 100)]), size=512, status="matched"),
             dict(entry(attempts=[attempt("differs", 60)]), addr="7100000200", size=300, status="failed")]
        jobs = [self.job("a"), self.job("b", addrs=(("7100000200", 300),))]
        s = meter.summary(q, jobs)
        one = meter.dollars(jobs[0])["total"]
        self.assertEqual((s["jobs"], s["finished"], s["matched"], s["matched_kb"]), (2, 2, 1, 0.5))
        self.assertAlmostEqual(s["usd_per_kb"], round(2 * one / 0.5, 4), places=4)
        self.assertAlmostEqual(s["usd_no_match"], round(one, 4), places=4)
        self.assertEqual(s["models"]["sonnet-5-5"]["median_requests"], 2)
        self.assertIn("per matched KB", meter.report(s, 3.0))

    def test_only_jobs_of_the_queue_are_tied(self):
        paths = [transcript(self.tmp.name, "a", [("7100000100", 512)], [(START, 1)]),
                 transcript(self.tmp.name, "b", [("7100000999", 512)], [(START, 1)])]
        self.assertEqual([j["addrs"] for j in meter.tied_jobs([entry()], paths)], [{"7100000100": 512}])


class SpendLine(Transcripts):
    """coord.py wave prints the run's spend figure beside the reference line; it never stops the run."""

    def queue(self, matched=1, failed=1):
        q = [dict(entry(attempts=[attempt("match", 100)]), addr=f"71000001{i}0", size=512, status="matched")
             for i in range(matched)]
        q += [dict(entry(attempts=[attempt("differs", 60)]), addr=f"71000002{i}0", size=512, status="failed")
              for i in range(failed)]
        jobs = [self.job(e["addr"], addrs=((e["addr"], 512),)) for e in q]
        return q, jobs

    def test_the_figure_waits_for_enough_finished_functions(self):
        q, jobs = self.queue(matched=0, failed=2)
        self.assertIsNone(coord.spend_line(q, {"stop_usd_per_kb": 0.01, "stop_after": 3}, jobs))

    def test_over_the_line_it_says_so_and_is_no_stop(self):
        q, jobs = self.queue()
        line = coord.spend_line(q, {"stop_usd_per_kb": 0.01, "stop_after": 2}, jobs)
        self.assertTrue(line.startswith("SPEND: 2 functions finished, 1 matched (0.5 KB)"), line)
        self.assertIn("(over the reference line of $0.01)", line)
        self.assertIn("not a stop", line)

    def test_at_or_under_the_line(self):
        q, jobs = self.queue()
        self.assertIn("(at or under the reference line of $100.00)",
                      coord.spend_line(q, {"stop_usd_per_kb": 100.0, "stop_after": 2}, jobs))

    def test_no_match_at_all(self):
        q, jobs = self.queue(matched=0, failed=2)
        self.assertIn("nothing matched yet", coord.spend_line(q, {"stop_usd_per_kb": 1000.0, "stop_after": 2}, jobs))

    def test_without_transcripts_there_is_no_figure(self):
        q, _ = self.queue()
        self.assertIsNone(coord.spend_line(q, {"stop_usd_per_kb": 0.01, "stop_after": 2}, []))

    def test_wave_hands_out_jobs_over_the_line(self):
        q, jobs = self.queue(matched=1, failed=1)
        q.append(dict(entry(), addr="7100000300", unit=3))
        err = io.StringIO()
        with mock.patch.object(coord, "CFG", {"stop_usd_per_kb": 0.01, "stop_after": 2}), \
                mock.patch.object(coord.usage, "transcripts", lambda *a, **k: []), \
                mock.patch.object(coord.usage, "tied_jobs", lambda *a: jobs), \
                mock.patch.object(coord, "save", lambda q: None), \
                mock.patch.object(coord, "load", lambda: q), \
                mock.patch.object(coord, "record", lambda q: 0), \
                mock.patch.object(coord.sys, "argv", ["coord.py", "wave", "8"]), \
                contextlib.redirect_stdout(io.StringIO()) as out, contextlib.redirect_stderr(err):
            code = coord.main()
        self.assertIn(code, (0, None))
        self.assertIn('"7100000300"', out.getvalue())
        self.assertIn("SPEND:", err.getvalue())


class WorkerDefinition(unittest.TestCase):
    """.claude/agents/lean-worker.md: what every worker starts with."""

    def test_the_definition_keeps_the_worker_small_and_on_a_permitted_model(self):
        text = (KIT.parents[2] / ".claude" / "agents" / "lean-worker.md").read_text(encoding="utf-8")
        front = dict(line.split(":", 1) for line in text.split("---")[1].strip().splitlines())
        front = {k.strip(): v.strip() for k, v in front.items()}
        self.assertEqual(front["name"], "lean-worker")
        self.assertIn(front["model"], ("sonnet", "opus"))   # never Fable, never inherited (owner, 2026-12-01)
        self.assertEqual(front["omitClaudeMd"], "true")
        self.assertEqual({t.strip() for t in front["tools"].split(",")}, {"Bash", "Read", "Edit", "Write", "Grep", "Glob"})
        self.assertGreater(int(front["maxTurns"]), 0)
        self.assertIn("tools/batch/lean/worker.md", text)

    def test_an_attempt_is_one_message_written_with_the_file_tools(self):
        text = " ".join((KIT / "worker.md").read_text(encoding="utf-8").split())
        self.assertIn("One attempt is one message: write or revise the file with the Write or Edit tool", text)
        self.assertIn("Never write files through the shell", text)

    def test_the_coordinator_starts_lean_workers(self):
        text = (KIT / "COORDINATOR.md").read_text(encoding="utf-8")
        self.assertIn("subagent_type lean-worker", text)
        self.assertNotIn("subagent_type general-purpose", text)


class FileDrafts(unittest.TestCase):
    """coord.py file takes the path a worker's result names, copies it into drafts/ and unlinks it: only a job's
    own file, for an address the job was given."""

    def setUp(self):
        self.tmp = tempfile.TemporaryDirectory()
        self.addCleanup(self.tmp.cleanup)
        self.root = Path(self.tmp.name).resolve()
        (self.root / "src" / "game" / "CFoo").mkdir(parents=True)
        (self.root / "elsewhere").mkdir()
        self.saved = (coord.ROOT, coord.OUT)
        coord.ROOT, coord.OUT = self.root, self.root / "build" / "lean"
        coord.OUT.mkdir(parents=True)
        self.filed = []
        outer = self

        class FakeDrafts:
            FIELDS = ["address", "file"]
            REGISTERS = "registers"

            @staticmethod
            def init(version):
                pass

            @staticmethod
            def read_index():
                return []

            @staticmethod
            def write_index(rows):
                pass

            @staticmethod
            def grade(src, address):
                return {"similarity": "50"}

            @staticmethod
            def add(src, address, tag, note="", replace=False, remove=False, rows=None):
                outer.filed.append(Path(src))
                if remove:
                    Path(src).unlink()
                return {"address": hex(address), "file": "drafts/x.cpp", "difference": "other"}

        self.fake = FakeDrafts
        self.had = sys.modules.get("drafts")
        sys.modules["drafts"] = FakeDrafts
        self.addCleanup(self.restore)

    def restore(self):
        coord.ROOT, coord.OUT = self.saved
        if self.had is None:
            sys.modules.pop("drafts", None)
        else:
            sys.modules["drafts"] = self.had

    def run_file(self, file):
        e = dict(entry(attempts=[dict(attempt("registers", 90), file=file)]), status="registers")
        with contextlib.redirect_stdout(io.StringIO()) as out:
            coord.file_drafts([e], "T")
        return out.getvalue()

    def make(self, rel):
        path = self.root / rel
        path.write_text("int x;\n", encoding="utf-8")
        return path

    def test_the_jobs_own_file_is_filed_and_removed(self):
        src = self.make("src/game/CFoo/CFoo_Update_l000100.cpp")
        self.run_file("src/game/CFoo/CFoo_Update_l000100.cpp")
        self.assertEqual(self.filed, [src.resolve()])
        self.assertFalse(src.exists())

    def test_a_path_outside_the_jobs_folder_is_refused(self):
        victim = self.make("elsewhere/CFoo_Update_l000100.cpp")
        out = self.run_file("elsewhere/CFoo_Update_l000100.cpp")
        self.assertIn("REFUSED", out)
        self.assertTrue(victim.exists())
        self.assertEqual(self.filed, [])

    def test_an_absolute_path_is_refused(self):
        victim = self.make("elsewhere/CFoo_Update_l000100.cpp")
        out = self.run_file(str(victim))
        self.assertIn("REFUSED", out)
        self.assertTrue(victim.exists())
        self.assertEqual(self.filed, [])

    def test_a_path_that_escapes_with_dotdot_is_refused(self):
        victim = self.make("elsewhere/CFoo_Update_l000100.cpp")
        out = self.run_file("src/game/CFoo/../../../elsewhere/CFoo_Update_l000100.cpp")
        self.assertIn("REFUSED", out)
        self.assertTrue(victim.exists())
        self.assertEqual(self.filed, [])

    def test_an_address_the_job_was_not_given_is_refused(self):
        other = self.make("src/game/CFoo/CFoo_Update_l000200.cpp")
        out = self.run_file("src/game/CFoo/CFoo_Update_l000200.cpp")
        self.assertIn("REFUSED", out)
        self.assertIn("not named for", out)
        self.assertTrue(other.exists())
        self.assertEqual(self.filed, [])

    def test_a_symlink_out_of_the_folder_is_refused(self):
        victim = self.make("elsewhere/real.cpp")
        link = self.root / "src" / "game" / "CFoo" / "CFoo_Update_l000100.cpp"
        try:
            link.symlink_to(victim)
        except (OSError, NotImplementedError):
            self.skipTest("no symlinks here")
        out = self.run_file("src/game/CFoo/CFoo_Update_l000100.cpp")
        self.assertIn("REFUSED", out)
        self.assertTrue(victim.exists())
        self.assertEqual(self.filed, [])


class FilingBase(unittest.TestCase):
    """A temporary tree and a fake tools/drafts.py for the tests that run coord.py file and land."""

    def setUp(self):
        import drafts as real
        self.real = real
        self.tmp = tempfile.TemporaryDirectory()
        self.addCleanup(self.tmp.cleanup)
        self.root = Path(self.tmp.name).resolve()
        (self.root / "src" / "game" / "CFoo").mkdir(parents=True)
        (self.root / "src" / "game" / "shared").mkdir()
        (self.root / "src" / "game" / "shared" / "H.h").write_text("int h;\n", encoding="utf-8")
        (self.root / "drafts" / "game").mkdir(parents=True)
        self.out = self.root / "build" / "lean"
        (self.out / "drafts").mkdir(parents=True)
        self.old_index = []
        self.grade_result = {"difference": "operations", "similarity": "80"}
        self.seen = []
        self.added = []
        self.index_written = []
        outer = self

        class Fake:
            FIELDS = ["address", "file", "difference", "similarity"]
            REGISTERS = "registers or order"
            rehome = staticmethod(real.rehome)
            unit_named = staticmethod(real.unit_named)

            @staticmethod
            def init(version):
                pass

            @staticmethod
            def read_index():
                return list(outer.old_index)

            @staticmethod
            def write_index(rows):
                outer.index_written.append(list(rows))

            @staticmethod
            def grade(src, address):
                outer.seen.append(Path(src).read_text(encoding="utf-8"))
                return dict(outer.grade_result)

            @staticmethod
            def add(src, address, tag, note="", replace=False, remove=False, rows=None):
                outer.seen.append(Path(src).read_text(encoding="utf-8"))
                outer.added.append(Path(src).name)
                return {"address": hex(address), "file": "drafts/game/fn.cpp", "similarity": "50",
                        **{k: v for k, v in outer.grade_result.items() if k == "difference"}}

        self.fake = Fake
        saved = (coord.ROOT, coord.OUT, sys.modules.get("drafts"))
        coord.ROOT, coord.OUT = self.root, self.out
        sys.modules["drafts"] = Fake

        def restore():
            coord.ROOT, coord.OUT = saved[0], saved[1]
            sys.modules["drafts"] = saved[2]
        self.addCleanup(restore)

    def worker_draft(self):
        # written for src/game/CFoo/, where "../shared/H.h" resolves; it does not from build/lean/drafts/
        (self.out / "drafts" / "7100000100.cpp").write_text('#include "../shared/H.h"\nint x;\n', encoding="utf-8")
        return dict(entry(attempts=[dict(attempt("registers", 90), file="src/game/CFoo/CFoo_Update_l000100.cpp")]),
                    status="registers")

    def file(self, e):
        with contextlib.redirect_stdout(io.StringIO()) as out:
            code = coord.file_drafts([e], "T")
        return code, out.getvalue()


class FilingFixes(FilingBase):
    """coord.py file grades a draft where the worker's includes resolve and says aloud when one does not
    compile; registers.txt has LF ends; coord.py land retires the landed function's old draft; permute.py reads
    a list with carriage returns."""

    def test_the_draft_is_graded_where_the_workers_includes_resolve(self):
        code, _ = self.file(self.worker_draft())
        self.assertEqual(code, 0)
        self.assertTrue(self.seen)
        for text in self.seen:   # graded from build/lean/filing/: the include is written for that folder
            m = re.search(r'#include "([^"]+)"', text)
            self.assertTrue((self.out / "filing" / m.group(1)).resolve().is_file(), text)
        self.assertFalse(list((self.out / "filing").glob("*.cpp")))   # the staged copy is not left behind

    def test_a_compile_failure_is_a_note_and_keeps_the_old_draft(self):
        self.old_index = [{"address": "0x7100000100", "file": "drafts/game/fn.cpp", "difference": "operations",
                           "similarity": "40"}]
        self.grade_result = {"difference": "build fails", "similarity": "", "error": "unknown type name"}
        code, out = self.file(self.worker_draft())
        self.assertEqual(code, 0)   # a note since 2026-12-15 (the audit's A82), never a stop
        self.assertIn("FILING FAILED 0x7100000100", out)
        self.assertIn("FILING FAILED: 1 draft", out)
        self.assertNotIn("kept the draft there is", out)

    def test_a_compile_failure_with_no_old_draft_is_counted_too(self):
        self.grade_result = {"difference": "build fails", "similarity": ""}
        code, out = self.file(self.worker_draft())
        self.assertEqual(code, 0)
        self.assertIn("FILING FAILED: 1 draft", out)

    def test_registers_txt_has_lf_ends(self):
        self.grade_result = {"difference": "registers or order", "similarity": "90"}
        self.file(self.worker_draft())
        raw = (self.out / "registers.txt").read_bytes()
        self.assertEqual(raw, b"drafts/game/fn.cpp\n")

    def test_permute_skips_nothing_for_a_carriage_return(self):
        import permute
        (self.root / "drafts" / "game" / "fn.cpp").write_text("int x;\n", encoding="utf-8")
        args = mock.Mock(files=[str(self.root / "drafts" / "game" / "fn.cpp") + "\r", "\r"], drafts=False, minor=False)
        with mock.patch.object(permute, "ROOT", self.root):
            self.assertEqual(permute.targets(args), [("drafts/game/fn.cpp", None)])

    def test_land_retires_the_old_draft_and_its_row(self):
        real = self.real
        (self.root / "src" / "game" / "CFoo" / "CFoo_Update_l000100.cpp").write_text(
            "int fn_7100000100(int a) { return a; }\n", encoding="utf-8")
        old = self.root / "drafts" / "game" / "fn_7100000100.cpp"
        old.write_text("int fn_7100000100(int a) { return a + 0; }\n", encoding="utf-8")
        rows = [{"address": "0x7100000100", "file": "drafts/game/fn_7100000100.cpp"},
                {"address": "0x7100000200", "file": "drafts/game/fn_7100000200.cpp"}]
        written = []
        e = dict(entry(attempts=[dict(attempt("match", 100), file="src/game/CFoo/CFoo_Update_l000100.cpp")]),
                 status="matched")
        fake_functions = mock.Mock(rows=lambda: [])
        sys.modules["drafts"] = real
        with mock.patch.object(real, "ROOT", self.root), mock.patch.object(real, "init"), \
                mock.patch.object(real, "read_index", lambda: rows), \
                mock.patch.object(real, "write_index", lambda r: written.append(list(r))), \
                mock.patch.dict(sys.modules, {"dread.functions": fake_functions}), \
                mock.patch.object(coord.subprocess, "run") as run, \
                contextlib.redirect_stdout(io.StringIO()) as out:
            code = coord.retire_drafts([e], ["src/game/CFoo/CFoo_Update_l000100.cpp"])
        self.assertEqual(code, 0, out.getvalue())
        self.assertFalse(old.exists())
        self.assertEqual([r["address"] for r in written[-1]], ["0x7100000200"])
        self.assertIn("drafts/game/fn_7100000100.cpp", run.call_args[0][0])

    def test_the_draft_keeps_the_worker_s_unit_named_file_name(self):
        self.file(self.worker_draft())
        self.assertEqual(self.added, ["CFoo_Update_l000100.cpp"])   # drafts.add keeps a name of that form
        e = self.worker_draft()
        e["attempts"][-1]["file"] = "src/game/CFoo/CFoo_<What>_l000100.cpp"   # the pattern, never written
        self.added.clear()
        self.file(e)
        self.assertEqual(self.added, ["7100000100.cpp"])

    def test_an_ungraded_final_text_is_counted_as_filing_graded_it(self):
        # the worker's budget was spent at 65.8%; its last edit, never graded, matches when filed
        self.grade_result = {"difference": "match", "similarity": "100.0"}
        e = self.worker_draft()
        e["attempts"][-1].update(outcome="differs", best=65.8, graded=[50.0, 60.0, 65.8], matched_on=None)
        e["status"], e["size"] = "failed", 1024
        other = dict(entry(attempts=[dict(attempt("differs", 40), graded=[40.0])]), addr="7100000200",
                     status="failed")
        code, out = self.file(e)
        self.assertEqual(code, 0)
        self.assertIn("FILED GRADE DIFFERS 0x7100000100: the worker recorded differs (65.8%), filing graded match",
                      out)
        self.assertEqual(e["filed"]["difference"], "match")
        self.assertEqual(e["status"], "failed")          # the queue keeps the worker's word
        self.assertEqual(meter.status_of(e), "matched")
        self.assertEqual(meter.status_of(other), "failed")
        # reported on its own line, never in the headline matched count or the spend figure
        s = meter.summary([e, other], [])
        self.assertEqual((s["matched"], s["filed_match"]), (0, {"functions": 1, "kb": 1.0}))
        self.assertIn("filed as match, not landed (not in the matched count): 1 function, 1.0 KB; drafts.py "
                      "promote lands them", meter.beside(s))
        st = coord.attempt_stats([e, other])
        self.assertEqual((st["matched_on_attempt"], st["filed_as_match_not_landed"]), ({}, ["0x7100000100"]))
        with contextlib.redirect_stdout(io.StringIO()) as printed:
            coord.stats([e, other])
        s = json.loads(printed.getvalue())
        self.assertEqual(s["status"], {"failed": 2})
        self.assertEqual(s["attempts"], {"sonnet/differs": 2})
        self.assertEqual(s["filed_grade_differs"], {"0x7100000100": "differs -> match"})
        self.assertEqual(s["status_with_filed_grades"], {"matched": 1, "failed": 1})

    def test_a_filed_grade_that_agrees_is_not_printed(self):
        self.grade_result = {"difference": "registers or order", "similarity": "90"}
        code, out = self.file(self.worker_draft())
        self.assertNotIn("FILED GRADE DIFFERS", out)


class ContinuedQueue(FilingBase):
    """A queue continued by a second run: file and land leave what an earlier run handled alone, and land holds a
    match back as `held`, not `failed`."""

    SRC = "src/game/CFoo/CFoo_Update_l000100.cpp"

    def matched(self, **kw):
        return dict(entry(attempts=[dict(attempt("match", 100), file=self.SRC)]), status="matched", **kw)

    def land(self, q, tag=None, tree=None, run=None, drafted=()):
        done = mock.Mock(returncode=0, stdout="", stderr="")
        with mock.patch.object(coord.verifiers, "refusal", return_value=None), \
                mock.patch.object(coord, "save"), \
                mock.patch.object(coord, "draft_addresses", return_value=set(drafted)), \
                mock.patch.object(coord, "retire_drafts", return_value=0), \
                mock.patch.object(coord.subprocess, "run", side_effect=run or (lambda *a, **k: done)) as sp, \
                contextlib.redirect_stdout(io.StringIO()) as out:
            code = coord.land(q, tag, {} if tree is None else tree)
        return code, out.getvalue(), sp

    def test_file_skips_a_function_src_already_defines(self):
        e = self.worker_draft()
        e["status"] = "failed"
        with contextlib.redirect_stdout(io.StringIO()) as out:
            code = coord.file_drafts([e], "T", {0x7100000100: "O"})
        self.assertEqual(code, 0)
        self.assertIn("SKIP 0x7100000100: already defined in src/ (status O); not filed again", out.getvalue())
        self.assertEqual((self.added, self.seen, "filed_by" in e), ([], [], False))

    def test_file_skips_what_another_run_filed_and_files_its_own_again(self):
        e = self.worker_draft()
        e["filed_by"] = "run1"
        code, out = self.file(e)
        self.assertIn("SKIP 0x7100000100: filed by run 'run1'", out)
        self.assertEqual(self.added, [])
        e["filed_by"] = "T"   # the same run files again (after a FILING FAILED fix)
        self.file(e)
        self.assertEqual(len(self.added), 1)

    def test_file_records_the_run_and_a_from_src_entry_is_not_skipped_by_the_tree(self):
        e = self.worker_draft()
        code, _ = self.file(e)
        self.assertEqual(e["filed_by"], "T")
        self.assertIsNone(coord.earlier_run(dict(e, in_src={"status": "M"}), "filed_by", "U", {0x7100000100: "M"}))
        self.assertIsNone(coord.earlier_run(self.worker_draft(), "filed_by", "T", {0x7100000100: "U"}))

    def test_land_skips_an_entry_an_earlier_run_landed(self):
        (self.root / self.SRC).write_text("int x;\n", encoding="utf-8")
        old = self.matched(landed_by="run1")
        tree_done = self.matched()
        code, out, sp = self.land([old], tag="run2")
        self.assertIn("SKIP 0x7100000100: landed by run 'run1'", out)
        self.assertIn("no matches to land", out)
        code, out, sp = self.land([tree_done], tree={0x7100000100: "m"})
        self.assertIn("SKIP 0x7100000100: already defined in src/ (status m)", out)
        self.assertNotIn("MISSING", out)
        sp.assert_not_called()

    def test_land_records_who_landed_and_a_missing_file_with_a_draft_row_is_held(self):
        (self.root / self.SRC).write_text("int x;\n", encoding="utf-8")
        e = self.matched()
        code, out, sp = self.land([e], tag="run2")
        self.assertEqual((code, e["landed_by"], e["status"]), (0, "run2", "matched"))
        gone = self.matched()
        (self.root / self.SRC).unlink()
        code, out, sp = self.land([gone], tag="run3", drafted={0x7100000100})
        self.assertNotIn("MISSING", out)
        self.assertIn("SKIP 0x7100000100: held", out)
        self.assertEqual(gone["status"], "held")
        code, out, sp = self.land([self.matched()], tag="run3")
        self.assertIn("MISSING", out)

    def test_land_holds_a_match_the_declaration_check_names(self):
        (self.root / self.SRC).write_text("int x;\n", encoding="utf-8")
        e = self.matched()

        def run(cmd, **kw):
            if "declfile.py" in cmd[1]:
                return mock.Mock(returncode=1, stdout=f"{self.SRC}: declared with other types\ndeclfile: 1 problems",
                                 stderr="")
            return mock.Mock(returncode=0, stdout="", stderr="")
        code, out, sp = self.land([e], run=run)
        self.assertEqual((code, e["status"]), (1, "held"))
        self.assertIn("declarations: ", e["held"])
        self.assertNotIn("landed_by", e)
        # stats counts it apart from `failed`
        failed = dict(self.matched(), addr="7100000200", status="failed")
        with contextlib.redirect_stdout(io.StringIO()) as printed:
            coord.stats([e, failed])
        s = json.loads(printed.getvalue())
        self.assertEqual((s["status"], list(s["held"])), ({"held": 1, "failed": 1}, ["0x7100000100"]))
        # fixed, it is graded again and lands
        code, out, sp = self.land([e])
        self.assertEqual((code, e["status"], "held" in e), (0, "matched", False))


class Recover(unittest.TestCase):
    """A worker that ends without its result file: coord.py rebuilds the result from try.py's count."""

    def setUp(self):
        self.tmp = tempfile.TemporaryDirectory()
        self.addCleanup(self.tmp.cleanup)
        self.root = Path(self.tmp.name).resolve()
        (self.root / "src" / "game" / "CFoo").mkdir(parents=True)
        self.out = self.root / "build" / "lean"
        (self.out / "attempts").mkdir(parents=True)
        (self.out / "results").mkdir()
        saved = (coord.ROOT, coord.OUT)
        coord.ROOT, coord.OUT = self.root, self.out
        self.addCleanup(lambda: setattr(coord, "ROOT", saved[0]) or setattr(coord, "OUT", saved[1]))

    def count(self, addr, runs, file):
        state = {"addr": addr, "job": 0, "budget": 3, "build_failures": 0, "confirm": 0, "file": file,
                 "graded": [{"score": s, "kind": k, "match": m} for s, k, m in runs]}
        (self.out / "attempts" / f"{addr}.json").write_text(json.dumps(state), encoding="utf-8")

    def running(self, addr):
        return dict(running(addr=addr), running_model="sonnet", file=f"src/game/CFoo/CFoo_<What>_l{addr[-6:]}.cpp")

    def test_a_match_with_no_result_file_is_rebuilt_and_lands(self):
        own = "src/game/CFoo/CFoo_Fall_l000100.cpp"
        (self.root / own).write_text("int x;\n", encoding="utf-8")
        self.count("7100000100", [(70.0, "operations", False), (100.0, "", True)], own)
        q = [self.running("7100000100")]
        with contextlib.redirect_stdout(io.StringIO()) as out:
            self.assertEqual(coord.record(q), 0)
            self.assertEqual(q[0]["status"], "running")   # record alone rebuilds nothing
            self.assertEqual(coord.recover(q), 1)
        self.assertIn("RECOVERED 0x7100000100", out.getvalue())
        self.assertEqual(q[0]["status"], "matched")
        a = q[0]["attempts"][-1]
        self.assertEqual((a["outcome"], a["best"], a["attempts"], a["file"], a["matched_on"], a["model"]),
                         ("match", 100.0, 2, own, 2, "sonnet"))
        self.assertTrue(a["recovered"])

    def test_a_spent_budget_is_rebuilt_as_its_last_kind(self):
        self.count("7100000100", [(60.0, "operations", False), (80.0, "registers", False),
                                  (88.0, "order (3 pairs)", False)], "build/lean/drafts/7100000100.cpp")
        self.count("7100000200", [(30.0, "control", False)], "src/game/CFoo/CFoo_Get_l000200.cpp")
        q = [self.running("7100000100"), dict(self.running("7100000200"))]
        with contextlib.redirect_stdout(io.StringIO()):
            coord.recover(q)
        first, second = q[0]["attempts"][-1], q[1]["attempts"][-1]
        self.assertEqual((first["outcome"], first["best"]), ("order", 88.0))
        self.assertNotIn("file", first)        # a file outside the job's folder: filing takes build/lean/drafts/
        self.assertEqual(q[0]["status"], "registers")
        self.assertEqual((second["outcome"], second["file"]), ("differs", "src/game/CFoo/CFoo_Get_l000200.cpp"))

    def test_a_match_graded_outside_src_is_left_for_filing_to_grade(self):
        self.count("7100000100", [(100.0, "", True)], "build/lean/drafts/7100000100.cpp")
        q = [self.running("7100000100")]
        with contextlib.redirect_stdout(io.StringIO()):
            coord.recover(q)
        self.assertEqual(q[0]["attempts"][-1]["outcome"], "differs")

    def test_a_match_then_a_differing_run_is_differs(self):
        own = "src/game/CFoo/CFoo_Fall_l000100.cpp"
        self.count("7100000100", [(100.0, "", True), (91.0, "operations", False)], own)   # then the worker died
        q = [self.running("7100000100")]
        with contextlib.redirect_stdout(io.StringIO()):
            coord.recover(q)
        a = q[0]["attempts"][-1]
        self.assertEqual((a["outcome"], a["best"]), ("differs", 100.0))
        self.assertNotEqual(q[0]["status"], "matched")

    def test_a_count_an_older_try_py_wrote_is_differs(self):
        self.count("7100000100", [(100.0, "", True)], None)
        q = [self.running("7100000100")]
        with contextlib.redirect_stdout(io.StringIO()):
            coord.recover(q)
        self.assertEqual(q[0]["attempts"][-1]["outcome"], "differs")

    def test_a_rebuilt_match_counts_only_once_land_graded_it_again(self):
        own = "src/game/CFoo/CFoo_Fall_l000100.cpp"
        self.count("7100000100", [(100.0, "", True)], own)
        q = [dict(self.running("7100000100"), size=1024)]
        with contextlib.redirect_stdout(io.StringIO()):
            coord.recover(q)
        self.assertEqual(q[0]["status"], "matched")
        s = meter.summary(q, [])
        self.assertEqual((s["matched"], s["recovered_match"]), (0, 1))
        q[0]["attempts"][-1]["regraded"] = True   # what coord.land sets when its grade still matches
        self.assertEqual(meter.summary(q, [])["matched"], 1)

    def test_a_job_try_py_never_counted_is_requeued_once_then_failed(self):
        q = [self.running("7100000300")]
        with contextlib.redirect_stdout(io.StringIO()) as out:
            self.assertEqual(coord.recover(q), 0)
        self.assertIn("REQUEUED 0x7100000300", out.getvalue())
        self.assertEqual((q[0]["status"], q[0]["attempts"], q[0]["requeues"]), ("queued", [], 1))
        self.assertNotIn("running_model", q[0])
        q[0].update(status="running", running_model="sonnet", budget=3)   # handed out again; its worker dies again
        with contextlib.redirect_stdout(io.StringIO()) as out:
            coord.recover(q)
        self.assertIn("GAVE UP 0x7100000300", out.getvalue())
        self.assertEqual((q[0]["status"], q[0]["attempts"][-1]["outcome"]), ("failed", "skipped"))
        self.assertEqual(coord.wave(q, 8, cfg={}), [])   # never handed out again

    def run_main(self, q, *argv):
        (self.out / "queue.json").write_text(json.dumps(q), encoding="utf-8")
        with mock.patch.object(coord, "Q", self.out / "queue.json"), \
                mock.patch.object(coord, "spend_line", lambda q: None), \
                mock.patch.object(coord, "wave", lambda q, k, per=None: []), \
                mock.patch.object(coord.sys, "argv", ["coord.py", *argv]), \
                contextlib.redirect_stdout(io.StringIO()) as out:
            coord.main()
        return json.loads((self.out / "queue.json").read_text(encoding="utf-8")), out.getvalue()

    def test_wave_without_ended_leaves_a_running_job_alone(self):
        self.count("7100000100", [(70.0, "operations", False)], "src/game/CFoo/CFoo_Fall_l000100.cpp")
        live = [self.running("7100000100"), self.running("7100000300")]   # one has graded, one not yet
        q, out = self.run_main(live, "wave", "8")
        self.assertEqual([e["status"] for e in q], ["running", "running"])
        self.assertEqual([e["attempts"] for e in q], [[], []])
        self.assertNotIn("RECOVERED", out)
        self.assertNotIn("REQUEUED", out)
        q, out = self.run_main(live, "wave", "8", "--ended")
        self.assertIn("RECOVERED 0x7100000100", out)
        self.assertIn("REQUEUED 0x7100000300", out)

    def test_a_written_result_is_recorded_as_before(self):
        self.count("7100000100", [(90.0, "registers", False)], "src/game/CFoo/CFoo_Get_l000100.cpp")
        (self.out / "results" / "7100000100.json").write_text(json.dumps(
            {"addr": "7100000100", "outcome": "registers", "best": 90.0, "attempts": 1,
             "file": "src/game/CFoo/CFoo_Get_l000100.cpp", "blocker": "x8"}), encoding="utf-8")
        q = [self.running("7100000100")]
        with contextlib.redirect_stdout(io.StringIO()) as out:
            self.assertEqual(coord.record(q), 1)
            self.assertEqual(coord.recover(q), 0)
        self.assertNotIn("RECOVERED", out.getvalue())
        self.assertNotIn("recovered", q[0]["attempts"][-1])

    def test_try_py_keeps_the_file_it_graded(self):
        self.assertEqual(grader.repo_path(grader.ROOT / "src" / "x.cpp"), "src/x.cpp")
        with tempfile.TemporaryDirectory() as tmp:
            self.assertEqual(grader.repo_path(Path(tmp) / "x.cpp"), (Path(tmp) / "x.cpp").as_posix())


class LiveQueues(unittest.TestCase):
    """prepare.py leaves out a function another live run has queued (the 2026-12-15 audit, A94)."""

    def setUp(self):
        self.prepare = load("prepare")
        self.tmp = Path(self.enterContext(tempfile.TemporaryDirectory()))

    def tree(self, name, entries):
        root = self.tmp / name
        (root / "build" / "lean").mkdir(parents=True)
        if entries is not None:
            (root / "build" / "lean" / "queue.json").write_text(json.dumps(entries), encoding="utf-8")
        return root

    def found(self, roots, merged=(), dirty=()):
        def git(args, cwd):
            if args[:2] == ["worktree", "list"]:
                return 0, "".join(f"worktree {r.as_posix()}\nHEAD {r.name}\nbranch refs/heads/{r.name}\n\n"
                                  for r in roots)
            if args[0] == "merge-base":
                return (0 if args[2] in merged else 1), ""
            if args[0] == "status":
                return 0, (" M src/a.cpp\n" if Path(cwd).name in dirty else "")
            raise AssertionError(args)
        return self.prepare.live_queues(roots[0], "origin/main", git)

    def test_a_running_or_unmerged_run_keeps_its_functions(self):
        me = self.tree("me", [{"addr": "7100000900", "status": "queued"}])
        busy = self.tree("busy", [{"addr": "7100000100", "status": "running"}])
        open_pr = self.tree("open", [{"addr": "7100000200", "status": "matched"}])
        self.assertEqual(self.found([me, busy, open_pr]), {0x7100000100: "busy", 0x7100000200: "open"})

    def test_a_merged_clean_run_is_done(self):
        me = self.tree("me", None)
        done = self.tree("done", [{"addr": "7100000100", "status": "matched"}])
        self.assertEqual(self.found([me, done], merged=("done",)), {})
        self.assertEqual(self.found([me, done], merged=("done",), dirty=("done",)), {0x7100000100: "done"})

    def test_this_worktree_s_own_queue_is_not_read(self):
        me = self.tree("me", [{"addr": "7100000100", "status": "running"}])
        self.assertEqual(self.found([me]), {})

    def test_git_status_in_another_worktree_takes_no_lock(self):
        me = self.tree("me", None)
        other = self.tree("other", [{"addr": "7100000100", "status": "matched"}])
        envs = []

        def run(cmd, **kw):
            envs.append((cmd[1], (kw.get("env") or {}).get("GIT_OPTIONAL_LOCKS")))
            if cmd[1] == "worktree":
                out = "".join(f"worktree {r.as_posix()}\nHEAD {r.name}\n\n" for r in (me, other))
                return mock.Mock(returncode=0, stdout=out)
            return mock.Mock(returncode=0, stdout="")   # merged (merge-base 0), clean (status empty)
        with mock.patch.object(self.prepare.subprocess, "run", run):
            self.assertEqual(self.prepare.live_queues(me, "origin/main"), {})
        self.assertIn(("status", "0"), envs)
        self.assertTrue(all(lock == "0" for _, lock in envs), envs)

    def test_worktrees_are_read_from_git_s_list(self):
        text = "worktree C:/a\nHEAD 1111\nbranch refs/heads/x\n\nworktree C:/b\nHEAD 2222\ndetached\n\n"
        self.assertEqual(self.prepare.worktrees(text), [(Path("C:/a"), "1111"), (Path("C:/b"), "2222")])


class GhidraView(unittest.TestCase):
    def test_a_view_past_its_time_is_left_out_and_prepare_goes_on(self):
        prepare = load("prepare")
        with tempfile.TemporaryDirectory() as tmp:
            path = Path(tmp) / "7100000100.txt"
            slow = mock.Mock(side_effect=prepare.subprocess.TimeoutExpired(["ghidra"], 120))
            with mock.patch.object(prepare.subprocess, "run", slow):
                self.assertEqual(prepare.ghidra_view("7100000100", path, 120), "Ghidra ran past 120 s")
            self.assertEqual(slow.call_args.kwargs["timeout"], 120)
            failed = mock.Mock(return_value=mock.Mock(stdout="", stderr="no project", returncode=1))
            with mock.patch.object(prepare.subprocess, "run", failed):
                self.assertEqual(prepare.ghidra_view("7100000100", path), "no project")
            self.assertFalse(path.exists())
            ok = mock.Mock(return_value=mock.Mock(stdout="// Ghidra decompilation\n", stderr="", returncode=0))
            with mock.patch.object(prepare.subprocess, "run", ok):
                self.assertIsNone(prepare.ghidra_view("7100000100", path))
            self.assertTrue(path.exists())


class GivenOrder(unittest.TestCase):
    def test_the_list_s_order_is_kept(self):
        prepare = load("prepare")
        q = [dict(entry(), addr=a, size=s, prior=p) for a, s, p in
             (("7100000100", 900, None), ("7100000200", 100, {"best": 70, "blocker": ""}), ("7100000300", 300, None))]
        given = [0x7100000200, 0x7100000300, 0x7100000100, 0x7100000200]
        self.assertEqual([e["addr"] for e in prepare.sort_entries(q, "given", given)],
                         ["7100000200", "7100000300", "7100000100"])
        self.assertIn("given", prepare.ORDERS)


class CoordinatorOverhead(Transcripts):
    """usage.py: the coordinator's own transcript names the queue's functions too; it is overhead, not a job."""

    def coordinator(self, name="coord", agent_call=True, printed_wave=True):
        path = transcript(self.tmp.name, name, (), [(START, 1), (LATER, 1)], model="claude-opus-5-5")
        lines = [json.loads(x) for x in path.read_text(encoding="utf-8").splitlines()]
        wave = json.dumps({"addr": "7100000100", "addrs": ["7100000100"], "model": "sonnet",
                           "prompt": "Follow tools/batch/lean/worker.md exactly.\nAddress: 7100000100 (512 bytes); ctx"})
        text = wave if printed_wave else "Address: 7100000100 (512 bytes)"
        lines[2] = {"type": "user", "message": {"role": "user", "content": [
            {"type": "tool_result", "content": [{"type": "text", "text": text}]}]}}
        if agent_call:
            lines[3]["message"]["content"] = [{"type": "tool_use", "name": "Agent",
                                               "input": {"subagent_type": "lean-worker"}}]
        path.write_text("\n".join(json.dumps(x) for x in lines), encoding="utf-8")
        return meter.read_job(path)

    def test_it_is_known_by_its_printed_wave_or_its_agent_calls(self):
        self.assertTrue(self.coordinator()["coordinator"])
        self.assertTrue(self.coordinator("c2", agent_call=False)["coordinator"])
        self.assertTrue(self.coordinator("c3", printed_wave=False)["coordinator"])
        self.assertFalse(self.job()["coordinator"])

    def test_the_figure_counts_every_tied_transcript_with_no_split(self):
        q = [dict(entry(attempts=[attempt("match", 100)]), size=1024, status="matched")]
        worker, boss = self.job("a", addrs=(("7100000100", 1024),)), self.coordinator()
        s = meter.summary(q, [worker, boss])
        w, c = meter.dollars(worker)["total"], meter.dollars(boss)["total"]
        # every tied transcript, the coordinator's included; the overhead split went with the stop line (A101)
        self.assertEqual(s["jobs"], 2)
        self.assertAlmostEqual(s["usd_per_kb"], round(w + c, 4), places=4)
        self.assertNotIn("workers", s)
        self.assertNotIn("coordinator", s)
        text = meter.report(s, 5.0)
        self.assertIn("per matched function", text)
        self.assertIn("(reference line $5.00 per matched KB; a figure, not a stop)", text)
        self.assertIn("(over the reference line", coord.spend_line(q, {"stop_usd_per_kb": w * 1.01, "stop_after": 1},
                                                                   [worker, boss]))


class Outcomes(unittest.TestCase):
    """outcomes.py: the record behind the admission line, the early stop and the retry (made-up runs)."""

    @classmethod
    def setUpClass(cls):
        cls.o = load("outcomes")

    def test_a_job_is_read_from_try_s_count_before_the_queue(self):
        queue = [{"addr": "a", "attempts": [{"model": "sonnet", "graded": [20, 40], "matched_on": None},
                                            {"model": "opus", "graded": [80, 100], "matched_on": 2}]},
                 {"addr": "b", "attempts": [{"outcome": "differs", "best": 50, "model": "opus"}]}]   # never counted
        states = [{"addr": "a", "job": 1, "graded": [{"score": 80, "match": False}, {"score": 100, "match": True}]},
                  {"addr": "c", "job": 0, "graded": [{"score": 10, "match": False}]},
                  {"addr": "c", "graded": []}]
        jobs = self.o.jobs_of("r", queue, states)
        self.assertEqual([(j["addr"], j["job"], j["model"], j["matched_on"]) for j in jobs],
                         [("a", 0, "sonnet", None), ("a", 1, "opus", 2), ("c", 0, "?", None)])

    def test_early_stop_counts_only_jobs_that_went_on_unmatched(self):
        jobs = [{"scores": [10, 20, 30], "matched_on": None},   # low, went on, never matched
                {"scores": [15, 100], "matched_on": 2},          # low, matched later
                {"scores": [100], "matched_on": 1},              # matched at once: not counted
                {"scores": [30], "matched_on": None},            # ended after one: not counted
                {"scores": [85, 90, 95], "matched_on": None}]    # close, went on
        t = self.o.early_stop(jobs, 1, stops=(50,))
        self.assertEqual(t["jobs"], 3)
        self.assertEqual(t["lines"], [{"under": 50, "jobs_ended": 2, "attempts_saved": 3, "matches_lost": 1,
                                       "matches_after_n": 1}])
        self.assertEqual([(b["best"], b["jobs"], b["matched_later"]) for b in t["bands"]],
                         [("0-20", 2, 1), ("80-90", 1, 0)])

    def test_admission_shows_what_each_line_keeps_out(self):
        def e(lined, refs, status, graded=(10, 20)):
            return {"nearest": {"lined": lined}, "refs": refs, "status": status,
                    "attempts": [{"graded": list(graded)}]}
        entries = [e(0.2, [], "failed"), e(0.3, [], "matched"), e(0.2, [{"addr": 1}], "matched"),
                   e(0.6, [], "registers"), {"status": "failed", "attempts": [{"graded": [1]}]}]   # no refs key
        a = self.o.admission(entries, lines=(0.4,))
        self.assertEqual(a["lines"], [{"line": 0.4, "functions": 4, "kept_out": 2, "matched_lost": 1,
                                       "registers_lost": 0, "matched_kept": 1, "attempts_saved": 4}])

    def test_retry_by_the_sonnet_best(self):
        entries = [{"attempts": [{"model": "sonnet", "outcome": "differs", "best": 80},
                                 {"model": "opus", "outcome": "match", "best": 100}]},
                   {"attempts": [{"model": "sonnet", "outcome": "differs", "best": 50}]},
                   {"attempts": [{"model": "sonnet", "outcome": "registers", "best": 97}]}]
        self.assertEqual(self.o.retry(entries), [
            {"best": "40-60", "sonnet_non_matches": 1, "opus_retries": 0, "retry_matched": 0},
            {"best": "80-90", "sonnet_non_matches": 1, "opus_retries": 1, "retry_matched": 1}])

    def test_it_reads_a_run_folder(self):
        with tempfile.TemporaryDirectory() as d:
            (Path(d) / "attempts").mkdir()
            (Path(d) / "queue.json").write_text(json.dumps([{"addr": "a", "status": "failed", "nearest": {"lined": 0.1},
                                                             "refs": [], "attempts": [
                                                                 {"model": "sonnet", "graded": [5, 6], "outcome": "differs",
                                                                  "best": 6}]}]), encoding="utf-8")
            (Path(d) / "attempts" / "a.seen.json").write_text("{}", encoding="utf-8")
            with contextlib.redirect_stdout(io.StringIO()) as out:
                self.o.main([d])
        self.assertIn("1 run(s), 1 queue entries, 1 jobs try.py counted", out.getvalue())
        self.assertNotIn("ended early", out.getvalue())

    def test_a_job_the_early_stop_ended_is_read_from_either_record(self):
        queue = [{"addr": "a", "attempts": [{"model": "sonnet", "graded": [10, 20], "matched_on": None,
                                            "ended_early": {"after": 2, "best": 20.0, "under": 30.0}}]},
                 {"addr": "b", "attempts": [{"model": "sonnet", "graded": [10, 20, 30], "matched_on": None}]}]
        states = [{"addr": "c", "job": 0, "graded": [{"score": 5, "match": False}], "ended_early": {"after": 1}}]
        jobs = self.o.jobs_of("r", queue, states)
        self.assertEqual([(j["addr"], j["ended_early"]) for j in jobs], [("a", True), ("b", False), ("c", True)])

    def test_a_job_the_early_stop_ended_is_not_measured(self):
        jobs = [{"scores": [10, 20, 30], "matched_on": None, "ended_early": False},
                {"scores": [10, 20], "matched_on": None, "ended_early": True},     # cut short: own row
                {"scores": [10, 20, 30], "matched_on": None, "ended_early": True}]
        t = self.o.early_stop(jobs, 1, stops=(50,))
        self.assertEqual(t["jobs"], 1)
        self.assertEqual(t["lines"][0]["jobs_ended"], 1)
        self.assertEqual(t["ended_early"], {"jobs": 2, "attempts": 5})

    def test_admission_reports_a_function_cut_short_on_its_own_row(self):
        def e(lined, status, early=False):
            a = {"graded": [10, 20]}
            if early:
                a["ended_early"] = {"after": 2}
            return {"nearest": {"lined": lined}, "refs": [], "status": status, "attempts": [a]}
        a = self.o.admission([e(0.2, "failed"), e(0.2, "failed", early=True), e(0.6, "matched", early=True)],
                             lines=(0.4,))
        self.assertEqual(a["ended_early"], {"functions": 2, "matched": 1, "registers": 0})
        self.assertEqual((a["lines"][0]["functions"], a["lines"][0]["kept_out"], a["lines"][0]["attempts_saved"]),
                         (1, 1, 2))
        self.assertEqual(sum(b["functions"] for b in a["bands"]), 1)

    def test_the_report_prints_the_ended_early_rows(self):
        with tempfile.TemporaryDirectory() as d:
            (Path(d) / "queue.json").write_text(json.dumps([
                {"addr": "a", "status": "failed", "nearest": {"lined": 0.1}, "refs": [],
                 "attempts": [{"model": "sonnet", "graded": [5, 6], "outcome": "differs", "best": 6,
                               "ended_early": {"after": 2, "best": 6.0, "under": 30.0}}]}]), encoding="utf-8")
            with contextlib.redirect_stdout(io.StringIO()) as out:
                self.o.main([d])
        text = out.getvalue()
        self.assertIn("1 ended early by a run's early stop, on rows of their own", text)
        self.assertIn("ended early (any band; not in the lines below)", text)
        self.assertIn("(not measured: the run's early stop ended them, 2 graded attempts)", text)


class PrepareMain(unittest.TestCase):
    """prepare.py main()'s admission wiring, with stand-ins for the binary, the function list and the searches."""

    FUNCS = {0x7100000100: (200, "fn_7100000100", "U"),    # a reference match: admitted
             0x7100000200: (200, "fn_7100000200", "U"),    # no reference, lined 0.20: kept out at 0.35
             0x7100000300: (200, "fn_7100000300", "U")}    # no reference, lined 0.40: admitted at 0.35
    LINED = {0x7100000100: 0.10, 0x7100000200: 0.20, 0x7100000300: 0.40}

    def run_main(self, *argv, drafts=None, funcs=None, dirty="", taken=None, pool=False, proved=()):
        prepare = load("prepare")
        funcs = funcs or self.FUNCS
        tmp = Path(self.enterContext(tempfile.TemporaryDirectory()))
        out = tmp / "lean"
        addrs = tmp / "addrs.txt"
        addrs.write_text("".join(f"{x:x}\n" for x in funcs), encoding="utf-8")
        grep = ""   # git grep's definitions in src/: none, unless the functions are already there (--from-src)
        if any(st != "U" for _, _, st in funcs.values()):
            (tmp / "src" / "game" / "CFoo").mkdir(parents=True)
            for x in funcs:
                (tmp / "src" / "game" / "CFoo" / f"fn_{x:x}.cpp").write_text(f"void fn_{x:x}() {{}}\n",
                                                                           encoding="utf-8")
                grep += f"src/game/CFoo/fn_{x:x}.cpp:1:void fn_{x:x}() {{\n"

        class Index:
            def __init__(self, *a, **k):
                pass

            def search(_, addr, size, k):
                refs = [{"addr": 0x7100009000, "kind": "alike", "lined": 0.9, "named": True}] \
                    if addr == 0x7100000100 and k else []
                return refs, {"lined": self.LINED[addr], "ref": 0x7100009000}

        class Binary:
            def read(self, address, n):
                return b""

            def disasm(self, x, size, funcs):
                return "  (listing)", []

        unit = {"index": "7", "class_hint": "CFoo"}
        tu = mock.Mock(load_map=lambda: [unit], unit_starts=lambda u: [], find_unit=lambda u, x, s: unit,
                       source_folder=lambda u: "game/CFoo")
        # --drafts takes its functions from the folder's file names, in place of an --addrs list
        argv = ["prepare.py", *([] if pool else ["--drafts", str(drafts)] if drafts is not None
                                else ["--addrs", str(addrs)]), *argv]
        patches = [mock.patch.object(prepare, "OUT", out), mock.patch.object(prepare, "ROOT", tmp),
                   mock.patch.object(prepare, "live_queues", lambda root, base: dict(taken or {})),
                   mock.patch.object(prepare, "proved_addresses", lambda: frozenset(proved)),
                   mock.patch.object(prepare.context, "load_functions", lambda: dict(funcs)),
                   mock.patch.object(prepare, "current_diff", lambda f, x: ("", 50.0, "operations", False)),
                   mock.patch.object(prepare.context, "Binary", Binary),
                   mock.patch.object(prepare.context, "header_index", lambda: {}),
                   mock.patch.object(prepare.similar, "Index", Index),
                   mock.patch.object(prepare.similar, "definitions", lambda: {}),
                   mock.patch.object(prepare.similar, "render", lambda *a, **k: ["(references)"]),
                   mock.patch.object(prepare.vtables, "sibling_map", lambda v: {}),
                   mock.patch.object(prepare, "tu_map", tu),
                   mock.patch.object(prepare.subprocess, "run", lambda cmd, **k: mock.Mock(
                       stdout=dirty if "status" in cmd else grep, stderr="", returncode=0)),
                   mock.patch.object(prepare.sys, "argv", argv)]
        with contextlib.ExitStack() as stack, contextlib.redirect_stdout(io.StringIO()) as printed:
            for p in patches:
                stack.enter_context(p)
            prepare.main()
        queue = json.loads((out / "queue.json").read_text(encoding="utf-8"))
        cfg = json.loads((out / "config.json").read_text(encoding="utf-8"))
        refused = out / "refused.csv"
        return ([e["addr"] for e in queue], cfg, printed.getvalue(),
                refused.read_text(encoding="utf-8").splitlines() if refused.exists() else None)

    def test_the_default_line_keeps_out_and_lists_and_counts(self):
        queued, cfg, printed, refused = self.run_main()
        self.assertEqual(sorted(queued), ["7100000100", "7100000300"])
        self.assertEqual(cfg["admission"], {"lined": 0.35})
        self.assertEqual(refused, ["address,size,unit,lined,nearest_ref", "0x7100000200,200,7,0.2,0x7100009000"])
        self.assertIn("kept out by admission 1 (no reference match and lined under 0.35", printed)

    def test_a_higher_line_is_the_coordinator_s_and_is_recorded(self):
        queued, cfg, printed, _ = self.run_main("--admit-lined", "0.5")
        self.assertEqual(queued, ["7100000100"])
        self.assertEqual(cfg["admission"], {"lined": 0.5})
        self.assertIn("kept out by admission 2", printed)

    def test_a_lower_line_is_the_coordinator_s_too(self):
        queued, cfg, printed, _ = self.run_main("--admit-lined", "0.15")
        self.assertEqual(sorted(queued), ["7100000100", "7100000200", "7100000300"])
        self.assertEqual(cfg["admission"], {"lined": 0.15})
        self.assertNotIn("verifiers", cfg)   # no hashes recorded since 2026-12-15 (A58)

    def test_the_pool_is_ranked_by_similarity_and_cut_at_top(self):
        queued, cfg, printed, _ = self.run_main("--all", "--order", "nearest", "--top", "1", pool=True)
        self.assertEqual(queued, ["7100000300"])   # admitted, and the nearest of the admitted
        self.assertIn("past --top 1, left out 1", printed)

    def test_the_pool_takes_a_size_band(self):
        funcs = dict(self.FUNCS)
        funcs[0x7100000400] = (5000, "fn_7100000400", "U")
        self.LINED = {**self.LINED, 0x7100000400: 0.9}
        queued, *_ = self.run_main("--all", "--admit-all", funcs=funcs, pool=True)
        self.assertNotIn("7100000400", queued)   # over --max 2000
        queued, *_ = self.run_main("--all", "--admit-all", "--max", "0", "--min", "300", funcs=funcs, pool=True)
        self.assertEqual(queued, ["7100000400"])

    def test_a_function_another_live_run_queued_is_left_out(self):
        queued, _, printed, _ = self.run_main("--admit-all", taken={0x7100000300: "dread-wt-other"})
        self.assertEqual(sorted(queued), ["7100000100", "7100000200"])
        self.assertIn("0x7100000300 left out: the live run in dread-wt-other has it in its queue", printed)
        self.assertIn("in another live run's queue, left out 1", printed)

    def test_admit_all_turns_it_off(self):
        queued, cfg, printed, refused = self.run_main("--admit-all")
        self.assertEqual(len(queued), 3)
        self.assertEqual(cfg["admission"], {"lined": None, "off": "admit-all"})
        self.assertIsNone(refused)
        self.assertIn("; admission off", printed)

    def test_drafts_turn_it_off(self):
        d = Path(self.enterContext(tempfile.TemporaryDirectory()))
        for x in self.FUNCS:
            (d / f"fn_{x:x}.cpp").write_text("// a draft\n", encoding="utf-8")
        queued, cfg, printed, refused = self.run_main(drafts=d)
        self.assertEqual(len(queued), 3)
        self.assertEqual(cfg["admission"]["off"], "drafts")
        self.assertIsNone(refused)

    def test_from_src_turns_it_off(self):
        funcs = {x: (s, n, "M") for x, (s, n, _) in self.FUNCS.items()}   # in src/, not matching
        queued, cfg, printed, refused = self.run_main("--from-src", funcs=funcs)
        self.assertEqual(len(queued), 3)
        self.assertEqual(cfg["admission"]["off"], "from-src")
        self.assertIsNone(refused)
        self.assertNotIn("kept out by admission", printed)

    def test_from_src_takes_majors_and_minors_only_with_minors_and_never_a_proved_one(self):
        # The 2026-12-15 audit, section 2.11, unparked the M last mile only; a proved minor is the permuter's.
        funcs = {0x7100000100: (200, "fn_7100000100", "M"), 0x7100000200: (200, "fn_7100000200", "m"),
                 0x7100000300: (200, "fn_7100000300", "m")}
        queued, _, printed, _ = self.run_main("--from-src", funcs=funcs)
        self.assertEqual(queued, ["7100000100"])
        self.assertIn("0x7100000200 left out: status m: the minors' line is parked", printed)
        queued, _, printed, _ = self.run_main("--from-src", "--minors", funcs=funcs, proved={0x7100000300})
        self.assertEqual(sorted(queued), ["7100000100", "7100000200"])
        self.assertIn("prepare: 0x7100000300 left out: status m with a proved verdict: verified equivalent, its match "
                      "is the permuter's (tools/permute.py)", printed)

    def test_from_src_never_takes_a_function_in_a_generated_source(self):
        prepare = load("prepare")
        funcs = {0x7100000100: (200, "fn_7100000100", "M"), 0x7100000200: (200, "fn_7100000200", "M"),
                 0x7100000300: (200, "fn_7100000300", "U")}
        where = {0x7100000100: {"src/tables/boss_rush_7100000100.cpp"},
                 0x7100000200: {"src/game/a.cpp", "src/game/b.cpp"}, 0x7100000300: {"src/game/c.cpp"}}
        work, left = prepare.last_mile(set(funcs), funcs, where)
        self.assertEqual(work, [])
        self.assertEqual(left, [
            "prepare: 0x7100000100 left out: defined in a generated source (src/tables/boss_rush_7100000100.cpp), "
            "which is regenerated, never edited by hand",
            "prepare: 0x7100000200 left out: --from-src takes a function defined in exactly one src/ file (2 files)",
            "prepare: 0x7100000300 left out: --from-src takes a function of status M (status U)"])

    def test_minors_goes_with_from_src(self):
        with self.assertRaises(SystemExit) as stop:
            self.run_main("--minors")
        self.assertIn("--minors goes with --from-src", str(stop.exception.code))

    def test_from_src_refuses_a_target_with_uncommitted_changes(self):
        funcs = {x: (s, n, "M") for x, (s, n, _) in self.FUNCS.items()}
        with self.assertRaises(SystemExit) as stop:
            self.run_main("--from-src", funcs=funcs, dirty=" M src/game/CFoo/fn_7100000100.cpp\n")
        self.assertIn("uncommitted changes", str(stop.exception.code))
        self.assertIn("fn_7100000100.cpp", str(stop.exception.code))


if __name__ == "__main__":
    unittest.main()
