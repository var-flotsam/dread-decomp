"""tools/batch/lean/: the escalation line of a one-model run (#1184): a --model sonnet run gives a Sonnet non-match
that came close one Opus job only when prepare.py set the line; the model recorded in try.py's count; outcomes.py's
Models table. Synthetic queues and attempt logs only (no agents, no game data)."""
import contextlib
import io
import itertools
import json
import tempfile
import unittest
from pathlib import Path
from unittest import mock

from tools.tests import _path  # noqa: F401
from tools.tests import test_batch_lean as base

coord, grader, load = base.coord, base.grader, base.load
entry, attempt, counted, running = base.entry, base.attempt, base.counted, base.running

LINE = {"at": 80, "budget": 2}


def main_plan(e, cfg):
    """coord.plan() as it was on main before the escalation line (9cf9a16fd), kept here as the reference the defaults
    are held to."""
    if cfg.get("model"):
        return None if e["attempts"] else (cfg["model"], cfg.get("budget", 3))
    if not e["attempts"]:
        return ("sonnet", 2) if e["prior"] or e["tier"] == "small" else ("sonnet", 3)
    last = e["attempts"][-1]
    if last["outcome"] in coord.STATUS:
        return None
    best = coord.counted_best(last)
    if (len(e["attempts"]) == 1 and last["model"] == "sonnet" and best is not None
            and best >= float(cfg.get("retry_at", coord.RETRY_AT))):
        return "opus", 2
    return None


def entries():
    """Queue entries of every shape plan() tells apart: tier, prior, and up to two closed jobs of either model,
    each counted or not, by outcome and best."""
    jobs = [None]
    for outcome, best, model in itertools.product(("match", "registers", "order", "minor", "differs", "skipped"),
                                                  (0, 40, 75, 80, 95), ("sonnet", "opus")):
        jobs += [attempt(outcome, best, model), counted(outcome, best, model)]
    out = []
    for tier, prior in itertools.product(("small", "large"), (None, {"best": 40, "blocker": ""})):
        out.append(entry(tier, prior))
        for j in jobs[1:]:
            out.append(entry(tier, prior, [j]))
            out.append(entry(tier, prior, [counted("differs", 85), j]))
    return out


class DefaultsChangeNothing(unittest.TestCase):
    """With no escalation line, every queue entry gets the job it got before, in either recipe."""

    CONFIGS = ({}, {"retry_at": 50}, {"retry_at": 90}, {"model": "sonnet", "budget": 3},
               {"model": "sonnet", "budget": 6}, {"model": "opus", "budget": 3})

    def test_plan_is_main_s_plan_without_the_line(self):
        es = entries()
        self.assertGreater(len(es), 500)
        for cfg in self.CONFIGS:
            for e in es:
                self.assertEqual(coord.plan(e, cfg), main_plan(e, cfg), (cfg, e["tier"], e["attempts"]))

    def test_a_malformed_line_is_no_line(self):
        for bad in (None, {}, "x", {"at": 80}, {"budget": 2}, {"at": 0, "budget": 2}, {"at": 101, "budget": 2},
                    {"at": 80, "budget": 0}, {"at": "near", "budget": 2}):
            self.assertIsNone(coord.escalation({"escalate": bad}))
            cfg = {"model": "sonnet", "budget": 3, "escalate": bad}
            for e in entries():
                self.assertEqual(coord.plan(e, cfg), main_plan(e, cfg))

    def test_the_tiered_recipe_ignores_the_line(self):
        # the line is for one-model runs: the tiered recipe keeps its own retry_at
        for e in entries():
            self.assertEqual(coord.plan(e, {"escalate": LINE}), main_plan(e, {}))

    def test_an_opus_run_never_escalates(self):
        cfg = {"model": "opus", "budget": 3, "escalate": LINE}
        for e in entries():
            self.assertEqual(coord.plan(e, cfg), main_plan(e, cfg))


