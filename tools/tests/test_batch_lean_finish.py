"""tools/batch/lean/finish.py (coord.py finish and body): steps 5 to 11 in order, a stop at the first that needs a
decision, a log per step, a resume at the stopped step, fail-closed reading of every tool's output, the tree's
fingerprint against stale passes, and the pull request body (no tools run, no game data)."""
import contextlib
import importlib.util
import io
import json
import subprocess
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


PASSING = {   # key -> (exit, output) of a run where every step passes; a callable gets the command
    "coord land": (0, "2 matching files staged; nothing is committed\n"),
    "coord file": (0, "3 drafts filed (T); 1 registers-only, listed in build/lean/registers.txt\n"),
    "git merge-base": (0, "abc123\n"),
    "git rev-parse": (0, "head1\n"),
    "drafts grade": (0, "drafts: 2 graded, 0 differ from their row\n"),
    "fakematch --unneeded-barriers": (0, "0 barriers: 0 not needed, 0 needed, 0 not tried\n"),
    "fakematch --unset": (0, "1 files: 0 reads of a variable that is not set, in 0 files; 0 marked as the "
                             "original's own; 0 files not compiled\n"),
    "decl_plan": (0, "plan: 0 symbols, 0 local copies, 0 headers\n"),
    "check": (0, "O  0x7100000100  100  a\n1 functions in src/: O 1\n"),
    "decl_check": (0, "decl_check: HEAD     10 files: 5 symbols declared\nPASS decl_check: vs origin/main\n"),
    "struct_check": (0, "struct_check: 3 names\nPASS struct_check: 0 names with more different definitions\n"),
    "name_check": (0, "name_check: 0 GOT cells\nname_check: 0 references under 0 names that check.py cannot\n"),
    "policy_check": (0, "policy: 4 files checked, 0 problems\n"),
    "port_sweep": (0, "files: 10 compiled 10, failed 0\n"),
    "unittest": (0, "....\n------\nRan 4 tests in 0.1s\n\nOK\n"),
}


class Base(unittest.TestCase):
    def setUp(self):
        tmp = tempfile.TemporaryDirectory()
        self.addCleanup(tmp.cleanup)
        self.root = Path(tmp.name).resolve()
        self.out = self.root / "build" / "lean"
        self.out.mkdir(parents=True)
        (self.out / "queue.json").write_text("[]", encoding="utf-8")
        (self.out / "registers.txt").write_text("", encoding="utf-8")
        (self.root / "data" / "functions").mkdir(parents=True)
        self.csv = ("address,size,name,name_source,subsystem,status\n0x7100000100,100,a,inferred,x,O\n"
                    "0x7100000200,300,b,inferred,x,U\n0x7100000300,50,c,library,x,L\n")
        (self.root / "data" / "functions" / "main_00.csv").write_text(self.csv, encoding="utf-8")
        self.calls = []
        self.answers = dict(PASSING)
        self.answers["git ls-tree"] = (0, "data/functions/main_00.csv\n")
        self.answers["git show"] = (0, self.csv)
        self.cost = {"known": False, "lines": ["usage line"]}

    def runner(self, cmd, root, timeout=None):
        self.calls.append(cmd)
        a = self.answers.get(key(cmd), (0, ""))
        return a(cmd) if callable(a) else a

    rows = ()

    def finish(self, start=None, stats=None, accept=None, back=True):
        c = finish.Context(self.root, "T", runner=self.runner, py="PY")
        with contextlib.redirect_stdout(io.StringIO()) as out, \
                mock.patch.object(finish, "cost_of", lambda c, q, cfg: self.cost), \
                mock.patch.object(finish, "run_drafts", lambda c: list(self.rows)):
            code = finish.finish(c, start, stats or (lambda q: {}), accept=accept, workers_back=back,
                                 stop_default=5.0)
        return code, out.getvalue()

    def keys(self):
        return [key(c) for c in self.calls]

    def tools(self):
        """The commands run that are not git (the fingerprint and the guard are git)."""
        return [k for k in self.keys() if not k.startswith("git ")]

    def state(self):
        return json.loads((self.out / "finish.json").read_text(encoding="utf-8"))

    def source(self, rel="src/game/CFoo.cpp"):
        (self.root / rel).parent.mkdir(parents=True, exist_ok=True)
        (self.root / rel).write_text("int x;\n", encoding="utf-8")
        self.answers["git ls-files"] = (0, rel + "\n")


