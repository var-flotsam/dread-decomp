"""tools/equiv_audit.py: a row stopped at the time limit is TIMED OUT, never a disagreement; still timed out after
pass 2 it fails the run when the pull request changed it, and when it was only sampled it is a warning while at
least half of the sampled rows agree; every run's times are recorded, and pr-rows passes over a sampled row recorded
near the limit for the next of the sample's order, never one that last disagreed (#1241 and #1243, 2026-12-13; the
review of #1248, 2026-12-14; no game files)."""
import datetime
import io
import json
import os
import sys
import tempfile
import unittest
from contextlib import redirect_stdout
from pathlib import Path
from unittest import mock

from tools.tests import _path  # noqa: F401
import equiv_audit


def row(a, verdict, digest="a3:x"):
    return {"address": f"{a:#x}", "digest": digest, "verdict": verdict, "rules": "13", "detail": ""}


def fresh(a, verdict, digest="a3:x", **kw):
    return {"file": "src/x.cpp", "address": f"{a:#x}", "digest": digest, "verdict": verdict, "detail": "d", **kw}


def stopped(a, limit, seconds):
    """equiv_test.py's limit_verdict() for a function stopped at `limit` ("time", "memory" or "exit")."""
    why = {"time": f"past {seconds:g} s; 3.1 GB at the end", "memory": f"past 12000 MB after {seconds:g} s",
           "exit": "the worker process ended with exit code 3"}[limit]
    return {**fresh(a, "inconclusive"), "limit": limit, "detail": f"limit: {limit} ({why})"}


TABLE = ("address,digest,verdict,rules,detail\n"
         "0x10,a3:x,behaves,13,\n0x20,a3:x,proved,13,\n0x30,a3:x,tested,13,\n")
# (a check of pull request 7, as GitHub Actions names it)
PR7_ENV = {"GITHUB_ACTIONS": "true", "GITHUB_REF": "refs/pull/7/merge", "GITHUB_EVENT_NAME": "pull_request"}
PR7_IDENT = {"ref": "refs/pull/7/merge", "event": "pull_request"}


class TimedOut(unittest.TestCase):
    """(a) a time-limited row is TIMED OUT with its time, never DISAGREES."""

    def test_a_time_limited_row_is_timed_out_in_either_pass(self):
        for committed in ("proved", "tested", "behaves"):
            for final in (False, True):
                f = equiv_audit.compare({1: row(1, committed)}, {1: stopped(1, "time", 480)}, [1], final)[0]
                self.assertEqual(f.outcome, "TIMED OUT", (committed, final))
                self.assertEqual(f.seconds, 480.0)
                self.assertIsNone(f.fresh)

    def test_the_memory_limit_and_a_dead_worker_are_still_not_reproduced(self):
        for limit in ("memory", "exit"):
            got = {1: stopped(1, limit, 100)}
            self.assertEqual(equiv_audit.compare({1: row(1, "behaves")}, got, [1])[0].outcome, "not reproduced")
            self.assertEqual(equiv_audit.compare({1: row(1, "behaves")}, got, [1], True)[0].outcome, "DISAGREES")

    def test_the_report_says_timed_out_with_the_seconds_and_counts_no_disagreement(self):
        found = equiv_audit.compare({0x710119780c: row(0x710119780c, "behaves")},
                                    {0x710119780c: stopped(0x710119780c, "time", 240)}, [0x710119780c], True)
        out = io.StringIO()
        with redirect_stdout(out):
            self.assertEqual(equiv_audit.report(found, "pass 2"), 0)
        text = out.getvalue()
        self.assertIn("TIMED OUT       0x710119780c  committed behaves, stopped past 240 s, no verdict", text)
        self.assertNotIn("DISAGREES", text)
        self.assertIn("1 timed out, 0 disagree", text)

    def test_the_seconds_are_read_from_the_detail(self):
        self.assertEqual(equiv_audit.stopped_past("limit: time (past 240 s; 3.1 GB at the end)"), 240.0)
        self.assertEqual(equiv_audit.stopped_past("limit: time (past 480.5 s; 0.2 GB at the end)"), 480.5)
        self.assertIsNone(equiv_audit.stopped_past("limit: time (?)"))

    def test_compare_final_by_hand_still_fails_on_a_time_out(self):
        with tempfile.TemporaryDirectory() as tmp:
            t = Path(tmp)
            (t / "eq.csv").write_text(TABLE, encoding="utf-8")
            (t / "rj.json").write_text(json.dumps([stopped(0x10, "time", 480)]), encoding="utf-8")
            argv = ["equiv_audit.py", "compare", "--json", str(t / "rj.json"), "--table", str(t / "eq.csv"),
                    "--only", "0x10"]
            with mock.patch.object(sys, "argv", argv), mock.patch("builtins.print"):
                self.assertEqual(equiv_audit.main(), 0)
            with mock.patch.object(sys, "argv", argv + ["--final"]), mock.patch("builtins.print"):
                self.assertEqual(equiv_audit.main(), 1)


