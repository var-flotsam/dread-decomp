"""tools/batch/lean/finish.py (coord.py finish and body): steps 5 to 11 in order, a stop at the first that needs a
decision, a log per step, a resume at the stopped step, and the pull request body (no tools run, no game data)."""
import contextlib
import importlib.util
import io
import json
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


finish = load("finish")
coord = load("coord")


def key(cmd):
    """A fake command's name: `git <sub>`, `unittest`, `coord land`, `drafts promote`, `fakematch --list`, ..."""
    if cmd[0] == "git":
        return f"git {cmd[1]}"
    if "-m" in cmd and "unittest" in cmd:
        return "unittest"
    name = Path(cmd[1]).stem
    if name == "coord":
        return f"coord {cmd[2]}"
    if name == "drafts":
        return f"drafts {cmd[4]}"
    if name == "fakematch":
        return f"fakematch {cmd[2]}"
    if name == "equiv_test" and "--prune" in cmd:
        return "equiv_test --prune"
    return name


class Base(unittest.TestCase):
    def setUp(self):
        tmp = tempfile.TemporaryDirectory()
        self.addCleanup(tmp.cleanup)
        self.root = Path(tmp.name).resolve()
        self.out = self.root / "build" / "lean"
        self.out.mkdir(parents=True)
        (self.out / "queue.json").write_text("[]", encoding="utf-8")
        (self.root / "data" / "functions").mkdir(parents=True)
        (self.root / "data" / "functions" / "main_00.csv").write_text(
            "address,size,name,name_source,subsystem,status\n0x7100000100,100,a,inferred,x,O\n"
            "0x7100000200,300,b,inferred,x,U\n0x7100000300,50,c,library,x,L\n", encoding="utf-8")
        self.calls = []
        self.answers = {   # key -> (exit, output); a callable gets the command
            "coord land": (0, "2 matching files staged; nothing is committed\n"),
            "coord file": (0, "3 drafts filed (T); 1 registers-only, listed in build/lean/registers.txt\n"),
            "git merge-base": (0, "abc123\n"),
            "git diff": (0, ""),
            "git ls-files": (0, ""),
            "decl_plan": (0, "plan: 0 symbols, 0 local copies, 0 headers\n"),
            "check": (0, "O  0x7100000100  100  a\n"),
            "decl_check": (0, "decl_check: HEAD     10 files: 5 symbols declared\nPASS\n"),
            "unittest": (0, "OK\n"),
            "port_sweep": (0, "sweep: 10 files, 0 errors\n"),
        }

    def runner(self, cmd, root):
        self.calls.append(cmd)
        a = self.answers.get(key(cmd), (0, ""))
        return a(cmd) if callable(a) else a

    def finish(self, start=None, stats=None):
        c = finish.Context(self.root, "T", runner=self.runner, py="PY")
        with contextlib.redirect_stdout(io.StringIO()) as out, \
                mock.patch.object(finish, "usage_lines", lambda c, q, cfg: ["usage line"]), \
                mock.patch.object(finish, "run_drafts", lambda c: list(self.rows)):
            code = finish.finish(c, start, stats or (lambda q: {}))
        return code, out.getvalue()

    rows = ()

    def keys(self):
        return [key(c) for c in self.calls]

    def state(self):
        return json.loads((self.out / "finish.json").read_text(encoding="utf-8"))


class Order(Base):
    def test_every_step_runs_in_order_and_the_body_is_written(self):
        code, out = self.finish()
        self.assertEqual(code, 0)
        ks = self.keys()
        self.assertLess(ks.index("coord land"), ks.index("coord file"))
        self.assertLess(ks.index("coord file"), ks.index("decl_plan"))
        self.assertLess(ks.index("decl_plan"), ks.index("check"))
        self.assertIn("--ended", self.calls[ks.index("coord land")])
        self.assertEqual(self.state()["next"], 12)
        for n in finish.STEPS:
            self.assertTrue(finish.log_path(finish.Context(self.root, "T"), n).exists())
        body = (self.out / "pr_body.md").read_text(encoding="utf-8")
        for heading in ("## What this changes", "## Progress"):
            self.assertIn(heading, body)
        self.assertLessEqual(len(out.splitlines()), 20)

    def test_the_full_output_goes_to_the_log_not_the_terminal(self):
        self.answers["coord land"] = (0, "\n".join(f"line {i}" for i in range(200)) + "\n2 matching files staged\n")
        code, out = self.finish()
        self.assertNotIn("line 150", out)
        log = (self.out / "finish" / "05_land.log").read_text(encoding="utf-8")
        self.assertIn("line 150", log)
        self.assertIn("$ PY ", log)