class Escalation(unittest.TestCase):
    CFG = {"model": "sonnet", "budget": 3, "escalate": LINE}

    def test_the_first_job_is_the_run_s_model_and_budget(self):
        self.assertEqual(coord.plan(entry("large"), self.CFG), ("sonnet", 3))
        self.assertEqual(coord.plan(entry(prior={"best": 90, "blocker": ""}), self.CFG), ("sonnet", 3))

    def test_a_close_sonnet_non_match_gets_one_opus_job_of_the_line_s_budget(self):
        self.assertEqual(coord.plan(entry(attempts=[counted("differs", 80)]), self.CFG), ("opus", 2))
        self.assertEqual(coord.plan(entry(attempts=[counted("differs", 95)]),
                                    dict(self.CFG, escalate={"at": 90, "budget": 4})), ("opus", 4))

    def test_under_the_line_it_ends(self):
        self.assertIsNone(coord.plan(entry(attempts=[counted("differs", 79.9)]), self.CFG))

    def test_a_match_or_a_registers_only_result_ends_however_close(self):
        for outcome in ("match", "registers", "order", "minor"):
            self.assertIsNone(coord.plan(entry(attempts=[counted(outcome, 99)]), self.CFG))

    def test_one_escalation_at_most(self):
        e = entry(attempts=[counted("differs", 90), counted("differs", 95, "opus")])
        self.assertIsNone(coord.plan(e, self.CFG))

    def test_the_best_is_the_kit_s_count_not_the_worker_s_word(self):
        said_more = dict(attempt("differs", 99), graded=[40.0, 50.0])
        said_less = dict(attempt("differs", 10), graded=[30.0, 85.0])
        self.assertIsNone(coord.plan(entry(attempts=[said_more]), self.CFG))
        self.assertEqual(coord.plan(entry(attempts=[said_less]), self.CFG), ("opus", 2))
        self.assertIsNone(coord.plan(entry(attempts=[attempt("differs", 99)]), self.CFG))   # never counted

    def test_fold_queues_the_escalation_and_wave_hands_it_out_on_opus(self):
        e = dict(entry(), status="running", running_model="sonnet", unit=7)
        state = {"graded": [{"score": 60.0, "match": False}, {"score": 84.0, "match": False}], "budget": 3}
        with tempfile.TemporaryDirectory() as tmp, mock.patch.object(coord, "CFG", self.CFG), \
                mock.patch.object(coord, "OUT", Path(tmp)):
            coord.fold(e, {"addr": e["addr"], "outcome": "differs", "best": 84}, state)
            self.assertEqual(e["status"], "queued")
            jobs = coord.wave([e], 8)
        self.assertEqual([(j["model"], j["addrs"]) for j in jobs], [("opus", [e["addr"]])])
        self.assertEqual((e["running_model"], e["budget"]), ("opus", 2))
        self.assertIn("Attempt budget: 2.", jobs[0]["prompt"])

    def test_a_forged_count_in_the_result_file_buys_nothing(self):
        # the worker writes try.py's keys into its own result file, and try.py counted nothing: fold() drops them, so
        # neither this escalation nor the tiered recipe's retry is bought on them
        forged = {"outcome": "differs", "best": 10, "graded": [99.0], "matched_on": 1, "budget": 9,
                  "ended_early": {"after": 1}}
        for cfg in (self.CFG, {}):
            e = dict(entry(), status="running", running_model="sonnet")
            with tempfile.TemporaryDirectory() as tmp, mock.patch.object(coord, "CFG", cfg), \
                    mock.patch.object(coord, "OUT", Path(tmp)):
                coord.fold(e, dict(forged))
            self.assertEqual(e["status"], "failed", cfg)
            self.assertFalse(set(coord.COUNTED) & set(e["attempts"][-1]), cfg)

    def test_a_forged_count_gives_way_to_try_py_s(self):
        e = dict(entry(), status="running", running_model="sonnet")
        state = {"graded": [{"score": 30.0, "match": False}], "budget": 3}
        with mock.patch.object(coord, "CFG", self.CFG):
            coord.fold(e, {"outcome": "differs", "best": 10, "graded": [99.0], "matched_on": 1, "budget": 9,
                           "ended_early": {"after": 1}}, state)
        last = e["attempts"][-1]
        self.assertEqual((last["graded"], last["matched_on"], last["budget"]), ([30.0], None, 3))
        self.assertNotIn("ended_early", last)
        self.assertEqual(e["status"], "failed")

    def test_a_result_with_no_outcome_never_escalates(self):
        no_outcome = {k: v for k, v in counted("differs", 95).items() if k != "outcome"}
        self.assertIsNone(coord.plan(entry(attempts=[no_outcome]), self.CFG))
        self.assertIsNone(coord.plan(entry(attempts=[dict(counted("differs", 95), outcome=None)]), self.CFG))

    def test_a_job_the_early_stop_ended_never_escalates(self):
        # an early-stop line at or above the escalation line: the stopped job's best may still reach --escalate-at
        ended = dict(counted("differs", 85), ended_early={"after": 2, "best": 85, "under": 90})
        self.assertIsNone(coord.plan(entry(attempts=[ended]), self.CFG))
        e = dict(entry(), status="running", running_model="sonnet")
        state = {"graded": [{"score": 80.0, "match": False}, {"score": 85.0, "match": False}], "budget": 3,
                 "ended_early": {"after": 2, "best": 85.0, "under": 90}}
        with mock.patch.object(coord, "CFG", self.CFG):
            coord.fold(e, {"outcome": "differs", "best": 85}, state)
        self.assertEqual(e["status"], "failed")

    def test_without_the_line_fold_finishes_the_function(self):
        e = dict(entry(), status="running", running_model="sonnet")
        state = {"graded": [{"score": 84.0, "match": False}], "budget": 3}
        with mock.patch.object(coord, "CFG", {"model": "sonnet", "budget": 3}):
            coord.fold(e, {"addr": e["addr"], "outcome": "differs", "best": 84}, state)
        self.assertEqual(e["status"], "failed")