class Run(unittest.TestCase):
    """(b) and (c): what a row still timed out after pass 2 means; a row that reaches a verdict in pass 2 passes."""

    def run_audit(self, behaviour, sampled=None, env=None, times=None):
        """`behaviour`: address -> (pass 1 verdict object maker, pass 2 maker); returns (exit, calls, output)."""
        calls = []
        with tempfile.TemporaryDirectory() as tmp:
            t = Path(tmp)
            table = t / "eq.csv"
            table.write_text(TABLE, encoding="utf-8")

            def rejudge(version, only, work, json_path, budget, shard, python=None, limit=None):
                listed = only.read_text(encoding="utf-8").split()
                second = budget > 40
                calls.append((sorted(listed), budget, limit))
                json_path.write_text(json.dumps([behaviour[int(a, 16)][second](int(a, 16)) for a in listed]),
                                     encoding="utf-8")
            out = io.StringIO()
            with mock.patch.object(equiv_audit, "rejudge", rejudge), redirect_stdout(out), \
                    mock.patch.object(equiv_audit, "missing_inputs", lambda version: []), \
                    mock.patch.dict(os.environ, env or {"GITHUB_ACTIONS": ""}):
                bad = equiv_audit.run("2.1.0", table, None, 1, t / "work", 40.0, 240.0, sampled, times)
        return bad, calls, out.getvalue()

    ok = (lambda a: fresh(a, "behaves" if a != 0x20 else "proved"),) * 2

    def test_a_row_timed_out_in_pass_1_is_judged_again_with_twice_the_limit(self):
        behaviour = {0x10: (lambda a: stopped(a, "time", 240), lambda a: fresh(a, "behaves")),
                     0x20: self.ok, 0x30: (lambda a: fresh(a, "tested"),) * 2}
        bad, calls, text = self.run_audit(behaviour)
        self.assertEqual(bad, 0)
        self.assertEqual(calls[1], (["0x10"], 80.0, 480.0))
        self.assertNotIn("DISAGREES", text)

    def test_a_changed_row_still_timed_out_fails_and_asks_for_a_judge_by_hand(self):
        behaviour = {0x10: (lambda a: stopped(a, "time", 240), lambda a: stopped(a, "time", 480)),
                     0x20: self.ok, 0x30: (lambda a: fresh(a, "tested"),) * 2}
        bad, _, text = self.run_audit(behaviour, sampled={0x30}, env={"GITHUB_ACTIONS": "true"})
        self.assertEqual(bad, 1)
        self.assertIn("::error::0x10 (committed behaves) was stopped past 480 s in both passes", text)
        self.assertIn("judge it by hand with the re-judge dispatch: check-local.yml's workflow_dispatch with "
                      "`rejudge` ticked, and `rejudge_limit` larger than this limit or empty for none", text)
        self.assertNotIn("DISAGREES       0x10", text)

    def test_a_sampled_row_still_timed_out_is_a_warning_while_half_the_sample_agrees(self):
        behaviour = {0x10: (lambda a: stopped(a, "time", 240), lambda a: stopped(a, "time", 480)),
                     0x20: self.ok, 0x30: (lambda a: fresh(a, "tested"),) * 2}
        bad, _, text = self.run_audit(behaviour, sampled={0x10, 0x30}, env={"GITHUB_ACTIONS": "true"})
        self.assertEqual(bad, 0)
        self.assertIn("::warning::0x10 (committed behaves) was stopped past 480 s in both passes, so it has no fresh "
                      "verdict; it is a sampled row this pull request did not change, and 1 of 2 sampled rows "
                      "agree", text)
        self.assertNotIn("::error::", text)

    def test_sampled_time_outs_fail_when_fewer_than_half_the_sample_agree(self):
        # (a changed proof tool that hangs on every row must not pass as warnings: the review of #1248, blocker 2)
        hang = (lambda a: stopped(a, "time", 240), lambda a: stopped(a, "time", 480))
        behaviour = {0x10: hang, 0x20: hang, 0x30: (lambda a: fresh(a, "tested"),) * 2}
        bad, _, text = self.run_audit(behaviour, sampled={0x10, 0x20, 0x30}, env={"GITHUB_ACTIONS": "true"})
        self.assertEqual(bad, 2)
        self.assertIn("::error::0x10 (committed behaves) was stopped past 480 s in both passes, so it has no fresh "
                      "verdict; only 1 of 3 sampled rows agree, so the proof tool this pull request changes may be "
                      "at fault", text)
        self.assertNotIn("::warning::", text)

    def test_no_sampled_row_judged_is_never_enough(self):
        # (0 of 0 agreeing used to pass: the review of #1248, blocker 1)
        self.assertEqual(equiv_audit.timed_out([equiv_audit.Finding(0x10, "behaves", None, "TIMED OUT", seconds=480)],
                                               {0x10, 0x20}, {}), 1)

    def test_a_tool_that_hangs_on_every_row_fails_on_every_re_run(self):
        # (the reviewer's case: re-runs of a pull request whose proof tool hangs on every row; each run records into
        # the one shared times file, and pr-rows draws the sample from it before each run)
        hang = (lambda a: stopped(a, "time", 240), lambda a: stopped(a, "time", 480))
        rows = [0x10, 0x20, 0x30] + [0x100 + i for i in range(20)]
        table = "address,digest,verdict,rules,detail\n" + "".join(f"{a:#x},a3:x,behaves,13,\n" for a in rows)
        pr = {"GITHUB_ACTIONS": "true", "GITHUB_REF": "refs/pull/7/merge", "GITHUB_EVENT_NAME": "pull_request"}
        with tempfile.TemporaryDirectory() as tmp:
            t = Path(tmp)
            (t / "eq.csv").write_text(table, encoding="utf-8")
            (t / "changed.txt").write_text("", encoding="utf-8")
            (t / "sample.txt").write_text("".join(f"{a:#x}\n" for a in rows[:16]), encoding="utf-8")
            for attempt in range(8):
                argv = ["equiv_audit.py", "pr-rows", "--version", "2.1.0", "--table", str(t / "eq.csv"), "--rows",
                        str(t / "changed.txt"), "--sample", str(t / "sample.txt"), "--out", str(t / "rows.txt"),
                        "--sampled-out", str(t / "sampled.txt"), "--times", str(t / "times.csv"), "--limit", "240"]
                with mock.patch.object(sys, "argv", argv), redirect_stdout(io.StringIO()), \
                        mock.patch.dict(os.environ, pr):
                    self.assertEqual(equiv_audit.main(), 0, attempt)
                picked = [int(a, 16) for a in (t / "rows.txt").read_text(encoding="utf-8").split()]
                self.assertEqual(picked, sorted(rows[:4]), attempt)   # (a time-out never passes a row over)

                def rejudge(version, only, work, json_path, budget, shard, python=None, limit=None):
                    listed = only.read_text(encoding="utf-8").split()
                    json_path.write_text(json.dumps([hang[budget > 40](int(a, 16)) for a in listed]),
                                         encoding="utf-8")
                with mock.patch.object(equiv_audit, "rejudge", rejudge), redirect_stdout(io.StringIO()), \
                        mock.patch.object(equiv_audit, "missing_inputs", lambda version: []), \
                        mock.patch.dict(os.environ, pr):
                    bad = equiv_audit.run("2.1.0", t / "eq.csv", set(picked), 1, t / "work", 40.0, 240.0,
                                          set(picked), t / "times.csv")
                self.assertEqual(bad, 4, attempt)

    def test_disagree_then_time_out_fails_on_every_later_run(self):
        # (the reviewer's case: a sampled row disagrees, then times out on every re-run; half the sample agrees)
        times_runs = [(lambda a: fresh(a, "fail"),) * 2] + [(lambda a: stopped(a, "time", 240),
                                                              lambda a: stopped(a, "time", 480))] * 4
        with tempfile.TemporaryDirectory() as tmp:
            times = Path(tmp) / "times.csv"
            for n, behaviour10 in enumerate(times_runs):
                behaviour = {0x10: behaviour10, 0x20: self.ok, 0x30: (lambda a: fresh(a, "tested"),) * 2}
                bad, _, text = self.run_audit(behaviour, sampled={0x10, 0x20, 0x30}, times=times, env=PR7_ENV)
                self.assertEqual(bad, 1, n)
                if n:
                    self.assertIn("found it disagreeing or not reproduced, which a time-out does not clear", text)
            # (and pr-rows never passes it over, even after main's nightly agreed near the limit since)
            history = equiv_audit.read_times(times)
            history[0x10].append(T(230.0, "agrees", TODAY, "refs/heads/main", "schedule"))
            self.assertEqual(equiv_audit.near_limit(history, [0x10], 240.0, TODAY, ident=PR7_IDENT), [])

    def test_another_pull_request_s_disagreement_does_not_count_against_this_one(self):
        # (the coordinator's decision on #1248: only main's runs and this pull request's own earlier runs count)
        timeout = (lambda a: stopped(a, "time", 240), lambda a: stopped(a, "time", 480))
        with tempfile.TemporaryDirectory() as tmp:
            times = Path(tmp) / "times.csv"
            equiv_audit.record(times, {0x10: M(None, "DISAGREES", TODAY, ("refs/pull/9/merge", "pull_request"))},
                               TODAY)
            behaviour = {0x10: timeout, 0x20: self.ok, 0x30: (lambda a: fresh(a, "tested"),) * 2}
            env = {**PR7_ENV, "GITHUB_ACTIONS": "true"}
            bad, _, text = self.run_audit(behaviour, sampled={0x10, 0x20, 0x30}, times=times, env=env)
            self.assertEqual(bad, 0)   # (pull request 9's disagreement: a warning only for pull request 7)
            self.assertIn("::warning::0x10", text)
            # (pull request 7's own earlier disagreement does count, as does main's)
            for who in (("refs/pull/7/head", "pull_request"), MAIN, DISPATCH):
                equiv_audit.record(times, {0x10: M(None, "not reproduced", TODAY, who)}, TODAY)
                bad, _, text = self.run_audit(behaviour, sampled={0x10, 0x20, 0x30}, times=times, env=env)
                self.assertEqual(bad, 1, who)
                self.assertIn("which a time-out does not clear", text)
                times.unlink()
                equiv_audit.record(times, {0x10: M(None, "DISAGREES", TODAY, ("refs/pull/9/merge", "pull_request"))},
                                   TODAY)
        # (and on the sampling side: another pull request's disagreement does not stop main's time from passing over)
        history = {0x10: [M(None, "DISAGREES", TODAY, ("refs/pull/9/merge", "pull_request")), M(230.0, "agrees")]}
        self.assertEqual(equiv_audit.near_limit(history, [0x10], 240.0, TODAY, ident=PR7_IDENT), [0x10])
        history[0x10].insert(0, M(None, "DISAGREES", TODAY, ("refs/pull/7/merge", "pull_request")))
        self.assertEqual(equiv_audit.near_limit(history, [0x10], 240.0, TODAY, ident=PR7_IDENT), [])

    def test_not_reproduced_in_pass_1_then_timed_out_in_pass_2_is_a_disagreement(self):
        # (the single-run case: a `tested` row inconclusive in pass 1, stopped in pass 2, sampled, the rest agree)
        behaviour = {0x10: self.ok, 0x20: self.ok,
                     0x30: (lambda a: fresh(a, "inconclusive"), lambda a: stopped(a, "time", 480))}
        bad, _, text = self.run_audit(behaviour, sampled={0x10, 0x20, 0x30})
        self.assertEqual(bad, 1)
        self.assertIn("DISAGREES       0x30", text)

    def test_a_lone_sampled_row_timed_out_fails(self):
        behaviour = {0x10: (lambda a: stopped(a, "time", 240), lambda a: stopped(a, "time", 480)),
                     0x20: self.ok, 0x30: (lambda a: fresh(a, "tested"),) * 2}
        bad, _, text = self.run_audit(behaviour, sampled={0x10})
        self.assertEqual(bad, 1)
        self.assertIn("only 0 of 1 sampled rows agree", text)

    def test_a_sampled_row_agreeing_in_pass_2_counts_as_agreeing(self):
        behaviour = {0x10: (lambda a: stopped(a, "time", 240), lambda a: stopped(a, "time", 480)),
                     0x20: (lambda a: stopped(a, "time", 240), lambda a: fresh(a, "proved")),
                     0x30: (lambda a: fresh(a, "tested"),) * 2}
        bad, _, text = self.run_audit(behaviour, sampled={0x10, 0x20})
        self.assertEqual(bad, 0)
        self.assertIn("1 of 2 sampled rows agree", text)

    def test_a_sampled_row_that_disagrees_still_fails(self):
        behaviour = {0x10: (lambda a: stopped(a, "time", 240), lambda a: fresh(a, "fail")),
                     0x20: self.ok, 0x30: (lambda a: fresh(a, "tested"),) * 2}
        bad, _, text = self.run_audit(behaviour, sampled={0x10})
        self.assertEqual(bad, 1)
        self.assertIn("DISAGREES       0x10", text)

    def test_with_no_sampled_rows_every_time_out_fails(self):
        behaviour = {0x10: (lambda a: stopped(a, "time", 240), lambda a: stopped(a, "time", 480)),
                     0x20: (lambda a: stopped(a, "time", 240), lambda a: stopped(a, "time", 480)),
                     0x30: (lambda a: fresh(a, "tested"),) * 2}
        bad, _, text = self.run_audit(behaviour)
        self.assertEqual(bad, 2)
        self.assertNotIn("::error::", text)   # (no annotation outside GitHub Actions)

    def test_the_command_passes_sampled_rows_from_a_file(self):
        with tempfile.TemporaryDirectory() as tmp:
            t = Path(tmp)
            (t / "eq.csv").write_text(TABLE, encoding="utf-8")
            (t / "sampled.txt").write_text("0x10\n", encoding="utf-8")
            got = {}
            argv = ["equiv_audit.py", "run", "--version", "2.1.0", "--table", str(t / "eq.csv"), "--only", "0x10",
                    "0x20", "--sampled", f"@{t / 'sampled.txt'}", "--limit", "240", "--times", str(t / "times.csv")]
            with mock.patch.object(sys, "argv", argv), \
                    mock.patch.object(equiv_audit, "run", lambda *a: got.setdefault("args", a) and 0):
                equiv_audit.main()
        self.assertEqual(got["args"][7], {0x10})
        self.assertEqual(got["args"][8], t / "times.csv")