class Stops(Base):
    def test_land_s_declaration_problems_stop_the_run_and_it_resumes_there(self):
        self.answers["coord land"] = (1, "declfile: fn_7100000100 declared differently\ndeclaration problems: fix\n")
        code, out = self.finish()
        self.assertEqual(code, 2)
        self.assertEqual(self.keys(), ["coord land"])
        self.assertIn("STOPPED at step 5", out)
        self.assertIn("declared differently", out)
        self.assertEqual(self.state()["next"], 5)
        self.answers["coord land"] = (0, "1 matching files staged\n")
        self.calls.clear()
        self.assertEqual(self.finish()[0], 0)
        self.assertEqual(self.keys()[0], "coord land")

    def test_a_draft_not_retired_stops_at_land(self):
        self.answers["coord land"] = (1, "2 matching files staged\ndraft not retired  drafts/x.cpp: other function\n")
        code, out = self.finish()
        self.assertEqual(code, 2)
        self.assertIn("not retired", out)

    def test_filing_failed_stops_at_file(self):
        self.answers["coord file"] = (1, "FILING FAILED 0x7100000100: the text does not compile\n")
        code, out = self.finish()
        self.assertEqual((code, self.state()["next"]), (2, 6))
        self.assertIn("FILING FAILED", out)

    def test_a_listed_form_stops_at_readability_and_from_goes_on(self):
        (self.root / "src" / "game").mkdir(parents=True)
        (self.root / "src" / "game" / "CFoo.cpp").write_text("int x;\n", encoding="utf-8")
        self.answers["git ls-files"] = (0, "src/game/CFoo.cpp\n")
        self.answers["fakematch --list"] = (0, "src/game/CFoo.cpp:12  barrier             fn_7100000100\n")
        code, out = self.finish()
        self.assertEqual((code, self.state()["next"]), (2, 9))
        self.assertIn("src/game/CFoo.cpp:12", out)
        self.assertIn("--from 10", out)
        self.calls.clear()
        code, _ = self.finish()           # resumes at 9, still stops
        self.assertEqual(code, 2)
        self.assertNotIn("coord land", self.keys())
        self.calls.clear()
        code, _ = self.finish(start=10)   # judged fine: go on
        self.assertEqual(code, 0)
        self.assertNotIn("fakematch --list", self.keys())

    def test_an_unset_read_the_original_makes_is_no_stop(self):
        (self.root / "src" / "game").mkdir(parents=True)
        (self.root / "src" / "game" / "CFoo.cpp").write_text("int x;\n", encoding="utf-8")
        self.answers["git ls-files"] = (0, "src/game/CFoo.cpp\n")
        self.answers["fakematch --unset"] = (0, "src/game/CFoo.cpp:3  x  (unset in the original)\n1 files: 1 reads\n")
        self.assertEqual(self.finish()[0], 0)
        self.answers["fakematch --unset"] = (0, "src/game/CFoo.cpp:3  x\n1 files: 1 reads\n")
        self.assertEqual(self.finish(start=9)[0], 2)

    def test_a_left_file_stops_at_declarations(self):
        def plan(cmd):
            d = self.root / "build" / "decl_plans"
            d.mkdir(parents=True, exist_ok=True)
            (d / "chunk_1.tsv").write_text("fn_7100000100\tinclude/x.h\tvoid fn();\n", encoding="utf-8")
            return 0, "plan: 1 symbols, 2 local copies, 1 headers\n"
        self.answers["decl_plan"] = plan
        self.answers["hub_migrate"] = (0, "  LEFT  src/game/CFoo.cpp  keeps its own declaration\n")
        code, out = self.finish()
        self.assertEqual((code, self.state()["next"]), (2, 10))
        self.assertIn("--plan", self.calls[self.keys().index("hub_migrate")])
        self.assertIn("LEFT", out)

    def test_every_gate_runs_and_a_stop_lists_each_failure(self):
        self.answers["check"] = (1, "O  0x7100000100\nW  0x7100000200  REGRESSION (was O)\n")
        self.answers["name_check"] = (1, "fn_x points to two addresses\n")
        code, out = self.finish()
        self.assertEqual((code, self.state()["next"]), (2, 11))
        for gate in ("decl_check", "struct_check", "name_check", "policy_check", "port_sweep", "unittest"):
            self.assertIn(gate, self.keys())
        self.assertIn("check: W  0x7100000200  REGRESSION (was O)", out)
        self.assertIn("name_check: exit 1", out)
        self.assertFalse((self.out / "pr_body.md").exists())