class Order(Base):
    def test_every_step_runs_in_order_and_the_body_is_written(self):
        code, out = self.finish()
        self.assertEqual(code, 0, out)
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

    def test_steps_5_and_6_need_every_worker_back(self):
        code, out = self.finish(back=False)
        self.assertEqual(code, 1)
        self.assertIn("--all-workers-back", out)
        self.assertEqual(self.tools(), [])


class Stops(Base):
    def test_land_s_declaration_problems_stop_the_run_and_it_resumes_there(self):
        self.answers["coord land"] = (1, "SKIP 0x7100000300: already defined\nsrc/x.cpp: fn_7100000100 declared "
                                         "differently\ndeclfile: 1 problems\ndeclaration problems: fix them\n")
        code, out = self.finish()
        self.assertEqual(code, 2)
        self.assertEqual(self.tools(), ["coord land"])
        self.assertIn("STOPPED at step 5", out)
        self.assertIn("declared differently", out)
        self.assertIn("log: build/lean/finish/05_land.log", out)
        self.assertEqual(self.state()["next"], 5)
        self.answers["coord land"] = (0, "1 matching files staged\n")
        self.calls.clear()
        self.assertEqual(self.finish()[0], 0)
        self.assertEqual(self.tools()[0], "coord land")

    def test_a_draft_not_retired_stops_at_land(self):
        self.answers["coord land"] = (1, "2 matching files staged\ndraft not retired  drafts/x.cpp: other function\n")
        code, out = self.finish()
        self.assertEqual(code, 2)
        self.assertIn("not retired", out)

    def test_a_refused_land_shows_its_first_error_before_the_draft_lines(self):   # review scenario 10
        self.answers["coord land"] = (1, "verifier changed: tools/trymatch.py\ndraft not retired  x\n")
        code, out = self.finish()
        self.assertEqual(code, 2)
        self.assertIn("coord.py land failed (exit 1)", out)
        self.assertLess(out.index("verifier changed"), out.index("draft not retired"))

    def test_a_missing_match_stops_and_a_match_lost_is_listed(self):   # review scenario 2
        self.answers["coord land"] = (0, "MISSING src/game/X/X_l000100.cpp\nNOT A MATCH NOW (it will be filed as a "
                                         "draft): src/a.cpp ['score 98']\n1 matching files staged; nothing is committed\n")
        code, out = self.finish()
        self.assertEqual((code, self.state()["next"]), (2, 5))
        self.assertIn("MISSING src/game/X/X_l000100.cpp", out)
        self.answers["coord land"] = (0, "NOT A MATCH NOW (it will be filed as a draft): src/a.cpp ['score 98']\n"
                                         "1 matching files staged; nothing is committed\n")
        self.answers["coord file"] = (0, "IN SRC 0x7100000100: left in src/, not filed (failed); restore its "
                                         "committed text\n1 drafts filed (T); 0 registers-only, listed\n")
        code, out = self.finish()
        self.assertEqual(code, 0, out)
        self.assertIn("NOT A MATCH NOW", out)
        self.assertIn("IN SRC 0x7100000100", out)

    def test_land_without_its_summary_stops(self):
        self.answers["coord land"] = (0, "something else\n")
        self.assertEqual(self.finish()[0], 2)
        self.assertIn("no summary line", self.state()["steps"]["5"]["line"])

    def test_filing_failed_stops_at_file(self):
        self.answers["coord file"] = (1, "FILING FAILED 0x7100000100: the text does not compile\n")
        code, out = self.finish()
        self.assertEqual((code, self.state()["next"]), (2, 6))
        self.assertIn("FILING FAILED", out)

    def test_a_listed_form_stops_at_readability_and_only_accept_goes_on(self):
        self.source()
        self.answers["fakematch --list"] = (0, "src/game/CFoo.cpp:12  barrier             fn_7100000100\n")
        code, out = self.finish()
        self.assertEqual((code, self.state()["next"]), (2, 9))
        self.assertIn("src/game/CFoo.cpp:12", out)
        self.assertIn("--accept 9", out)
        self.assertNotIn("--from 10", out)
        self.calls.clear()
        code, _ = self.finish()           # resumes at 9, still stops
        self.assertEqual(code, 2)
        self.assertNotIn("coord land", self.keys())
        code, out = self.finish(start=10)   # skipping a step that did not pass: refused
        self.assertEqual(code, 1)
        self.assertIn("would skip step 9", out)
        self.calls.clear()
        code, out = self.finish(accept=9)   # judged fine as it is: recorded, then on
        self.assertEqual(code, 0, out)
        self.assertNotIn("fakematch --list", self.keys())
        self.assertIn("Step 9 (readability) stopped and the coordinator accepted",
                      (self.out / "pr_body.md").read_text(encoding="utf-8"))

    def test_accept_is_refused_on_a_changed_tree_and_on_other_steps(self):
        self.source()
        self.answers["fakematch --list"] = (0, "src/game/CFoo.cpp:12  barrier             fn_7100000100\n")
        self.finish()
        self.assertEqual(self.finish(accept=11)[0], 1)
        self.answers["git rev-parse"] = (0, "head2\n")
        code, out = self.finish(accept=9)
        self.assertEqual(code, 1)
        self.assertIn("did not stop at step 9", out)

    def test_an_unset_read_the_original_makes_is_no_stop(self):
        self.source()
        self.answers["fakematch --unset"] = (0, "src/game/CFoo.cpp:3  x  (unset in the original)\n1 files: 1 reads "
                                                "of a variable that is not set, in 1 files\n")
        self.assertEqual(self.finish()[0], 0)
        self.assertIn("--strict", self.calls[self.keys().index("fakematch --unset")])
        self.answers["fakematch --unset"] = (1, "src/game/CFoo.cpp:3  x\n1 files: 1 reads of a variable that is "
                                                "not set, in 1 files\n")
        self.assertEqual(self.finish(start=9)[0], 2)

    def test_fakematch_output_of_another_shape_stops(self):   # review scenario 5
        self.source()
        self.answers["fakematch --list"] = (0, "src\\game\\CFoo.cpp:12 barrier fn\n")
        code, out = self.finish()
        self.assertEqual((code, self.state()["next"]), (2, 9))
        self.assertIn("not read", out)

    def test_a_failing_git_command_in_the_run_s_sources_stops(self):
        self.answers["git merge-base"] = (128, "fatal: Not a valid object name origin/main\n")
        code, out = self.finish()
        self.assertEqual((code, self.state()["next"]), (2, 9))
        self.assertIn("fatal: Not a valid object name", out)

    def test_a_left_file_stops_at_declarations(self):
        def plan(cmd):
            d = self.root / "build" / "decl_plans"
            d.mkdir(parents=True, exist_ok=True)
            (d / "chunk_1.tsv").write_text("fn_7100000100\tinclude/x.h\tvoid fn();\n", encoding="utf-8")
            return 0, "plan: 1 symbols, 2 local copies, 1 headers\n"
        self.answers["decl_plan"] = plan
        self.answers["hub_migrate"] = (1, "  LEFT  src/game/CFoo.cpp  keeps its own declaration\n  1 rebuild round(s)\n")
        code, out = self.finish()
        self.assertEqual((code, self.state()["next"]), (2, 10))
        self.assertIn("--plan", self.calls[self.keys().index("hub_migrate")])
        self.assertIn("LEFT", out)
        self.answers["hub_migrate"] = (0, "  migrated  src/game/CFoo.cpp\n")   # no summary line
        code, out = self.finish()
        self.assertEqual(code, 2)
        self.assertIn("no summary line", out)

    def test_every_gate_runs_and_a_stop_names_each_failure_first(self):
        self.answers["check"] = (1, "O  0x7100000100\nW  0x7100000200  REGRESSION (was O)\n"
                                    "W  0x7100000300  REGRESSION (was O)\n1 functions in src/: O 1\n")
        self.answers["name_check"] = (1, "fn_x points to two addresses\nFAIL name_check: give each one meaning\n")
        code, out = self.finish()
        self.assertEqual((code, self.state()["next"]), (2, 11))
        for gate in ("decl_check", "struct_check", "name_check", "policy_check", "port_sweep", "unittest"):
            self.assertIn(gate, self.keys())
        lines = out.splitlines()
        at = next(i for i, x in enumerate(lines) if "log: build/lean/finish/11_gates.log" in x)
        self.assertIn("check: W  0x7100000200  REGRESSION", lines[at + 1])
        self.assertIn("name_check: exit 1", lines[at + 2])
        self.assertIn("--wait", self.calls[self.keys().index("check")])
        self.assertFalse((self.out / "pr_body.md").exists())

    def test_a_failing_port_sweep_or_a_busy_check_stops_the_gates(self):   # review scenarios 6 and 8
        self.answers["port_sweep"] = (1, "Traceback (most recent call last):\nboom\n")
        self.answers["check"] = (3, "check.py: build/check/2.1.0/check.lock held by pid 1; gave up\n")
        code, out = self.finish()
        self.assertEqual(code, 2)
        self.assertIn("port_sweep: exit 1", out)
        self.assertIn("gave up waiting", out)

    def test_a_gate_without_its_summary_fails(self):
        self.answers["check"] = (0, "garbage\n")
        self.answers["unittest"] = (0, "nothing\n")
        code, out = self.finish()
        self.assertEqual(code, 2)
        self.assertIn("check: no summary line", out)
        self.assertIn("tool tests: no `Ran N tests`", out)

    def test_a_failed_prune_fails_the_gates(self):
        self.answers["check"] = (0, "EQUIV-PRUNE  0x7100000100  matches now\n1 functions in src/: O 1\n")
        self.answers["equiv_test --prune"] = (1, "Traceback (most recent call last):\n")
        code, out = self.finish()
        self.assertEqual(code, 2)
        self.assertIn("equiv_test --prune: exit 1", out)

    def test_the_stop_shows_the_first_error_lines_and_counts_the_rest(self):
        self.answers["coord land"] = (1, "".join(f"fine {i}\n" for i in range(30)) + "error: here it starts\n"
                                      + "".join(f"after {i}\n" for i in range(30)))
        code, out = self.finish()
        self.assertIn("error: here it starts", out)
        self.assertNotIn("after 29", out)
        self.assertNotIn("fine 3", out)

    def test_more_than_ten_lines_says_how_many_more(self):
        self.source()
        self.answers["fakematch --list"] = (0, "".join(f"src/game/CFoo.cpp:{i}  barrier  fn\n" for i in range(25)))
        code, out = self.finish()
        self.assertIn("... 15 more in build/lean/finish/09_readability.log", out)

    def test_a_step_past_its_time_stops(self):
        def slow(cmd):
            raise subprocess.TimeoutExpired(cmd, 1)
        self.answers["coord file"] = slow
        code, out = self.finish()
        self.assertEqual((code, self.state()["next"]), (2, 6))
        self.assertIn("ran past its 60 minutes", out)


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

    def test_permute_output_without_its_summary_stops(self):   # review scenario 3
        (self.out / "registers.txt").write_text("drafts/a.cpp\n", encoding="utf-8")
        self.answers["permute"] = (0, "Traceback-like garbage the tool never printed before\n")
        code, out = self.finish()
        self.assertEqual((code, self.state()["next"]), (2, 7))
        self.assertNotIn("drafts grade", self.keys())

    def test_promote_moves_the_run_s_drafts_and_proves_only_the_non_matching_ones(self):
        self.rows = [{"address": "0x7100000100", "file": "drafts/game/A.cpp", "difference": "match"},
                     {"address": "0x7100000200", "file": "drafts/game/B.cpp", "difference": "registers or order"}]
        self.answers["drafts promote"] = (0, "moved  0x7100000100  src/game/A.cpp\nmoved  0x7100000200  src/game/B.cpp\n"
                                             "drafts: 2 moved to src/, 0 held (on their declarations),0 not ready\n")
        self.answers["equiv_test"] = (0, "proved        0x7100000200  src/game/B.cpp  walk: renaming\n"
                                         "equiv_test: 1 proved (40 bytes; walk 1, symbolic 0)\n")
        self.assertEqual(self.finish()[0], 0)
        ks = self.keys()
        self.assertEqual(self.calls[ks.index("drafts promote")][-3:], ["drafts/game/A.cpp", "drafts/game/B.cpp",
                                                                      "--write"])
        self.assertEqual(self.calls[ks.index("equiv_test")][-2:], ["src/game/B.cpp", "--write"])
        self.assertEqual(self.state()["steps"]["8"]["facts"]["moved_proved"], 1)

    def test_a_moved_file_without_a_proof_stops_with_the_way_back(self):   # review scenario 4
        self.rows = [{"address": "0x7100000200", "file": "drafts/b.cpp", "difference": "registers or order"}]
        self.answers["drafts promote"] = (0, "moved  0x7100000200  src/game/b.cpp\ndrafts: 1 moved to src/, 0 held,"
                                             "0 not ready\n")
        self.answers["equiv_test"] = (0, "inconclusive  0x7100000200  src/game/b.cpp  stopped at a limit\n"
                                         "equiv_test: 0 proved, 1 cannot be judged\n")
        code, out = self.finish()
        self.assertEqual((code, self.state()["next"]), (2, 8))
        self.assertIn("add <file> <addr> --from T --remove", out)
        self.assertIn("src/game/b.cpp  0x7100000200  (inconclusive)", out)

    def test_promote_output_that_does_not_add_up_stops_before_equiv_test(self):   # review scenario 4b
        self.rows = [{"address": "0x7100000200", "file": "drafts/b.cpp", "difference": "registers or order"}]
        self.answers["drafts promote"] = (0, "moved 7100000200 src/game/b.cpp\n")
        self.assertEqual(self.finish()[0], 2)
        self.assertNotIn("equiv_test", self.keys())
        self.answers["drafts promote"] = (0, "moved 7100000200 src/game/b.cpp\ndrafts: 1 moved to src/, 0 held,0 not "
                                             "ready\n")
        code, out = self.finish()
        self.assertEqual(code, 2)
        self.assertIn("says 1 moved but 0", out)
        self.assertNotIn("equiv_test", self.keys())

    def test_a_held_draft_is_reported_not_stopped_on(self):
        self.rows = [{"address": "0x7100000100", "file": "drafts/game/A.cpp", "difference": "match"}]
        self.answers["drafts promote"] = (0, "held   0x7100000100  drafts/game/A.cpp\n       1 declaration problem\n"
                                             "drafts: 0 moved to src/, 1 held (on their declarations),0 not ready\n")
        self.assertEqual(self.finish()[0], 0)
        self.assertNotIn("equiv_test", self.keys())
        self.assertEqual(self.state()["steps"]["8"]["facts"]["held"], 1)

    def last_mile(self, status="failed"):
        (self.out / "queue.json").write_text(json.dumps([
            {"addr": "7100000100", "in_src": True, "file": "src/game/A.cpp", "status": status, "attempts": []},
            {"addr": "7100000200", "in_src": True, "file": "src/game/B.cpp", "status": "failed", "attempts": [],
             "landed_by": "other"}]), encoding="utf-8")

    def test_the_last_mile_puts_back_only_this_run_s_targets(self):
        self.last_mile()
        self.assertEqual(self.finish()[0], 0)
        self.assertIn(["git", "checkout", "--", "src/game/A.cpp"], self.calls)
        self.assertNotIn(["git", "checkout", "--", "src/"], self.calls)
        self.calls.clear()
        self.finish(start=5)   # a second pass of step 5: nothing restored again
        self.assertNotIn("git checkout", self.keys())

    def test_the_last_mile_refuses_when_other_sources_are_changed(self):
        self.last_mile()
        self.answers["git diff"] = lambda cmd: (0, "src/game/A.cpp\nsrc/game/Other.cpp\n" if "--name-only" in cmd
                                                and "src/" in cmd and "--diff-filter=AM" not in cmd else "")
        code, out = self.finish()
        self.assertEqual((code, self.state()["next"]), (2, 5))
        self.assertIn("src/game/Other.cpp", out)
        self.assertNotIn("git checkout", self.keys())

    def test_the_last_mile_is_never_restored_after_step_9_ran(self):
        self.last_mile()
        state = {"tag": "T", "steps": {}, "passed": [], "ever": [5, 6, 7, 8, 9]}
        (self.out / "finish.json").write_text(json.dumps(state), encoding="utf-8")
        code, out = self.finish()
        self.assertEqual(code, 0, out)
        self.assertNotIn("git checkout", self.keys())
        self.assertIn("not restored", out)

    def test_equiv_prune_lines_are_pruned_and_checked_again(self):
        self.answers["check"] = (0, "EQUIV-PRUNE  0x7100000100  matches now\n1 functions in src/: O 1\n")
        self.answers["equiv_test --prune"] = (0, "equiv_test --prune: 1 of 9 rows taken out\n")
        self.assertEqual(self.finish()[0], 0)
        ks = self.keys()
        self.assertEqual(ks.count("check"), 2)
        self.assertLess(ks.index("equiv_test --prune"), len(ks) - 1 - ks[::-1].index("check"))


