"""tools/verify.py: output parsing and the gate's decisions, with every child tool replaced by
canned output (no game data, no toolchain, nothing run).

ROOT is patched to a temporary folder, so the baseline under build/verify/ of the checkout is
untouched.
"""

import contextlib
import dataclasses
import io
import json
import os
import tempfile
import time
import types
import unittest
from pathlib import Path
from unittest import mock

from tools.tests import _path  # noqa: F401
import verify
from dread import runlock

DECL = {"declared": 5, "files": 3, "multi_file": 1, "extra_files": 1, "conflicting": 0,
        "extra_signatures": 0, "header_redeclared": 0}


def status(*addrs, code="O"):
    return [f"{code}  {a}  fn_{a[2:]}" for a in addrs]


class Parsing(unittest.TestCase):
    def test_short(self):
        self.assertEqual(verify.short("abc", 10), "abc")
        self.assertEqual(verify.short("x" * 20, 10), "xxxxxxx...")
        self.assertEqual(len(verify.short("y" * 200)), 100)

    def test_status_line(self):
        m = verify.STATUS_LINE.match("m  0x7100000100  CFoo::Bar")
        self.assertEqual(m.groups(), ("m", "0x7100000100"))
        self.assertIsNone(verify.STATUS_LINE.match("U  0x7100000100  x"))
        self.assertIsNone(verify.STATUS_LINE.match("O 0x7100000100 x"))

    def test_summary_and_progress_lines(self):
        self.assertEqual(verify.SUMMARY_LINE.match("12 functions in src/: O 10, m 2").group(1), "O 10, m 2")
        m = verify.PROGRESS_LINE.match("matching (O): 1234 functions, 5.67% of code (whole binary)")
        self.assertEqual(m.groups(), ("1234", "5.67"))

    def test_generators_in_documented_order(self):
        self.assertEqual(verify.GENERATORS[0], "gen_class_getters")
        self.assertEqual(verify.GENERATORS[-1], "gen_lift")
        # gen_reflection reads the headers gen_classes writes
        self.assertLess(verify.GENERATORS.index("gen_classes"), verify.GENERATORS.index("gen_reflection"))
        # gen_classes reads the members gen_fields writes
        self.assertLess(verify.GENERATORS.index("gen_fields"), verify.GENERATORS.index("gen_classes"))

    def test_check_parses_output(self):
        lines = [*status("0x7100000100", "0x7100000200"), *status("0x7100000300", code="m"),
                 "BUILD FAILED src/a/b.cpp", "3 functions in src/: O 2, m 1"]
        calls = []
        with mock.patch.object(verify, "run", lambda *a: calls.append(a) or (0, lines, 1.0)):
            rc, o, failed, summary, all_lines = verify.check("9.9.9", update=True)
        # --all: check.py lists matching functions only when asked, and their O lines are what this reads
        self.assertEqual(calls, [("tools/check.py", "--version", "9.9.9", "--all", "--update")])
        self.assertEqual(o, {"0x7100000100", "0x7100000200"})
        self.assertEqual(failed, ["src/a/b.cpp"])
        self.assertEqual(summary, "O 2, m 1")
        self.assertEqual(all_lines, lines)


