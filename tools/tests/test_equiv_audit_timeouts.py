"""tools/equiv_audit.py: a row stopped at the time limit is TIMED OUT, never a disagreement; still timed out after
pass 2 it fails the run when the pull request changed it and is a warning when it was only sampled; a limited run's
times are recorded, and pr-rows leaves out a sampled row recorded near the limit (#1241 and #1243, 2026-12-13; no
game files)."""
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
        self.assertIn("judge it by hand with no time limit: python tools/equiv_audit.py run --version 2.1.0 "
                      "--only 0x10", text)
        self.assertNotIn("DISAGREES       0x10", text)

    def test_a_sampled_row_still_timed_out_is_a_warning_only(self):
        behaviour = {0x10: (lambda a: stopped(a, "time", 240), lambda a: stopped(a, "time", 480)),
                     0x20: self.ok, 0x30: (lambda a: fresh(a, "tested"),) * 2}
        bad, _, text = self.run_audit(behaviour, sampled={0x10}, env={"GITHUB_ACTIONS": "true"})
        self.assertEqual(bad, 0)
        self.assertIn("::warning::0x10 (committed behaves) was stopped past 480 s in both passes; it is a sampled "
                      "row this pull request did not change", text)
        self.assertNotIn("::error::", text)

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
"""


class Times(unittest.TestCase):
    """(d) the times a limited run records, and the sampled rows pr-rows leaves out because of them."""

    def test_a_limited_run_s_log_gives_each_row_s_seconds(self):
        self.assertEqual(equiv_audit.log_times(LOG), {0x710119780c: (240.0, True), 0x71001ea0ec: (41.0, False),
                                                      0x7100001760: (199.0, False)})
        self.assertEqual(equiv_audit.log_times("equiv_test: nothing per function\n"), {})

    def test_a_newer_time_replaces_an_older_one(self):
        with tempfile.TemporaryDirectory() as tmp:
            path = Path(tmp) / "build" / "equiv-times.csv"
            equiv_audit.record_times(path, equiv_audit.log_times(LOG))
            equiv_audit.record_times(path, {0x710119780c: (301.0, False)})
            self.assertEqual(equiv_audit.read_times(path)[0x710119780c], (301.0, False))
            self.assertEqual(equiv_audit.read_times(path)[0x71001ea0ec], (41.0, False))
            self.assertFalse(path.with_name(path.name + ".tmp").exists())

    def test_an_unreadable_times_file_is_no_times(self):
        with tempfile.TemporaryDirectory() as tmp:
            path = Path(tmp) / "t.csv"
            path.write_text("address,seconds,timed_out\n0x10,abc,0\nnot,a,row\n0x20,12,0\n", encoding="utf-8")
            self.assertEqual(equiv_audit.read_times(path), {0x20: (12.0, False)})
            self.assertEqual(equiv_audit.read_times(Path(tmp) / "missing.csv"), {})

    def test_near_the_limit(self):
        times = {1: (191.0, False), 2: (192.0, False), 3: (240.0, True), 4: (10.0, True)}
        self.assertEqual(equiv_audit.near_limit(times, {1, 2, 3, 4, 5}, 240.0), [2, 3, 4])

    def test_run_records_each_limited_pass_s_times(self):
        with tempfile.TemporaryDirectory() as tmp:
            t = Path(tmp)
            table = t / "eq.csv"
            table.write_text("address,digest,verdict,rules,detail\n0x10,a3:x,behaves,13,\n", encoding="utf-8")
            times = t / "times.csv"

            def rejudge(version, only, work, json_path, budget, shard, python=None, limit=None):
                second = budget > 40
                verdict = fresh(0x10, "behaves") if second else stopped(0x10, "time", limit)
                json_path.write_text(json.dumps([verdict]), encoding="utf-8")
                json_path.with_suffix(".log").write_text(
                    "  0x10: 301 s, peak 3.1 GB\n" if second else "  0x10: limit: time (past 240 s; 3 GB)\n",
                    encoding="utf-8")
            with mock.patch.object(equiv_audit, "rejudge", rejudge), mock.patch("builtins.print"), \
                    mock.patch.object(equiv_audit, "missing_inputs", lambda version: []):
                self.assertEqual(equiv_audit.run("2.1.0", table, None, 1, t / "w", 40.0, 240.0, set(), times), 0)
            self.assertEqual(equiv_audit.read_times(times), {0x10: (301.0, False)})

    def test_an_unlimited_run_records_nothing(self):
        with tempfile.TemporaryDirectory() as tmp:
            t = Path(tmp)
            table = t / "eq.csv"
            table.write_text("address,digest,verdict,rules,detail\n0x10,a3:x,behaves,13,\n", encoding="utf-8")

            def rejudge(version, only, work, json_path, budget, shard, python=None):
                json_path.write_text(json.dumps([fresh(0x10, "behaves")]), encoding="utf-8")
                json_path.with_suffix(".log").write_text("  0x10: 301 s, peak 3.1 GB\n", encoding="utf-8")
            with mock.patch.object(equiv_audit, "rejudge", rejudge), mock.patch("builtins.print"), \
                    mock.patch.object(equiv_audit, "missing_inputs", lambda version: []):
                equiv_audit.run("2.1.0", table, None, 1, t / "w", 60.0, None, None, t / "times.csv")
            self.assertFalse((t / "times.csv").exists())

    def pr_rows(self, t, times_text, sample="0x10\n0x20\n0x30\n", changed="0x40\n"):
        (t / "eq.csv").write_text(TABLE + "0x40,a3:x,behaves,13,\n", encoding="utf-8")
        (t / "changed.txt").write_text(changed, encoding="utf-8")
        (t / "sample.txt").write_text(sample, encoding="utf-8")
        if times_text is not None:
            (t / "times.csv").write_text(times_text, encoding="utf-8")
        argv = ["equiv_audit.py", "pr-rows", "--version", "2.1.0", "--table", str(t / "eq.csv"), "--rows",
                str(t / "changed.txt"), "--sample", str(t / "sample.txt"), "--out", str(t / "rows.txt"),
                "--sampled-out", str(t / "sampled.txt"), "--times", str(t / "times.csv"), "--limit", "240"]
        out = io.StringIO()
        with mock.patch.object(sys, "argv", argv), redirect_stdout(out):
            self.assertEqual(equiv_audit.main(), 0)
        return ((t / "rows.txt").read_text(encoding="utf-8").split(),
                (t / "sampled.txt").read_text(encoding="utf-8").split(), out.getvalue())

    def test_pr_rows_leaves_out_a_sampled_row_recorded_near_the_limit(self):
        with tempfile.TemporaryDirectory() as tmp:
            rows, sampled, text = self.pr_rows(Path(tmp), "address,seconds,timed_out\n0x10,240,1\n0x20,200,0\n"
                                                          "0x30,41,0\n")
        self.assertEqual(rows, ["0x30", "0x40"])
        self.assertEqual(sampled, ["0x30"])
        self.assertIn("sampled row 0x10 left out: its last recorded judge was stopped past 240 s", text)
        self.assertIn("sampled row 0x20 left out: its last recorded judge took 200 s", text)

    def test_pr_rows_never_leaves_out_a_changed_row(self):
        with tempfile.TemporaryDirectory() as tmp:
            # (0x40 is changed and recorded as timed out; a changed row also listed as sampled is not sampled)
            rows, sampled, _ = self.pr_rows(Path(tmp), "address,seconds,timed_out\n0x40,240,1\n",
                                            sample="0x10\n0x40\n", changed="0x40\n")
        self.assertEqual(rows, ["0x10", "0x40"])
        self.assertEqual(sampled, ["0x10"])

    def test_pr_rows_with_no_recorded_times_keeps_the_whole_sample(self):
        with tempfile.TemporaryDirectory() as tmp:
            rows, sampled, _ = self.pr_rows(Path(tmp), None)
        self.assertEqual(rows, ["0x10", "0x20", "0x30", "0x40"])
        self.assertEqual(sampled, ["0x10", "0x20", "0x30"])


if __name__ == "__main__":
    unittest.main()