LOG = """\
equiv_test: 3 functions
  0x710119780c: limit: time (past 240 s; 3.1 GB at the end); peak 3.1 GB
  0x71001ea0ec: 41 s, peak 0.8 GB
  0x7100001760: 199 s, peak 1.2 GB
  0x7100002000: judged in 77 s
"""
TODAY = datetime.datetime.now(datetime.timezone.utc).date().toordinal()
T = equiv_audit.Timing
MAIN = ("refs/heads/main", "schedule")
DISPATCH = ("refs/heads/main", "workflow_dispatch")
PR = ("refs/pull/7/merge", "pull_request")


def M(seconds, outcome, day=TODAY, who=MAIN):
    """An entry written by `who` (main's nightly run by default)."""
    return T(seconds, outcome, day, *who)


def finding(a, outcome, seconds=None):
    return equiv_audit.Finding(a, "behaves", None, outcome, seconds=seconds)


class Times(unittest.TestCase):
    """(d) the times each run records, and the sampled rows pr-rows passes over because of them."""

    def test_a_run_s_log_gives_each_row_s_seconds(self):
        self.assertEqual(equiv_audit.log_times(LOG), {0x710119780c: 240.0, 0x71001ea0ec: 41.0, 0x7100001760: 199.0,
                                                      0x7100002000: 77.0})
        self.assertEqual(equiv_audit.log_times("equiv_test: nothing per function\n"), {})

    def test_only_an_agreeing_or_timed_out_row_records_a_time(self):
        # (blocker 1 of the review: a row that disagreed keeps its outcome and no time, so it is never passed over)
        got = equiv_audit.timings([finding(1, "agrees"), finding(2, "TIMED OUT", 240.0), finding(3, "DISAGREES"),
                                   finding(4, "not reproduced"), finding(5, "better"), finding(6, "agrees")],
                                  {1: 41.0, 2: 240.0, 3: 230.0, 4: 230.0, 5: 12.0}, TODAY,
                                  {"ref": MAIN[0], "event": MAIN[1]})
        self.assertEqual(got, {1: M(41.0, "agrees"), 2: M(240.0, "TIMED OUT"), 3: M(None, "DISAGREES"),
                               4: M(None, "not reproduced"),
                               5: M(12.0, "better")})   # (6: no time line, as a cached row: left alone)

    def test_a_time_out_with_no_time_line_takes_the_detail_s_seconds(self):
        self.assertEqual(equiv_audit.timings([finding(1, "TIMED OUT", 480.0)], {}, TODAY, {}),
                         {1: T(480.0, "TIMED OUT", TODAY)})

    def test_each_entry_names_the_run_that_wrote_it(self):
        env = {"GITHUB_ACTIONS": "true", "GITHUB_REF": "refs/heads/main", "GITHUB_EVENT_NAME": "schedule"}
        self.assertEqual(equiv_audit.run_identity(env), {"ref": "refs/heads/main", "event": "schedule"})
        self.assertEqual(equiv_audit.run_identity({}), {"ref": "", "event": "local"})
        self.assertTrue(equiv_audit.fills_main_store({"ref": "refs/heads/main", "event": "workflow_dispatch"}))
        for ident in ({"ref": PR[0], "event": PR[1]}, {"ref": "refs/heads/claude/x", "event": "workflow_dispatch"},
                      {"ref": "refs/heads/main", "event": "push"}, {"ref": "", "event": "local"}):
            self.assertFalse(equiv_audit.fills_main_store(ident), ident)
        with mock.patch.dict(os.environ, env):
            self.assertEqual(equiv_audit.timings([finding(1, "agrees")], {1: 9.0}, TODAY), {1: M(9.0, "agrees")})

    def test_each_row_keeps_its_history_and_old_entries_are_dropped(self):
        # (a later entry never replaces an earlier one: the review of #1248, blocker 2)
        with tempfile.TemporaryDirectory() as tmp:
            path = Path(tmp) / "build" / "equiv-times.csv"
            equiv_audit.record(path, {1: M(None, "DISAGREES", TODAY - 1), 2: M(41.0, "agrees", TODAY - 20)}, TODAY - 1)
            equiv_audit.record(path, equiv_audit.timings([finding(1, "TIMED OUT", 240.0), finding(2, "agrees")], {},
                                                         TODAY, {"ref": PR[0], "event": PR[1]}), TODAY)
            self.assertEqual(equiv_audit.read_times(path),
                             {1: [M(None, "DISAGREES", TODAY - 1), M(240.0, "TIMED OUT", TODAY, PR)]})
            self.assertFalse(path.with_name(path.name + ".tmp").exists())

    def test_the_times_are_written_under_a_lock_beside_the_file(self):
        # (build/equiv-times.csv is shared by both self-hosted runners and every worktree's build junction: a second
        # writer waits for the first instead of replacing the file with a merge that lacks the first one's entries)
        from dread import runlock
        with tempfile.TemporaryDirectory() as tmp:
            path = Path(tmp) / "build" / "equiv-times.csv"
            equiv_audit.record(path, {1: M(10.0, "agrees", TODAY)}, TODAY)
            self.assertFalse(path.with_name(path.name + ".lock").exists())   # (released)
            lines = []
            with equiv_audit.times_lock(path, wait=0, say=lines.append):
                self.assertTrue(path.with_name(path.name + ".lock").exists())
                with mock.patch.object(equiv_audit, "TIMES_WAIT", 0.0), redirect_stdout(io.StringIO()):
                    with self.assertRaises(runlock.Busy):
                        equiv_audit.record(path, {2: M(20.0, "agrees", TODAY)}, TODAY)
            self.assertEqual(equiv_audit.read_times(path), {1: [M(10.0, "agrees", TODAY)]})
            equiv_audit.record(path, {2: M(20.0, "agrees", TODAY)}, TODAY)
            self.assertEqual(sorted(equiv_audit.read_times(path)), [1, 2])
            self.assertEqual([p.name for p in path.parent.iterdir()], ["equiv-times.csv"])   # (no temporary left)

    def test_an_unreadable_times_file_is_no_times(self):
        with tempfile.TemporaryDirectory() as tmp:
            path = Path(tmp) / "t.csv"
            path.write_text("address,seconds,outcome,day,ref,event\n0x10,abc,agrees,1,,\nnot,a,row\n"
                            "0x20,12,agrees,5,refs/heads/main,schedule\n0x30,12,agrees,,,\n", encoding="utf-8")
            self.assertEqual(equiv_audit.read_times(path), {0x20: [M(12.0, "agrees", 5)]})
            self.assertEqual(equiv_audit.read_times(Path(tmp) / "missing.csv"), {})
            # (the first version's columns, address,seconds,timed_out: no row, so nothing passed over)
            path.write_text("address,seconds,timed_out\n0x10,240,1\n", encoding="utf-8")
            self.assertEqual(equiv_audit.read_times(path), {})
            # (the second version's, with no writer: kept, but nobody's, so it passes nothing over)
            path.write_text(f"address,seconds,outcome,day\n0x10,230,agrees,{TODAY}\n", encoding="utf-8")
            got = equiv_audit.read_times(path)
            self.assertEqual(got, {0x10: [T(230.0, "agrees", TODAY)]})
            self.assertEqual(equiv_audit.near_limit(got, [0x10], 240.0, TODAY), [])

    def test_near_the_limit(self):
        times = {1: [M(191.0, "agrees")], 2: [M(192.0, "agrees")], 6: [M(230.0, "better", who=DISPATCH)]}
        self.assertEqual(equiv_audit.near_limit(times, {1, 2, 5, 6}, 240.0, TODAY), [2, 6])

    def test_a_time_out_never_passes_a_row_over(self):
        # (blocker 1: a hanging tool's time-outs used to empty the sample in four re-runs)
        times = {3: [M(240.0, "TIMED OUT")], 4: [M(230.0, "agrees", TODAY - 1), M(10.0, "TIMED OUT")],
                 5: [M(240.0, "TIMED OUT", who=PR)]}
        self.assertEqual(equiv_audit.near_limit(times, {3, 4, 5}, 240.0, TODAY), [])

    def test_only_main_s_own_runs_pass_a_row_over(self):
        # (blocker 1: never a pull request's check, nor a dispatch on another branch, nor a local run)
        for who in (PR, ("refs/heads/claude/x", "workflow_dispatch"), ("", "local"), ("", "")):
            self.assertEqual(equiv_audit.near_limit({1: [M(230.0, "agrees", who=who)]}, [1], 240.0, TODAY), [], who)
        # (main's latest decides: a later pull request's entry neither adds nor takes away)
        times = {1: [M(230.0, "agrees", TODAY - 2), M(20.0, "agrees", TODAY, PR)],
                 2: [M(230.0, "agrees", TODAY - 2), M(20.0, "agrees", TODAY - 1)]}
        self.assertEqual(equiv_audit.near_limit(times, [1, 2], 240.0, TODAY), [1])

    def test_a_row_with_a_disagreement_in_its_history_is_never_passed_over(self):
        # (blocker 2: whatever comes after it, by main's runs or this pull request's own, PR = pull request 7)
        times = {1: [M(None, "DISAGREES", TODAY - 3), M(230.0, "agrees")],
                 2: [M(None, "not reproduced", TODAY - 1, PR), M(230.0, "agrees")],
                 3: [M(None, "DISAGREES", TODAY - 15), M(230.0, "agrees")]}
        self.assertEqual(equiv_audit.near_limit(times, {1, 2, 3}, 240.0, TODAY, ident=PR7_IDENT), [3])

    def test_an_entry_older_than_fourteen_days_no_longer_passes_a_row_over(self):
        times = {1: [M(230.0, "agrees", TODAY - 14)], 2: [M(230.0, "agrees", TODAY - 15)]}
        self.assertEqual(equiv_audit.near_limit(times, {1, 2}, 240.0, TODAY), [1])

    def test_a_future_dated_entry_has_expired(self):
        # (minor 3: an entry dated ahead never passes a row over, and a future disagreement still doubts it)
        self.assertEqual(equiv_audit.near_limit({1: [M(230.0, "agrees", TODAY + 1)]}, [1], 240.0, TODAY), [])
        self.assertEqual(equiv_audit.near_limit({1: [M(230.0, "agrees", TODAY - 1), M(230.0, "agrees", TODAY + 400)]},
                                                [1], 240.0, TODAY), [1])
        self.assertTrue(equiv_audit.doubted([M(None, "DISAGREES", TODAY + 400)], TODAY))

    def run_recording(self, logs, verdicts, limit):
        with tempfile.TemporaryDirectory() as tmp:
            t = Path(tmp)
            table = t / "eq.csv"
            table.write_text("address,digest,verdict,rules,detail\n0x10,a3:x,behaves,13,\n", encoding="utf-8")
            times = t / "times.csv"

            def rejudge(version, only, work, json_path, budget, shard, python=None, limit=None):
                second = budget > 60 or (budget > 40 and limit is not None)
                json_path.write_text(json.dumps([verdicts[second](limit)]), encoding="utf-8")
                json_path.with_suffix(".log").write_text(logs[second], encoding="utf-8")
            env = {"GITHUB_ACTIONS": "true", "GITHUB_REF": MAIN[0], "GITHUB_EVENT_NAME": MAIN[1]}
            with mock.patch.object(equiv_audit, "rejudge", rejudge), mock.patch("builtins.print"), \
                    mock.patch.object(equiv_audit, "missing_inputs", lambda version: []), \
                    mock.patch.dict(os.environ, env):
                equiv_audit.run("2.1.0", table, None, 1, t / "w", 40.0 if limit else 60.0, limit, set(), times)
            return equiv_audit.read_times(times)

    def test_run_records_each_pass_s_times(self):
        got = self.run_recording(("  0x10: limit: time (past 240 s; 3 GB)\n", "  0x10: 301 s, peak 3.1 GB\n"),
                                 (lambda limit: stopped(0x10, "time", limit), lambda limit: fresh(0x10, "behaves")),
                                 240.0)
        self.assertEqual(got, {0x10: [M(240.0, "TIMED OUT"), M(301.0, "agrees")]})

    def test_an_unlimited_run_records_its_times_too(self):
        # (the nightly half and the dispatch: equiv_test.py prints "judged in" when it runs unsupervised)
        got = self.run_recording(("  0x10: judged in 301 s\n", ""), (lambda limit: fresh(0x10, "behaves"),) * 2,
                                 None)
        self.assertEqual(got, {0x10: [M(301.0, "agrees")]})

    def test_a_disagreement_is_recorded_with_no_time(self):
        got = self.run_recording(("  0x10: 230 s, peak 1 GB\n", ""), (lambda limit: fresh(0x10, "fail"),) * 2,
                                 240.0)
        self.assertEqual(got, {0x10: [M(None, "DISAGREES")]})

    def pr_rows(self, t, times_text, sample="0x10\n0x20\n0x30\n", changed="0x40\n", size=None, code=0):
        (t / "eq.csv").write_text(TABLE + "0x40,a3:x,behaves,13,\n0x50,a3:x,behaves,13,\n0x60,a3:x,tested,13,\n",
                                  encoding="utf-8")
        (t / "changed.txt").write_text(changed, encoding="utf-8")
        (t / "sample.txt").write_text(sample, encoding="utf-8")
        if times_text is not None:
            (t / "times.csv").write_text(times_text, encoding="utf-8")
        argv = ["equiv_audit.py", "pr-rows", "--version", "2.1.0", "--table", str(t / "eq.csv"), "--rows",
                str(t / "changed.txt"), "--sample", str(t / "sample.txt"), "--out", str(t / "rows.txt"),
                "--sampled-out", str(t / "sampled.txt"), "--times", str(t / "times.csv"), "--limit", "240"]
        if size is not None:
            argv += ["--sample-size", str(size)]
        out = io.StringIO()
        with mock.patch.object(sys, "argv", argv), redirect_stdout(out), mock.patch.dict(os.environ, PR7_ENV):
            self.assertEqual(equiv_audit.main(), code)
        if code:
            return None, None, out.getvalue()
        return ((t / "rows.txt").read_text(encoding="utf-8").split(),
                (t / "sampled.txt").read_text(encoding="utf-8").split(), out.getvalue())

    HEAD = "address,seconds,outcome,day,ref,event\n"

    def test_pr_rows_replaces_a_sampled_row_recorded_near_the_limit_with_the_next_of_the_order(self):
        with tempfile.TemporaryDirectory() as tmp:
            rows, sampled, text = self.pr_rows(
                Path(tmp), self.HEAD + f"0x30,230,agrees,{TODAY},refs/heads/main,workflow_dispatch\n"
                                       f"0x20,200,agrees,{TODAY},refs/heads/main,schedule\n"
                                       f"0x10,41,agrees,{TODAY},refs/heads/main,schedule\n",
                sample="0x30\n0x10\n0x20\n0x50\n0x60\n", size=3)
        self.assertEqual(sampled, ["0x10", "0x50", "0x60"])   # (the sample keeps its size)
        self.assertEqual(rows, ["0x10", "0x40", "0x50", "0x60"])
        self.assertIn(f"sampled row 0x30 passed over: main's last judge of it (workflow_dispatch, day {TODAY}) took "
                      "230 s", text)
        self.assertIn(f"sampled row 0x20 passed over: main's last judge of it (schedule, day {TODAY}) took 200 s", text)

    def test_pr_rows_fails_when_the_spares_run_out(self):
        # (blocker 1: fewer rows than --sample-size is a refusal, never a smaller or empty sample)
        with tempfile.TemporaryDirectory() as tmp:
            _, _, text = self.pr_rows(Path(tmp), self.HEAD + f"0x10,230,agrees,{TODAY},refs/heads/main,schedule\n",
                                      sample="0x10\n0x20\n", size=2, code=1)
        self.assertIn("only 1 sampled rows left of the 2 asked for", text)
        with tempfile.TemporaryDirectory() as tmp:
            _, _, text = self.pr_rows(Path(tmp), self.HEAD + f"0x10,230,agrees,{TODAY},refs/heads/main,schedule\n",
                                      sample="0x10\n", size=4, code=1)
        self.assertIn("only 0 sampled rows left", text)

    def test_pr_rows_ignores_a_pull_request_s_own_times(self):
        with tempfile.TemporaryDirectory() as tmp:
            _, sampled, _ = self.pr_rows(Path(tmp), self.HEAD + f"0x10,240,TIMED OUT,{TODAY},refs/heads/main,schedule\n"
                                                                f"0x20,230,agrees,{TODAY},refs/pull/7/merge,"
                                                                "pull_request\n",
                                         sample="0x10\n0x20\n0x30\n", size=2)
        self.assertEqual(sampled, ["0x10", "0x20"])

    def test_pr_rows_draws_a_row_that_disagreed_again(self):
        with tempfile.TemporaryDirectory() as tmp:
            _, sampled, _ = self.pr_rows(Path(tmp), self.HEAD + f"0x10,,DISAGREES,{TODAY - 2},refs/pull/7/merge,"
                                                                "pull_request\n"
                                                                f"0x10,230,agrees,{TODAY},refs/heads/main,schedule\n",
                                         sample="0x10\n0x20\n0x30\n", size=2)
        self.assertEqual(sampled, ["0x10", "0x20"])

    def test_pr_rows_refuses_a_limit_that_is_not_a_finite_positive_number(self):
        # (minor 4: float() takes "nan" and "inf", and nan <= 0 is false)
        with tempfile.TemporaryDirectory() as tmp:
            t = Path(tmp)
            for bad in ("nan", "NaN", "inf", "-inf", "0", "-5"):
                for cmd in (["pr-rows", "--version", "2.1.0", "--rows", str(t / "r.txt"), "--out", str(t / "o.txt"),
                             "--times", str(t / "times.csv")],
                            ["run", "--version", "2.1.0", "--times", str(t / "times.csv")]):
                    argv = ["equiv_audit.py", *cmd, f"--limit={bad}"]
                    with mock.patch.object(sys, "argv", argv), redirect_stdout(io.StringIO()), \
                            mock.patch("sys.stderr", io.StringIO()), \
                            mock.patch.object(equiv_audit, "run", lambda *a: self.fail("ran")):
                        with self.assertRaises(SystemExit) as e:
                            equiv_audit.main()
                    self.assertEqual(e.exception.code, 2, (bad, cmd[0]))
            self.assertFalse((t / "o.txt").exists())

    def test_the_workflow_refuses_a_nan_or_infinite_rejudge_limit(self):
        # (minor 4, the dispatch's own parse: [double]::TryParse takes NaN and Infinity)
        text = (Path(equiv_audit.ROOT) / ".github" / "workflows" / "check-local.yml").read_text(encoding="utf-8")
        line = next(x for x in text.splitlines() if "[double]::TryParse($env:LIMIT" in x)
        self.assertIn("[double]::IsNaN($sec)", line)
        self.assertIn("[double]::IsInfinity($sec)", line)
        self.assertIn("$sec -le 0", line)

    def test_pr_rows_never_leaves_out_a_changed_row(self):
        with tempfile.TemporaryDirectory() as tmp:
            # (0x40 is changed and recorded near the limit by main; a changed row also listed as sampled is not sampled)
            rows, sampled, _ = self.pr_rows(Path(tmp), self.HEAD + f"0x40,230,agrees,{TODAY},refs/heads/main,schedule\n",
                                            sample="0x10\n0x40\n", changed="0x40\n")
        self.assertEqual(rows, ["0x10", "0x40"])
        self.assertEqual(sampled, ["0x10"])

    def test_pr_rows_with_no_recorded_times_keeps_the_first_of_the_order(self):
        with tempfile.TemporaryDirectory() as tmp:
            rows, sampled, _ = self.pr_rows(Path(tmp), None, sample="0x30\n0x10\n0x20\n0x50\n", size=3)
        self.assertEqual(rows, ["0x10", "0x20", "0x30", "0x40"])
        self.assertEqual(sampled, ["0x10", "0x20", "0x30"])