class Main(unittest.TestCase):
    def setUp(self):
        self.tmp = tempfile.TemporaryDirectory()
        self.addCleanup(self.tmp.cleanup)
        self.root = Path(self.tmp.name)
        self.baseline_file = self.root / "build" / "verify" / "9.9.9" / "baseline.txt"
        self.outputs = {
            ("tools/check.py", False): (0, status("0x7100000100") + ["1 functions in src/: O 1"]),
            ("tools/check.py", True): (0, status("0x7100000100", "0x7100000200") + ["2 functions in src/: O 2"]),
            "tools/progress.py": (0, ["matching (O): 2 functions, 0.01% of code"]),
            "tools/decl_check.py": (0, json.dumps(DECL).splitlines()),
        }
        self.calls = []
        self.problems = {}
        env = {k: v for k, v in os.environ.items() if k != "DREAD_CHECK_CACHE"}
        for p in (mock.patch.object(verify, "ROOT", self.root),
                  mock.patch.dict(os.environ, env, clear=True),
                  mock.patch.object(verify, "run", self.fake_run),
                  mock.patch.object(verify.policy_check, "tracked", lambda base: ["a.txt"]),
                  mock.patch.object(verify.policy_check, "problems", lambda f: self.problems.get(f, [])),
                  mock.patch.object(verify.changed_paths, "untracked", lambda cwd: ["b.txt"])):
            p.start()
            self.addCleanup(p.stop)

    def fake_run(self, script, *args):
        self.calls.append((script, *args))
        if script == "tools/check.py":
            rc, lines = self.outputs[(script, "--update" in args)]
        else:
            rc, lines = self.outputs.get(script, (0, [f"{script} done"]))
        return rc, lines, 0.0

    def run_main(self, *argv):
        out = io.StringIO()
        with mock.patch("sys.argv", ["verify.py", "--version", "9.9.9", *argv]), contextlib.redirect_stdout(out):
            rc = verify.main()
        return rc, out.getvalue()

    def test_unknown_generator(self):
        rc, out = self.run_main("--regen", "gen_nothing")
        self.assertEqual(rc, 2)
        self.assertIn("unknown gen_nothing", out)
        self.assertEqual(self.calls, [])

    def test_first_run_builds_baseline_then_passes(self):
        rc, out = self.run_main()
        self.assertEqual(rc, 0, out)
        self.assertIn("NOTE baseline: none saved", out)
        self.assertIn("O 1 -> 2 (+1)", out)
        self.assertIn("PASS policy: 2 files, 0 problems", out)
        self.assertIn("PASS decl_check (info): 5 fn_/g_unk_", out)
        self.assertIn("RESULT: PASS", out)
        self.assertEqual(self.baseline_file.read_text().split(), ["0x7100000100", "0x7100000200"])
        self.assertIn(("tools/gen_lift.py", "--prune"), self.calls)
        # the matching line is behind --status since 2026-12-15 (the friction audit's 2.10); the headline is not needed
        self.assertIn(("tools/progress.py", "--status", "--no-headline"), self.calls)
        self.assertIn("PASS progress: 0.01% of game code matching (O 2", out)

    def test_regen_runs_in_generator_order(self):
        self.run_main("--regen", "gen_lift.py, gen_statics,gen_class_getters")
        gens = [c for c in self.calls if c[0].startswith("tools/gen_")]
        self.assertEqual(gens, [("tools/gen_classes.py", "--check"),  # not regenerated: its headers are checked
                                ("tools/gen_class_getters.py", "--version", "9.9.9"),
                                ("tools/gen_statics.py", "--version", "9.9.9"),
                                ("tools/gen_lift.py", "--version", "9.9.9")])

    def test_regen_gen_classes_writes_instead_of_checking(self):
        self.run_main("--regen", "gen_reflection,gen_classes")
        gens = [c for c in self.calls if c[0].startswith("tools/gen_")]
        self.assertEqual(gens[:2], [("tools/gen_classes.py", "--version", "9.9.9"),
                                    ("tools/gen_reflection.py", "--version", "9.9.9")])
        self.assertNotIn(("tools/gen_classes.py", "--check"), gens)

    def test_regen_gen_fields_runs_before_gen_classes(self):
        self.run_main("--regen", "gen_reflection,gen_classes,gen_fields")
        gens = [c for c in self.calls if c[0].startswith("tools/gen_")]
        self.assertEqual(gens[:3], [("tools/gen_fields.py", "--version", "9.9.9"),
                                    ("tools/gen_classes.py", "--version", "9.9.9"),
                                    ("tools/gen_reflection.py", "--version", "9.9.9")])

    def test_regen_gen_fields_alone_checks_the_headers_after_it(self):
        self.run_main("--regen", "gen_fields,gen_class_getters")
        gens = [c for c in self.calls if c[0].startswith("tools/gen_")]
        self.assertEqual(gens[:3], [("tools/gen_class_getters.py", "--version", "9.9.9"),
                                    ("tools/gen_fields.py", "--version", "9.9.9"),
                                    ("tools/gen_classes.py", "--check")])

    def test_gen_types_runs_its_chain(self):
        self.run_main("--regen", "gen_types")
        gens = [c for c in self.calls if c[0].startswith("tools/gen_")]
        self.assertEqual(gens, [("tools/gen_classes.py", "--check"),
                                ("tools/gen_types.py", "--version", "9.9.9"),
                                ("tools/gen_functions_csv.py", "--version", "9.9.9"),
                                ("tools/gen_types.py", "--version", "9.9.9"),
                                ("tools/gen_clones.py", "--version", "9.9.9"),
                                ("tools/gen_lift.py", "--prune")])

    def test_gen_types_with_gen_clones_runs_clones_once(self):
        self.run_main("--regen", "gen_clones,gen_types")
        gens = [c[0] for c in self.calls if c[0].startswith("tools/gen_")]
        self.assertEqual(gens.count("tools/gen_clones.py"), 1)
        self.assertLess(gens.index("tools/gen_functions_csv.py"), gens.index("tools/gen_clones.py"))

    def test_regression_against_saved_baseline(self):
        self.baseline_file.parent.mkdir(parents=True)
        self.baseline_file.write_text("0x7100000100\n0x7100000999\n")
        rc, out = self.run_main()
        self.assertEqual(rc, 1)
        self.assertIn("FAIL regressions: 1 functions no longer O: 0x7100000999", out)
        self.assertEqual(self.baseline_file.read_text(), "0x7100000100\n0x7100000999\n")  # not overwritten
        self.assertNotIn(("tools/check.py", "--version", "9.9.9", "--all"), self.calls)

    def test_flagged_regression_line_counts(self):
        self.outputs[("tools/check.py", True)] = (1, status("0x7100000100") + [
            "m  0x7100000200  fn_7100000200  REGRESSION (was O)"])
        rc, out = self.run_main()
        self.assertEqual(rc, 1)
        self.assertIn("no longer O: 0x7100000200", out)

    def test_lost_definition_line_counts(self):
        self.outputs[("tools/check.py", True)] = (1, status("0x7100000100") + [
            "U  0x7100000300          fn_7100000300  REGRESSION (was O, no source defines it: a name check.py "
            "cannot resolve? tools/rename.py)"])
        rc, out = self.run_main()
        self.assertEqual(rc, 1)
        self.assertIn("no longer O: 0x7100000300", out)

    def test_check_crash_is_not_counted_as_lost_functions(self):
        # check.py died mid-run (2026-11-23: PermissionError writing its cache): what it printed is a fragment.
        self.outputs[("tools/check.py", True)] = (1, ["Traceback (most recent call last):", '  File "check.py"',
                                                      "PermissionError: [WinError 5] Access is denied"])
        rc, out = self.run_main()
        self.assertEqual(rc, 1)
        self.assertIn("FAIL check.py --update: check.py stopped before its summary (exit 1): PermissionError", out)
        self.assertNotIn("no longer O", out)
        self.assertNotIn("PASS regressions", out)

    def test_waits_for_and_gives_up_on_another_run(self):
        lock_dir = self.root / "build" / "check" / "9.9.9"
        lock_dir.mkdir(parents=True)
        other = runlock.Holder(pid=os.getpid(), host="some-other-host", worktree="/other/worktree",
                               command="check.py", started=time.time(), token="t-other")
        (lock_dir / runlock.LOCK_NAME).write_text(json.dumps(dataclasses.asdict(other)), encoding="utf-8")
        rc, out = self.run_main("--wait", "0")
        self.assertEqual(rc, runlock.EXIT_BUSY)
        self.assertIn("FAIL lock: build/check/9.9.9 is in use by check.py", out)
        self.assertEqual(self.calls, [])

    def test_holds_the_lock_while_check_runs(self):
        seen = []
        real = self.fake_run

        def run(script, *args):
            if script == "tools/check.py":
                h = runlock.read_holder(self.root / "build" / "check" / "9.9.9" / runlock.LOCK_NAME)
                seen.append((h.command, h.token == os.environ.get(runlock.ENV)))
            return real(script, *args)
        with mock.patch.object(verify, "run", run):
            rc, _ = self.run_main()
        self.assertEqual(rc, 0)
        self.assertEqual(seen, [("verify.py", True)] * 2)
        self.assertFalse((self.root / "build" / "check" / "9.9.9" / runlock.LOCK_NAME).exists())

    def test_the_lock_moves_with_the_cache(self):
        # DREAD_CHECK_CACHE moves check.py's cache and lock; verify.py's lock goes with them.
        seen = []
        real = self.fake_run

        def run(script, *args):
            if script == "tools/check.py":
                seen.append(runlock.read_holder(self.root / "other-cache" / "9.9.9" / runlock.LOCK_NAME).command)
            return real(script, *args)
        with mock.patch.dict(os.environ, {"DREAD_CHECK_CACHE": "other-cache"}), mock.patch.object(verify, "run", run):
            rc, _ = self.run_main()
        self.assertEqual(rc, 0)
        self.assertEqual(seen, ["verify.py"] * 2)
        self.assertFalse((self.root / "build" / "check" / "9.9.9").exists())

    def test_duplicates_fail(self):
        self.outputs[("tools/check.py", True)] = (0, status("0x7100000100") + ["DUPLICATE 0x7100000100 a.cpp b.cpp"])
        rc, out = self.run_main()
        self.assertEqual(rc, 1)
        self.assertIn("FAIL duplicates: 1 functions defined in two files: 0x7100000100", out)

    def test_baseline_build_failure_stops(self):
        self.outputs[("tools/check.py", False)] = (1, ["BUILD FAILED src/x.cpp"])
        rc, out = self.run_main()
        self.assertEqual(rc, 1)
        self.assertIn("FAIL baseline: 1 sources do not build", out)
        self.assertEqual(len(self.calls), 1)

    def test_generator_failure_skips_check(self):
        self.outputs["tools/gen_statics.py"] = (3, ["Traceback", "ValueError: boom"])
        rc, out = self.run_main("--regen", "gen_statics,gen_clones")
        self.assertEqual(rc, 1)
        self.assertIn("FAIL gen_statics (exit 3): ValueError: boom", out)
        self.assertNotIn(("tools/gen_clones.py", "--version", "9.9.9"), self.calls)
        self.assertNotIn(("tools/check.py", "--version", "9.9.9", "--all", "--update"), self.calls)
        self.assertIn("NEXT: run `python tools/gen_statics.py --version 9.9.9` alone", out)

    def test_policy_problem_fails(self):
        self.problems["b.txt"] = ["game data"]
        rc, out = self.run_main()
        self.assertEqual(rc, 1)
        self.assertIn("FAIL policy: 1 problems, first: b.txt: game data", out)

    def test_progress_failure_and_bad_decl_json(self):
        self.outputs["tools/progress.py"] = (1, ["oops"])
        self.outputs["tools/decl_check.py"] = (0, ["not json"])
        rc, out = self.run_main()
        self.assertEqual(rc, 1)
        self.assertIn("FAIL progress.py (exit 1)", out)
        self.assertIn("NOTE decl_check: no counts (exit 0): not json", out)

    def test_decl_check_failing_exit_fails(self):
        self.outputs["tools/decl_check.py"] = (1, ["Traceback (most recent call last):", "KeyError: 'x'"])
        rc, out = self.run_main()
        self.assertEqual(rc, 1)
        self.assertIn("FAIL decl_check.py (exit 1): KeyError: 'x'", out)

    def test_name_check_failing_exit_fails(self):
        self.outputs["tools/name_check.py"] = (1, ["name_check: 2 names point to more than one address"])
        rc, out = self.run_main()
        self.assertEqual(rc, 1)
        self.assertIn("FAIL name_check: 2 names", out)

    def test_check_kinds(self):
        # (REFS and the EQUIV- lines are warnings since 2026-12-15: no kind of failure)
        lines = ["EQUIV  0x7100000100  a `pass` verdict", "REFS  0x7100000200  fn: calls 0x1",
                 "EQUIV-STALE  0x7100000400  why", "UNCHECKED  generated  got 9 > ceiling 3",
                 "O  0x7100000300  100.0%  x", "EQUIVALENT words"]
        self.assertEqual(verify.check_kinds(lines), {"EQUIV": ["0x7100000100"], "UNCHECKED": ["generated"]})