class Steps(Base):
    def test_the_permuter_runs_only_on_registers_only_drafts(self):
        self.finish()
        self.assertNotIn("permute", self.keys())
        (self.out / "registers.txt").write_text("drafts/game/A.cpp\ndrafts/game/B.cpp\n", encoding="utf-8")
        self.answers["permute"] = (0, "permute: 2 functions tried, 1 matched, 1 closer but not matched\n")
        self.calls.clear()
        self.finish(start=7)
        ks = self.keys()
        self.assertEqual(self.calls[ks.index("permute")][-3:], ["drafts/game/A.cpp", "drafts/game/B.cpp", "--write"])
        self.assertLess(ks.index("permute"), ks.index("drafts grade"))
        self.assertEqual(self.calls[ks.index("drafts grade")][-3:], ["--from", "T", "--write"])
        self.assertEqual(self.state()["steps"]["7"]["facts"]["matched"], 1)

    def test_promote_moves_the_run_s_drafts_and_proves_only_the_non_matching_ones(self):
        self.rows = [{"address": "0x7100000100", "file": "drafts/game/A.cpp", "difference": "match"},
                     {"address": "0x7100000200", "file": "drafts/game/B.cpp", "difference": "registers or order"}]
        self.answers["drafts promote"] = (0, "moved  0x7100000100  src/game/A.cpp\nmoved  0x7100000200  src/game/B.cpp\n"
                                             "drafts: 2 moved to src/, 0 held\n")
        self.assertEqual(self.finish()[0], 0)
        ks = self.keys()
        self.assertEqual(self.calls[ks.index("drafts promote")][-3:], ["drafts/game/A.cpp", "drafts/game/B.cpp",
                                                                      "--write"])
        self.assertEqual(self.calls[ks.index("equiv_test")][-2:], ["src/game/B.cpp", "--write"])

    def test_a_held_draft_is_reported_not_stopped_on(self):
        self.rows = [{"address": "0x7100000100", "file": "drafts/game/A.cpp", "difference": "match"}]
        self.answers["drafts promote"] = (0, "held   0x7100000100  drafts/game/A.cpp\n       1 declaration problem\n")
        self.assertEqual(self.finish()[0], 0)
        self.assertNotIn("equiv_test", self.keys())
        self.assertEqual(self.state()["steps"]["8"]["facts"]["held"], 1)

    def test_the_last_mile_puts_the_committed_text_back_after_land(self):
        (self.out / "queue.json").write_text(json.dumps([{"addr": "7100000100", "in_src": True, "attempts": []}]),
                                             encoding="utf-8")
        self.finish()
        ks = self.keys()
        self.assertEqual(ks[:2], ["coord land", "git checkout"])
        self.assertEqual(self.calls[1], ["git", "checkout", "--", "src/"])

    def test_equiv_prune_lines_are_pruned_and_checked_again(self):
        self.answers["check"] = (0, "EQUIV-PRUNE  0x7100000100  matches now\n")
        self.assertEqual(self.finish()[0], 0)
        ks = self.keys()
        self.assertEqual(ks.count("check"), 2)
        self.assertLess(ks.index("equiv_test --prune"), len(ks) - 1 - ks[::-1].index("check"))