class ModelInTheCount(unittest.TestCase):
    def test_try_py_records_the_job_s_model(self):
        with tempfile.TemporaryDirectory() as tmp:
            out = Path(tmp)
            e = dict(running(), running_model="sonnet")
            state, path = grader.load_state(e, out, cfg={})
            self.assertEqual(state["model"], "sonnet")
            grader.count(state, base.DIFFERS, 1)
            path.parent.mkdir(parents=True)
            path.write_text(json.dumps(state), encoding="utf-8")
            # the next job of the function, on Opus, starts a count of its own with its own model
            later = dict(running(budget=2, attempts=[counted("differs", 88)]), running_model="opus")
            fresh, _ = grader.load_state(later, out, cfg={})
            self.assertEqual((fresh["model"], fresh["graded"], fresh["job"]), ("opus", [], 1))

    def test_the_count_is_otherwise_unchanged(self):
        e = running()
        with tempfile.TemporaryDirectory() as tmp:
            a, _ = grader.load_state(e, Path(tmp), cfg={})
            b, _ = grader.load_state(dict(e, running_model="sonnet"), Path(tmp), cfg={})
        self.assertIsNone(a["model"])
        self.assertEqual({k: v for k, v in a.items() if k != "model"}, {k: v for k, v in b.items() if k != "model"})
        self.assertEqual(grader.count(a, base.DIFFERS, 1), grader.count(b, base.DIFFERS, 1))