class Fingerprint(Base):
    def test_a_rerun_on_an_unchanged_tree_writes_the_body_only(self):   # review scenario 1
        self.assertEqual(self.finish()[0], 0)
        (self.out / "pr_body.md").unlink()
        self.calls.clear()
        code, out = self.finish()
        self.assertEqual(code, 0, out)
        self.assertEqual(self.tools(), [])
        self.assertTrue((self.out / "pr_body.md").exists())

    def test_a_changed_tree_runs_the_gates_again(self):
        self.assertEqual(self.finish()[0], 0)
        self.calls.clear()
        self.answers["git status"] = lambda cmd: (0, "" if "tools/batch/lean/finish.py" in cmd else " M data/names.csv\n")
        code, out = self.finish()
        self.assertEqual(code, 0, out)
        self.assertIn("steps 11 to 11 run again", out)
        self.assertEqual(self.tools()[0], "check")
        self.assertNotIn("fakematch --unneeded-barriers", self.tools())

    def test_changed_sources_run_from_readability(self):
        self.assertEqual(self.finish()[0], 0)
        self.calls.clear()
        self.answers["git diff"] = lambda cmd: (0, "+int y;\n" if "HEAD" in cmd else "")
        code, out = self.finish()
        self.assertEqual(code, 0, out)
        self.assertIn("steps 9 to 11 run again", out)
        self.assertNotIn("coord land", self.tools())
        self.assertIn("decl_plan", self.tools())

    def test_from_cannot_skip_a_step_that_did_not_pass(self):   # review scenario 9
        self.calls.clear()
        code, out = self.finish(start=12)
        self.assertEqual(code, 1)
        self.assertIn("would skip step 5", out)
        self.assertEqual(self.tools(), [])
        self.assertFalse((self.out / "pr_body.md").exists())

    def test_a_stop_at_the_gates_offers_no_way_past(self):
        self.answers["check"] = (1, "W  0x7100000200  REGRESSION (was O)\n1 functions in src/: O 1\n")
        code, out = self.finish()
        self.assertEqual(code, 2)
        self.assertNotIn("--from 12", out)
        self.assertNotIn("--accept", out.split("STOPPED")[1])
        self.assertEqual(self.finish(start=12)[0], 1)