class Lines(unittest.TestCase):
    def test_what_fails_the_check_gate(self):
        p = finish.check_problems
        self.assertEqual(p(0, "RELOC  0x71  a -> original b  +0  own  src/reflection/x.cpp\n"), [])
        self.assertEqual(len(p(0, "RELOC  0x71  a -> original b  +0  own  src/game/x.cpp\n")), 1)
        self.assertEqual(p(0, "EQUIV-TESTED  0x71  why\nEQUIV-UNJUDGED  0x72\n"), [])
        self.assertEqual(len(p(0, "EQUIV  0x71  stale\nREFS  0x72  a: b\nDUPLICATE  0x73  a b\n")), 3)
        self.assertEqual(p(1, "boom\n")[0], "exit 1")

    def test_the_run_s_sources_are_new_or_changed_and_hand_written(self):
        with tempfile.TemporaryDirectory() as tmp:
            root = Path(tmp)
            for p in ("src/game/A.cpp", "src/game/B.cpp", "src/reflection/R.cpp"):
                (root / p).parent.mkdir(parents=True, exist_ok=True)
                (root / p).write_text("", encoding="utf-8")
            answers = {"merge-base": "abc\n", "diff": "src/game/A.cpp\nsrc/reflection/R.cpp\nsrc/gone.cpp\n",
                       "ls-files": "src/game/B.cpp\n"}
            calls = []

            def runner(cmd, root):
                calls.append(cmd)
                return 0, answers[cmd[1]]
            c = finish.Context(root, "T", base="origin/main", runner=runner)
            self.assertEqual(finish.run_sources(c), ["src/game/A.cpp", "src/game/B.cpp"])
            self.assertIn("abc", calls[1])   # against the merge base, so main's own changes are not the run's


class Body(Base):
    def test_the_body_has_the_figures_and_the_template_s_checklist(self):
        (self.root / ".github").mkdir()
        (self.root / ".github" / "pull_request_template.md").write_text(
            "## What this changes\n\n<!-- -->\n\n## Checklist\n\n- [ ] No game data.\n", encoding="utf-8")
        (self.out / "config.json").write_text(json.dumps({"model": "sonnet", "budget": 3}), encoding="utf-8")
        q = [{"addr": "7100000100", "size": 512, "status": "matched", "tier": "small", "prior": None,
              "attempts": [{"model": "sonnet", "outcome": "match", "graded": [50, 100], "matched_on": 2}]},
             {"addr": "7100000200", "size": 300, "status": "failed", "tier": "small", "prior": None, "requeues": 1,
              "attempts": [{"model": "sonnet", "outcome": "differs", "best": 40, "recovered": True}]}]
        (self.out / "queue.json").write_text(json.dumps(q), encoding="utf-8")
        code, _ = self.finish(stats=coord.stats_data)
        self.assertEqual(code, 0)
        body = (self.out / "pr_body.md").read_text(encoding="utf-8")
        self.assertIn("Lean run `T`: 2 functions queued (model sonnet, budget 3); 1 matched (0.5 KB)", body)
        self.assertIn("- Matched: 0x7100000100.", body)
        self.assertIn('{"2": 1}', body)
        self.assertIn("  - usage line", body)
        self.assertIn("RECOVERED 0x7100000200", body)
        self.assertIn("REQUEUED 0x7100000200", body)
        self.assertIn("every match came by attempt 2 of 3: try `prepare.py --budget 2`", body)
        self.assertIn("- [ ] No game data.", body)
        self.assertNotIn("<!--", body)
        self.assertIn("on this branch", body)

    def test_the_o_count_is_progress_s_matching_line(self):
        rows = [{"status": "O", "size": "100"}, {"status": "U", "size": "300"}, {"status": "L", "size": "50"}]
        self.assertEqual(finish.o_count(rows), (1, 25.0))

    def test_the_recommendation_reads_the_attempt_each_match_came_on(self):
        r = finish.recommendation
        self.assertIn("keep the budget", r({"budget": 3}, {"matched_on_attempt": {"1": 4, "3": 1}}))
        self.assertIn("--budget 1", r({"budget": 3}, {"matched_on_attempt": {"1": 4}}))
        self.assertIn("nothing matched", r({"budget": 3}, {}))


class Coord(unittest.TestCase):
    def test_stats_prints_what_stats_data_returns(self):
        q = [{"addr": "7100000100", "size": 512, "status": "matched", "tier": "small", "prior": None,
              "attempts": [{"model": "sonnet", "outcome": "match", "graded": [100], "matched_on": 1}]}]
        with contextlib.redirect_stdout(io.StringIO()) as out:
            coord.stats(q)
        self.assertEqual(json.loads(out.getvalue()), json.loads(json.dumps(coord.stats_data(q))))
        self.assertEqual(coord.stats_data(q)["status"], {"matched": 1})


if __name__ == "__main__":
    unittest.main()