class StandInCheck(unittest.TestCase):
    """verify.py against stand-in tools that are real scripts, so check.py's exit status reaches it as in a run.

    ROOT is a temporary folder holding a tools/ of stand-ins and a saved baseline; nothing of the checkout runs.
    """

    def setUp(self):
        self.tmp = tempfile.TemporaryDirectory()
        self.addCleanup(self.tmp.cleanup)
        self.root = Path(self.tmp.name)
        tools = self.root / "tools"
        tools.mkdir()
        for name, body in (("gen_classes", "print('headers current')"), ("gen_lift", "print('pruned 0')"),
                           ("progress", "print('matching (O): 1 functions, 0.01% of code')"),
                           ("decl_check", f"print({json.dumps(json.dumps(DECL))})"),
                           ("name_check", "print('name_check: 0 problems')")):
            (tools / f"{name}.py").write_text(body + "\n", encoding="utf-8")
        baseline = self.root / "build" / "verify" / "9.9.9" / "baseline.txt"
        baseline.parent.mkdir(parents=True)
        baseline.write_text("0x7100000100\n", encoding="utf-8")
        for p in (mock.patch.object(verify, "ROOT", self.root),
                  mock.patch.object(verify, "policy_files", lambda: [])):
            p.start()
            self.addCleanup(p.stop)

    def run_with_check(self, exit_code: int, *extra: str) -> tuple[int, str]:
        lines = ["O  0x7100000100  100.0%  fn_7100000100", "1 functions in src/: O 1, m 0, M 0, W 0", *extra]
        (self.root / "tools" / "check.py").write_text(
            "import sys\n" + "".join(f"print({ln!r})\n" for ln in lines) + f"sys.exit({exit_code})\n",
            encoding="utf-8")
        out = io.StringIO()
        with contextlib.redirect_stdout(out):
            rc = verify.run_steps(types.SimpleNamespace(version="9.9.9", regen=""))
        return rc, out.getvalue()

    def test_exit_0_passes(self):
        rc, out = self.run_with_check(0)
        self.assertEqual(rc, 0, out)
        self.assertIn("RESULT: PASS", out)

    def test_exit_1_with_only_equiv_lines_fails_and_names_them(self):
        rc, out = self.run_with_check(1, "EQUIV  0x7100000100  a `pass` verdict, retired with rules 6",
                                      "EQUIV  0x7100000200  a `pass` verdict, retired with rules 6",
                                      "2 rows of data/equivalence.csv still say `pass`")
        self.assertEqual(rc, 1, out)
        self.assertIn("FAIL EQUIV: 2 rows of data/equivalence.csv that still say `pass` or carry an older digest "
                      "format: 0x7100000100 0x7100000200", out)
        self.assertIn("NEXT: restamp them", out)
        self.assertIn("RESULT: FAIL", out)

    def test_exit_1_with_unchecked_names_it_and_not_a_refs_warning(self):
        rc, out = self.run_with_check(1, "REFS  0x7100000200  fn_7100000200: calls fn_1 where the original calls fn_2",
                                      "UNCHECKED  generated  got 9 > ceiling 3")
        self.assertEqual(rc, 1, out)
        self.assertNotIn("FAIL REFS", out)
        self.assertIn("FAIL UNCHECKED: 1 references", out)

    def test_exit_0_with_refs_and_equiv_warnings_passes_and_names_them(self):
        # (warnings since 2026-12-15: they fail nothing, so NOTE lines name them rather than nothing at all)
        rc, out = self.run_with_check(0, "REFS  0x7100000200  fn_7100000200: calls fn_1 where the original calls fn_2",
                                      "REFS  0x7100000200  fn_7100000200: refers to g_x, which the original does not",
                                      "EQUIV-STALE  0x7100000300  its status is M, not m",
                                      "EQUIV-DEMOTE  0x7100000100  its code changed since it was judged `proved`: "
                                      "written `stale`",
                                      "EQUIV-DEMOTE  0x7100000400  its code changed since it was judged `tested`: "
                                      "left as it is (judged again meanwhile)")
        self.assertEqual(rc, 0, out)
        self.assertIn("RESULT: PASS", out)
        self.assertIn("NOTE demoted: 1 rows of data/equivalence.csv written `stale`", out)
        self.assertIn("): 0x7100000100. data/equivalence.csv changed: commit it", out)
        self.assertNotIn("0x7100000400", out)   # (judged again meanwhile: the table kept its row)
        self.assertIn("NOTE references to check (REFS, a warning): 1 functions: 0x7100000200;", out)
        self.assertIn("NOTE EQUIV-STALE (a warning): 1 verdict rows or functional marks do not describe the tree: "
                      "0x7100000300", out)

    def test_no_warning_no_note(self):
        rc, out = self.run_with_check(0)
        self.assertEqual(rc, 0, out)
        self.assertNotIn("NOTE", out)

    def test_warning_notes_list_five_and_count_the_rest(self):
        lines = [f"EQUIV-DEMOTE  0x71000{i:05x}  its code changed since it was judged `proved`: written `stale`"
                 for i in range(7)]
        notes = verify.warning_notes(lines, "9.9.9")
        self.assertEqual(len(notes), 1)
        self.assertIn("NOTE demoted: 7 rows", notes[0])
        self.assertIn("0x7100000004 and 2 more.", notes[0])
        self.assertIn("--version 9.9.9 --write", notes[0])
        self.assertEqual(verify.warning_notes(["7 rows of data/equivalence.csv judged other code"], "9.9.9"), [])

    def test_exit_1_with_nothing_recognisable_fails(self):
        rc, out = self.run_with_check(1, "something new went wrong")
        self.assertEqual(rc, 1, out)
        self.assertIn("FAIL check.py --update (exit 1) with no line saying why: something new went wrong", out)
        self.assertIn("RESULT: FAIL", out)


if __name__ == "__main__":
    unittest.main()