class Order(unittest.TestCase):
    """`changed --sample-out` lists the seed's order, the sample first and its spares after."""

    def test_the_sample_is_the_order_s_first_rows_and_the_spares_follow(self):
        rows = {a: row(a, "behaves") for a in range(0x10, 0x10 + 40)}
        order = equiv_audit.sample_order(rows, rows, "abc:7")
        self.assertEqual(sorted(order), sorted(rows))
        self.assertEqual(equiv_audit.unchanged_sample(rows, rows, 4, "abc:7"), sorted(order[:4]))
        with tempfile.TemporaryDirectory() as tmp:
            t = Path(tmp)
            text = "address,digest,verdict,rules,detail\n" + "".join(
                f"{a:#x},a3:x,behaves,13,\n" for a in rows)
            (t / "b.csv").write_text(text, encoding="utf-8")
            argv = ["equiv_audit.py", "changed", "--base", str(t / "b.csv"), "--head", str(t / "b.csv"), "--out",
                    str(t / "r.txt"), "--tools-changed", "--seed", "abc:7", "--sample-out", str(t / "s.txt")]
            with mock.patch.object(sys, "argv", argv), mock.patch("builtins.print"):
                self.assertEqual(equiv_audit.main(), 0)
            self.assertEqual(equiv_audit.read_ordered(t / "s.txt"), order[:4 + equiv_audit.SPARE])

    def test_with_no_proof_tool_changed_the_order_is_empty(self):
        with tempfile.TemporaryDirectory() as tmp:
            t = Path(tmp)
            (t / "b.csv").write_text(TABLE, encoding="utf-8")
            argv = ["equiv_audit.py", "changed", "--base", str(t / "b.csv"), "--head", str(t / "b.csv"), "--out",
                    str(t / "r.txt"), "--sample-out", str(t / "s.txt")]
            with mock.patch.object(sys, "argv", argv), mock.patch("builtins.print"):
                self.assertEqual(equiv_audit.main(), 0)
            self.assertEqual((t / "s.txt").read_text(encoding="utf-8"), "")


if __name__ == "__main__":
    unittest.main()