class Guards(Base):
    def test_a_second_finish_is_refused_while_the_lock_is_held(self):
        (self.out / "finish.lock").write_text("pid 1 since then\n", encoding="utf-8")
        code, out = self.finish()
        self.assertEqual(code, 1)
        self.assertIn("pid 1", out)
        self.assertIn("stale lock", out)
        self.assertEqual(self.tools(), [])

    def test_the_lock_is_released_after_a_run(self):
        self.finish()
        self.assertFalse((self.out / "finish.lock").exists())

    def test_an_uncommitted_edit_of_finish_or_coord_is_refused(self):
        self.answers["git status"] = lambda cmd: (0, " M tools/batch/lean/finish.py\n" if "tools/batch/lean/finish.py"
                                                  in cmd else "")
        code, out = self.finish()
        self.assertEqual(code, 1)
        self.assertIn("differ from HEAD", out)
        self.assertEqual(self.tools(), [])

    def test_the_body_is_not_written_when_git_fails_on_the_base(self):
        self.answers["git ls-tree"] = (128, "fatal: bad ref\n")
        code, out = self.finish()
        self.assertNotEqual(code, 0)
        self.assertIn("fatal: bad ref", out)
        self.assertFalse((self.out / "pr_body.md").exists())


class Lines(unittest.TestCase):
    def test_what_fails_the_check_gate(self):
        p = finish.check_problems
        ok = "1 functions in src/: O 1\n"
        self.assertEqual(p(0, "RELOC  0x71  a -> original b  +0  own  src/reflection/x.cpp\n" + ok), [])
        self.assertEqual(len(p(0, "RELOC  0x71  a -> original b  +0  own  src/game/x.cpp\n" + ok)), 1)
        self.assertEqual(p(0, "EQUIV-TESTED  0x71  why\nEQUIV-UNJUDGED  0x72\n" + ok), [])
        self.assertEqual(len(p(0, "EQUIV  0x71  stale\nREFS  0x72  a: b\nDUPLICATE  0x73  a b\n" + ok)), 3)
        self.assertEqual(p(1, "boom\n" + ok)[0], "exit 1")
        self.assertIn("no summary line", p(0, "boom\n")[0])

    def test_the_first_error_lines_start_at_the_first_marker(self):
        text = "a\nb\nerror: c\nd\n"
        self.assertEqual(finish.first_error(text, 2), ["error: c", "d"])
        self.assertEqual(finish.first_error("a\nb\nc\n", 2), ["b", "c"])

    def test_the_run_s_sources_are_new_or_changed_and_hand_written(self):
        with tempfile.TemporaryDirectory() as tmp:
            root = Path(tmp)
            for p in ("src/game/A.cpp", "src/game/B.cpp", "src/reflection/R.cpp"):
                (root / p).parent.mkdir(parents=True, exist_ok=True)
                (root / p).write_text("", encoding="utf-8")
            answers = {"merge-base": "abc\n", "diff": "src/game/A.cpp\nsrc/reflection/R.cpp\nsrc/gone.cpp\n",
                       "ls-files": "src/game/B.cpp\n"}
            calls = []

            def runner(cmd, root, timeout=None):
                calls.append(cmd)
                return 0, answers[cmd[1]]
            c = finish.Context(root, "T", base="origin/main", runner=runner)
            self.assertEqual(finish.run_sources(c, finish.Step(c, 9)), ["src/game/A.cpp", "src/game/B.cpp"])
            self.assertIn("abc", calls[1])   # against the merge base, so main's own changes are not the run's

    def test_the_stop_line_in_the_body(self):
        f = finish.stop_line_lines
        self.assertIn("cost not known", f({}, {"known": False}, 5.0)[0])
        self.assertIn("$5.00 per matched KB (coord.py's default)", f({}, {"known": False}, 5.0)[0])
        line = f({"stop_usd_per_kb": 4}, {"known": True, "usd_per_kb": 6.5, "usd": 10}, 5.0)[0]
        self.assertIn("$6.50 per matched KB", line)
        self.assertIn("past the stop line: yes", line)
        self.assertIn("past the stop line: no", f({"stop_usd_per_kb": 4}, {"known": True, "usd_per_kb": 3.0}, 5.0)[0])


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
        self.cost = {"known": True, "usd_per_kb": 2.0, "usd": 1.0, "lines": ["usage line"]}
        code, _ = self.finish(stats=coord.stats_data)
        self.assertEqual(code, 0)
        body = (self.out / "pr_body.md").read_text(encoding="utf-8")
        self.assertIn("Lean run `T`: 2 functions queued (model sonnet, budget 3); 1 matched (0.5 KB)", body)
        self.assertIn("- Matched: 0x7100000100.", body)
        self.assertIn('{"2": 1}', body)
        self.assertIn("  - usage line", body)
        self.assertIn("Stop line: $5.00 per matched KB (coord.py's default); this run's figure: $2.00", body)
        self.assertIn("ended past the stop line: no", body)
        self.assertIn("RECOVERED 0x7100000200", body)
        self.assertIn("REQUEUED 0x7100000200", body)
        self.assertIn("every match came by attempt 2 of 3: try `prepare.py --budget 2`", body)
        self.assertIn("- [ ] No game data.", body)
        self.assertNotIn("<!--", body)
        self.assertIn("on this branch", body)

    def test_the_body_command_refuses_before_a_pass(self):
        c = finish.Context(self.root, "T", runner=self.runner, py="PY")
        with self.assertRaises(finish.Stop):
            finish.write_body(c, None, None)

    def test_the_o_count_is_progress_s_matching_line(self):
        rows = [{"status": "O", "size": "100"}, {"status": "U", "size": "300"}, {"status": "L", "size": "50"}]
        self.assertEqual(finish.o_count(rows), (1, 25.0))

    def test_the_recommendation_reads_the_attempt_each_match_came_on(self):
        r = finish.recommendation
        self.assertIn("keep the budget", r({"budget": 3}, {"matched_on_attempt": {"1": 4, "3": 1}}))
        self.assertIn("--budget 1", r({"budget": 3}, {"matched_on_attempt": {"1": 4}}))
        self.assertIn("nothing matched", r({"budget": 3}, {}))


class Runner(unittest.TestCase):
    def test_a_real_command_s_output_and_its_timeout(self):
        import sys
        code, text = finish.run([sys.executable, "-c", "import sys; print('out'); print('err', file=sys.stderr)"],
                                Path.cwd(), timeout=60)
        self.assertEqual(code, 0)
        self.assertIn("out", text)
        self.assertIn("[stderr]\nerr", text)
        with self.assertRaises(subprocess.TimeoutExpired):
            finish.run([sys.executable, "-c", "import time; time.sleep(30)"], Path.cwd(), timeout=1)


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