class ModelsTable(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.o = load("outcomes")

    def test_a_count_alone_gives_its_model(self):
        states = [{"addr": "c", "job": 0, "model": "sonnet", "graded": [{"score": 10, "match": False}]},
                  {"addr": "d", "job": 0, "graded": [{"score": 10, "match": False}]}]   # an older try.py's count
        queue = [{"addr": "e", "attempts": [{"model": "opus", "graded": [50]}]}]
        states.append({"addr": "e", "job": 0, "model": "sonnet", "graded": [{"score": 50, "match": False}]})
        jobs = self.o.jobs_of("r", queue, states)
        self.assertEqual([(j["addr"], j["model"]) for j in jobs], [("c", "sonnet"), ("d", "?"), ("e", "opus")])

    def test_models_counts_jobs_matches_and_attempts(self):
        jobs = [{"model": "sonnet", "scores": [10, 20], "matched_on": None},
                {"model": "sonnet", "scores": [100], "matched_on": 1},
                {"model": "sonnet", "scores": [30, 40, 50], "matched_on": None, "ended_early": True},
                {"model": "opus", "scores": [80, 100], "matched_on": 2}]
        self.assertEqual(self.o.models(jobs), [
            {"model": "opus", "jobs": 1, "matched": 1, "attempts": 2, "rate": 1.0, "attempts_per_match": 2.0},
            {"model": "sonnet", "jobs": 3, "matched": 1, "attempts": 6, "rate": 0.333, "attempts_per_match": 6.0}])
        self.assertEqual(self.o.models([{"model": "opus", "scores": [5], "matched_on": None}])[0]["attempts_per_match"],
                         None)

    def test_retry_reads_the_kit_s_count_before_the_worker_s_word(self):
        entries = [{"attempts": [dict(attempt("differs", 99), graded=[40, 50])]},     # counted: 50
                   {"attempts": [dict(attempt("differs", 10), graded=[30, 85]),       # counted: 85
                                 dict(attempt("match", 100, "opus"), graded=[100])]}]
        self.assertEqual(self.o.retry(entries), [
            {"best": "40-60", "sonnet_non_matches": 1, "opus_retries": 0, "retry_matched": 0},
            {"best": "80-90", "sonnet_non_matches": 1, "opus_retries": 1, "retry_matched": 1}])

    def test_the_report_prints_the_models_whatever_model_is_picked(self):
        with tempfile.TemporaryDirectory() as d:
            (Path(d) / "queue.json").write_text(json.dumps([
                {"addr": "a", "status": "matched", "attempts": [
                    {"model": "sonnet", "graded": [70, 82], "outcome": "differs", "best": 82},
                    {"model": "opus", "graded": [100], "outcome": "match", "best": 100, "matched_on": 1}]}]),
                encoding="utf-8")
            with contextlib.redirect_stdout(io.StringIO()) as out:
                self.o.main([d, "--model", "opus"])
            r = self.o.report([d], "opus")
        text = out.getvalue()
        self.assertIn("Models: jobs try.py counted, by model", text)
        self.assertEqual([(m["model"], m["jobs"], m["matched"]) for m in r["models"]],
                         [("opus", 1, 1), ("sonnet", 1, 0)])
        self.assertEqual(r["jobs"], 1)   # the early-stop tables still take --model's jobs only


class PrepareOptions(unittest.TestCase):
    """prepare.py main() carries the line as it carries the early stop: both options or neither, into config.json."""

    FUNCS, LINED = base.PrepareMain.FUNCS, base.PrepareMain.LINED

    def run_main(self, *argv):
        return base.PrepareMain.run_main(self, *argv)

    def test_off_unless_given(self):
        for argv in ((), ("--model", "sonnet"), ("--model", "sonnet", "--budget", "6")):
            _, cfg, _, _ = self.run_main(*argv)
            self.assertNotIn("escalate", cfg)

    def test_both_options_record_the_line(self):
        _, cfg, _, _ = self.run_main("--model", "sonnet", "--escalate-at", "80", "--escalate-budget", "2")
        self.assertEqual(cfg["escalate"], {"at": 80.0, "budget": 2})
        self.assertEqual(coord.escalation(cfg), {"at": 80.0, "budget": 2})

    def test_one_without_the_other_is_refused(self):
        for argv in (("--escalate-at", "80"), ("--escalate-budget", "2")):
            with self.assertRaises(SystemExit) as stop:
                self.run_main("--model", "sonnet", *argv)
            self.assertIn("go together", str(stop.exception.code))

    def test_only_a_sonnet_run_takes_it(self):
        for argv in ((), ("--model", "opus")):
            with self.assertRaises(SystemExit) as stop:
                self.run_main(*argv, "--escalate-at", "80", "--escalate-budget", "2")
            self.assertIn("goes with --model sonnet", str(stop.exception.code))

    def test_a_line_out_of_range_is_refused(self):
        for at, budget in (("0", "2"), ("101", "2"), ("80", "0")):
            with self.assertRaises(SystemExit):
                self.run_main("--model", "sonnet", "--escalate-at", at, "--escalate-budget", budget)


if __name__ == "__main__":
    unittest.main()
