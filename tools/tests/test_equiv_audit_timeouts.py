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
                                  {1: 41.0, 2: 240.0, 3: 230.0, 4: 230.0, 5: 12.0}, TODAY)
        self.assertEqual(got, {1: T(41.0, "agrees", TODAY), 2: T(240.0, "TIMED OUT", TODAY),
                               3: T(None, "DISAGREES", TODAY), 4: T(None, "not reproduced", TODAY),
                               5: T(12.0, "better", TODAY)})   # (6: no time line, as a cached row: left alone)

    def test_a_time_out_with_no_time_line_takes_the_detail_s_seconds(self):
        self.assertEqual(equiv_audit.timings([finding(1, "TIMED OUT", 480.0)], {}, TODAY),
                         {1: T(480.0, "TIMED OUT", TODAY)})

    def test_a_newer_entry_replaces_an_older_one_and_a_row_with_no_time_line_keeps_its_own(self):
        with tempfile.TemporaryDirectory() as tmp:
            path = Path(tmp) / "build" / "equiv-times.csv"
            equiv_audit.record(path, {1: T(240.0, "TIMED OUT", TODAY - 1), 2: T(41.0, "agrees", TODAY - 1)})
            equiv_audit.record(path, equiv_audit.timings([finding(1, "DISAGREES"), finding(2, "agrees")], {}, TODAY))
            self.assertEqual(equiv_audit.read_times(path), {1: T(None, "DISAGREES", TODAY),
                                                            2: T(41.0, "agrees", TODAY - 1)})
            self.assertFalse(path.with_name(path.name + ".tmp").exists())

    def test_an_unreadable_times_file_is_no_times(self):
        with tempfile.TemporaryDirectory() as tmp:
            path = Path(tmp) / "t.csv"
            path.write_text("address,seconds,outcome,day\n0x10,abc,agrees,1\nnot,a,row\n0x20,12,agrees,5\n"
                            "0x30,12,agrees,\n", encoding="utf-8")
            self.assertEqual(equiv_audit.read_times(path), {0x20: T(12.0, "agrees", 5)})
            self.assertEqual(equiv_audit.read_times(Path(tmp) / "missing.csv"), {})
            # (the first version's columns, address,seconds,timed_out: no row, so nothing passed over)
            path.write_text("address,seconds,timed_out\n0x10,240,1\n", encoding="utf-8")
            self.assertEqual(equiv_audit.read_times(path), {})

    def test_near_the_limit(self):
        times = {1: T(191.0, "agrees", TODAY), 2: T(192.0, "agrees", TODAY), 3: T(240.0, "TIMED OUT", TODAY),
                 4: T(10.0, "TIMED OUT", TODAY), 6: T(230.0, "better", TODAY)}
        self.assertEqual(equiv_audit.near_limit(times, {1, 2, 3, 4, 5, 6}, 240.0, TODAY), [2, 3, 4, 6])

    def test_a_row_that_last_disagreed_or_was_not_reproduced_is_never_passed_over(self):
        times = {1: T(None, "DISAGREES", TODAY), 2: T(None, "not reproduced", TODAY), 3: T(230.0, "DISAGREES", TODAY)}
        self.assertEqual(equiv_audit.near_limit(times, {1, 2, 3}, 240.0, TODAY), [])

    def test_an_entry_older_than_fourteen_days_no_longer_passes_a_row_over(self):
        times = {1: T(240.0, "TIMED OUT", TODAY - 14), 2: T(240.0, "TIMED OUT", TODAY - 15)}
        self.assertEqual(equiv_audit.near_limit(times, {1, 2}, 240.0, TODAY), [1])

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
            with mock.patch.object(equiv_audit, "rejudge", rejudge), mock.patch("builtins.print"), \
                    mock.patch.object(equiv_audit, "missing_inputs", lambda version: []):
                equiv_audit.run("2.1.0", table, None, 1, t / "w", 40.0 if limit else 60.0, limit, set(), times)
            return equiv_audit.read_times(times)

    def test_run_records_each_pass_s_times(self):
        got = self.run_recording(("  0x10: limit: time (past 240 s; 3 GB)\n", "  0x10: 301 s, peak 3.1 GB\n"),
                                 (lambda limit: stopped(0x10, "time", limit), lambda limit: fresh(0x10, "behaves")),
                                 240.0)
        self.assertEqual(got, {0x10: T(301.0, "agrees", TODAY)})

    def test_an_unlimited_run_records_its_times_too(self):
        # (the nightly half and the dispatch: equiv_test.py prints "judged in" when it runs unsupervised)
        got = self.run_recording(("  0x10: judged in 301 s\n", ""), (lambda limit: fresh(0x10, "behaves"),) * 2,
                                 None)
        self.assertEqual(got, {0x10: T(301.0, "agrees", TODAY)})

    def test_a_disagreement_is_recorded_with_no_time(self):
        got = self.run_recording(("  0x10: 230 s, peak 1 GB\n", ""), (lambda limit: fresh(0x10, "fail"),) * 2,
                                 240.0)
        self.assertEqual(got, {0x10: T(None, "DISAGREES", TODAY)})

    def pr_rows(self, t, times_text, sample="0x10\n0x20\n0x30\n", changed="0x40\n", size=None):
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
        with mock.patch.object(sys, "argv", argv), redirect_stdout(out):
            self.assertEqual(equiv_audit.main(), 0)
        return ((t / "rows.txt").read_text(encoding="utf-8").split(),
                (t / "sampled.txt").read_text(encoding="utf-8").split(), out.getvalue())

    def test_pr_rows_replaces_a_sampled_row_recorded_near_the_limit_with_the_next_of_the_order(self):
        with tempfile.TemporaryDirectory() as tmp:
            rows, sampled, text = self.pr_rows(
                Path(tmp), f"address,seconds,outcome,day\n0x30,240,TIMED OUT,{TODAY}\n0x20,200,agrees,{TODAY}\n"
                           f"0x10,41,agrees,{TODAY}\n", sample="0x30\n0x10\n0x20\n0x50\n0x60\n", size=3)
        self.assertEqual(sampled, ["0x10", "0x50", "0x60"])   # (the sample keeps its size)
        self.assertEqual(rows, ["0x10", "0x40", "0x50", "0x60"])
        self.assertIn("sampled row 0x30 passed over: its last recorded judge was stopped past 240 s", text)
        self.assertIn("sampled row 0x20 passed over: its last recorded judge took 200 s", text)

    def test_pr_rows_says_so_when_the_spares_run_out(self):
        with tempfile.TemporaryDirectory() as tmp:
            _, sampled, text = self.pr_rows(Path(tmp), f"address,seconds,outcome,day\n0x10,240,TIMED OUT,{TODAY}\n",
                                            sample="0x10\n0x20\n", size=2)
        self.assertEqual(sampled, ["0x20"])
        self.assertIn("only 1 sampled rows left", text)

    def test_pr_rows_draws_a_row_that_last_disagreed_again(self):
        with tempfile.TemporaryDirectory() as tmp:
            _, sampled, _ = self.pr_rows(Path(tmp), f"address,seconds,outcome,day\n0x10,,DISAGREES,{TODAY}\n",
                                         sample="0x10\n0x20\n0x30\n", size=2)
        self.assertEqual(sampled, ["0x10", "0x20"])

    def test_pr_rows_never_leaves_out_a_changed_row(self):
        with tempfile.TemporaryDirectory() as tmp:
            # (0x40 is changed and recorded as timed out; a changed row also listed as sampled is not sampled)
            rows, sampled, _ = self.pr_rows(Path(tmp), f"address,seconds,outcome,day\n0x40,240,TIMED OUT,{TODAY}\n",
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
