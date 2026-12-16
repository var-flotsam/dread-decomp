"""tools/equiv_audit.py: which fresh verdict disagrees with a committed one, which is only "not reproduced", and
which rows a pull request's run judges (no game files)."""
import csv
import io
import json
import sys
import tempfile
import unittest
from contextlib import redirect_stdout
from pathlib import Path
from unittest import mock

from tools.tests import _path  # noqa: F401
import equiv_audit


def row(a, verdict, digest="a2:x"):
    return {"address": f"{a:#x}", "digest": digest, "verdict": verdict, "rules": "11", "detail": ""}


def fresh(a, verdict, digest="a2:x"):
    return {"file": "src/x.cpp", "address": f"{a:#x}", "digest": digest, "verdict": verdict, "detail": "d"}


class Compare(unittest.TestCase):
    def outcome(self, committed, new, final=False):
        table = {1: row(1, committed)}
        got = {1: fresh(1, new)} if new else {}
        return equiv_audit.compare(table, got, [1], final)[0].outcome

    def test_the_same_or_a_better_verdict_agrees(self):
        self.assertEqual(self.outcome("proved", "proved"), "agrees")
        self.assertEqual(self.outcome("tested", "behaves"), "agrees")      # (tested and behaves rank alike)
        self.assertEqual(self.outcome("tested", "proved"), "better")
        self.assertEqual(self.outcome("behaves", "proved"), "better")

    def test_a_worse_verdict_disagrees(self):
        for committed, new in (("proved", "tested"), ("proved", "inconclusive"), ("proved", "fail"),
                               ("proved", "contradiction"), ("tested", "fail"), ("behaves", "not registers"),
                               ("behaves", "contradiction")):
            self.assertEqual(self.outcome(committed, new), "DISAGREES", (committed, new))

    def test_a_proof_whose_cross_check_stopped_is_still_a_proof(self):
        table = {1: row(1, "proved")}
        o = {**fresh(1, "proved"), "detail": "walk: ...; cross-check not completed: memory"}
        self.assertEqual(equiv_audit.compare(table, {1: o}, [1])[0].outcome, "agrees")

    def test_an_inconclusive_tested_or_behaves_row_is_not_reproduced_until_the_second_pass(self):
        self.assertEqual(self.outcome("tested", "inconclusive"), "not reproduced")
        self.assertEqual(self.outcome("behaves", "inconclusive"), "not reproduced")
        self.assertEqual(self.outcome("behaves", "inconclusive", final=True), "DISAGREES")

    def test_no_fresh_verdict_is_not_reproduced_for_any_claim(self):
        for committed in ("proved", "tested", "behaves"):
            self.assertEqual(self.outcome(committed, None), "not reproduced")
            self.assertEqual(self.outcome(committed, None, final=True), "DISAGREES")

    def test_rows_that_claim_nothing_are_not_compared(self):
        table = {1: row(1, "inconclusive"), 2: row(2, "fail"), 3: row(3, "proved")}
        self.assertEqual(equiv_audit.targets(table), [3])
        self.assertEqual([f.address for f in equiv_audit.compare(table, {}, [1, 2, 3])], [3])

    def test_another_digest_is_a_note_not_a_disagreement(self):
        f = equiv_audit.compare({1: row(1, "proved")}, {1: fresh(1, "proved", "a2:y")}, [1])[0]
        self.assertEqual((f.outcome, f.stale), ("agrees", True))

    def test_targets_follow_equiv_test_s_only_and_shard(self):
        table = {a: row(a, "proved" if a % 2 else "inconclusive") for a in range(1, 9)}
        # equiv_test.py --rejudge --shard 1/2: every second row of the sorted table from the first, then the claims
        self.assertEqual(equiv_audit.targets(table, shard=(1, 2)), [1, 3, 5, 7])
        self.assertEqual(equiv_audit.targets(table, shard=(2, 2)), [])
        self.assertEqual(equiv_audit.targets(table, only={3, 4, 5}, shard=(2, 2)), [])   # [3, 4, 5][1::2] = [4]
        self.assertEqual(equiv_audit.targets(table, only={3, 4, 5}, shard=(1, 2)), [3, 5])

    def test_the_command_exits_1_on_a_disagreement(self):
        with tempfile.TemporaryDirectory() as tmp:
            t = Path(tmp)
            table = t / "eq.csv"
            table.write_text("address,digest,verdict,rules,detail\n0x7100000100,a2:x,proved,11,\n"
                             "0x7100000200,a2:x,tested,11,\n", encoding="utf-8")
            good, bad = t / "good.json", t / "bad.json"
            good.write_text(json.dumps([fresh(0x7100000100, "proved"), fresh(0x7100000200, "tested")]), encoding="utf-8")
            bad.write_text(json.dumps([fresh(0x7100000100, "tested"), fresh(0x7100000200, "tested")]), encoding="utf-8")
            for path, rc in ((good, 0), (bad, 1)):
                argv = ["equiv_audit.py", "compare", "--table", str(table), "--json", str(path)]
                with mock.patch("sys.argv", argv), mock.patch("builtins.print"):
                    self.assertEqual(equiv_audit.main(), rc)


class Fresh(unittest.TestCase):
    def test_a_stopped_run_s_jsonl_is_read_and_a_half_line_skipped(self):
        with tempfile.TemporaryDirectory() as tmp:
            out = Path(tmp) / "rj.json"   # (never written: the run stopped)
            out.with_suffix(".jsonl").write_text(json.dumps(fresh(0x10, "proved")) + "\n{\"address\": \"0x2",
                                                 encoding="utf-8")
            self.assertEqual(list(equiv_audit.read_fresh([out])), [0x10])

    def test_a_later_file_wins(self):
        with tempfile.TemporaryDirectory() as tmp:
            a, b = Path(tmp) / "a.json", Path(tmp) / "b.json"
            a.write_text(json.dumps([fresh(0x10, "inconclusive")]), encoding="utf-8")
            b.write_text(json.dumps([fresh(0x10, "tested")]), encoding="utf-8")
            self.assertEqual(equiv_audit.read_fresh([a, b])[0x10]["verdict"], "tested")


class Changed(unittest.TestCase):
    def test_added_and_changed_claims_only(self):
        base = {1: row(1, "proved"), 2: row(2, "tested"), 3: row(3, "proved")}
        head = {1: row(1, "proved"), 2: row(2, "tested", "a2:new"), 3: row(3, "inconclusive"), 4: row(4, "behaves")}
        self.assertEqual(equiv_audit.changed(base, head), ([2, 4], []))

    def test_changed_is_not_capped(self):
        head = {a: row(a, "proved") for a in range(0x7100000000, 0x7100000000 + 100 * 16, 16)}
        self.assertEqual(len(equiv_audit.changed({}, head)[0]), 100)

    def test_the_timeouts_grow_with_the_rows_and_the_job_s_never_falls_under_390(self):
        # (no cap since 2026-12-15: 12 minutes a row at its worst, 240 s in pass 1 and 480 in pass 2)
        self.assertEqual(equiv_audit.timeouts(0), (30, 390))
        self.assertEqual(equiv_audit.timeouts(16), (30 + 192, 180 + 30 + 192))   # (the old cap: 210 and 390)
        self.assertEqual(equiv_audit.timeouts(100), (30 + 1200, 180 + 30 + 1200))
        self.assertEqual(equiv_audit.timeouts(1, limit=250), (30 + 13, 390))        # (rounded up)

    def test_changed_writes_the_timeouts_for_the_rows_it_lists(self):
        base = {1: row(1, "proved", "a2:old")}
        head = {1: row(1, "proved", "a3:new"), 2: row(2, "tested"), 3: row(3, "proved"), 4: row(4, "proved")}
        with tempfile.TemporaryDirectory() as tmp:
            t = Path(tmp)
            with open(t / "b.csv", "w", newline="", encoding="utf-8") as f, \
                    open(t / "h.csv", "w", newline="", encoding="utf-8") as g:
                for fh, table in ((f, base), (g, head)):
                    w = csv.DictWriter(fh, fieldnames=list(row(0, "proved")))
                    w.writeheader()
                    w.writerows(table.values())
            for extra, n in (([], 4), (["--tools-changed", "--seed", "s:1"], 4 + equiv_audit.SAMPLE)):
                argv = ["equiv_audit.py", "changed", "--base", str(t / "b.csv"), "--head", str(t / "h.csv"),
                        "--timeouts-out", str(t / "out" / "timeouts.txt"), *extra]
                with mock.patch.object(sys, "argv", argv), redirect_stdout(io.StringIO()):
                    self.assertEqual(equiv_audit.main(), 0)
                step, job = equiv_audit.timeouts(n)
                self.assertEqual((t / "out" / "timeouts.txt").read_text(encoding="utf-8"),
                                 f"minutes={step}\njob_minutes={job}\n", extra)

    def test_a_missing_base_table_is_empty(self):
        self.assertEqual(equiv_audit.read_table(Path("does/not/exist.csv")), {})


class Run(unittest.TestCase):
    """`run`: pass 1, then the rows not reproduced once more with twice the budget."""

    def test_a_row_not_reproduced_gets_a_second_pass_with_twice_the_budget(self):
        calls = []
        with tempfile.TemporaryDirectory() as tmp:
            t = Path(tmp)
            table = t / "eq.csv"
            table.write_text("address,digest,verdict,rules,detail\n0x10,a2:x,proved,11,\n0x20,a2:x,behaves,11,\n"
                             "0x30,a2:x,tested,11,\n", encoding="utf-8")

            def rejudge(version, only, work, json_path, budget, shard, python=None):
                listed = only.read_text(encoding="utf-8").split()
                calls.append((sorted(listed), budget, shard))
                second = budget > equiv_audit.BUDGET
                verdicts = {"0x10": "proved", "0x20": "behaves" if second else "inconclusive",
                            "0x30": "inconclusive"}
                mine = [a for a in sorted(listed, key=lambda x: int(x, 16))]
                if shard:
                    mine = mine[shard[0] - 1::shard[1]]
                json_path.write_text(json.dumps([fresh(int(a, 16), verdicts[a]) for a in mine]), encoding="utf-8")
            with mock.patch.object(equiv_audit, "rejudge", rejudge), mock.patch("builtins.print"), \
                    mock.patch.object(equiv_audit, "missing_inputs", lambda version: []):
                bad = equiv_audit.run("2.1.0", table, None, 2, t / "work", equiv_audit.BUDGET)
        self.assertEqual(calls[0][2], (1, 2))
        self.assertEqual(calls[1][2], (2, 2))
        self.assertEqual(calls[2], (["0x20", "0x30"], 2 * equiv_audit.BUDGET, None))
        self.assertEqual(bad, 1)   # 0x30 is still inconclusive with twice the budget; 0x20 is reproduced

    def test_the_rows_reproduced_are_listed_after_each_pass(self):
        """--agreed-out (tools/ci_records.py records them): the rows judged again at least as well, on the code
        their digest names; never a row not reproduced, a disagreement or one whose fresh digest is another's."""
        seen = []
        with tempfile.TemporaryDirectory() as tmp:
            t = Path(tmp)
            table = t / "eq.csv"
            table.write_text("address,digest,verdict,rules,detail\n0x10,a2:x,proved,11,\n0x20,a2:x,behaves,11,\n"
                             "0x30,a2:x,tested,11,\n0x40,a2:x,tested,11,\n0x50,a2:x,proved,11,\n", encoding="utf-8")
            out = t / "agreed.txt"
            out.write_text("0x999\n", encoding="utf-8")     # an earlier run's list on the runner

            def rejudge(version, only, work, json_path, budget, shard, python=None):
                seen.append(out.read_text(encoding="utf-8").splitlines())
                second = budget > equiv_audit.BUDGET
                verdicts = {"0x10": "proved", "0x20": "behaves" if second else "inconclusive",
                            "0x30": "inconclusive", "0x40": "proved", "0x50": "tested"}
                entries = [fresh(int(a, 16), verdicts[a]) for a in only.read_text(encoding="utf-8").split()]
                for e in entries:
                    if e["address"] == "0x40":
                        e["digest"] = "a2:other"             # better, but of other code than the row's
                json_path.write_text(json.dumps(entries), encoding="utf-8")
            with mock.patch.object(equiv_audit, "rejudge", rejudge), mock.patch("builtins.print"), \
                    mock.patch.object(equiv_audit, "missing_inputs", lambda version: []):
                bad = equiv_audit.run("2.1.0", table, None, 1, t / "work", equiv_audit.BUDGET, agreed_out=out)
            listed = out.read_text(encoding="utf-8").splitlines()
        # (each line names the source the row was judged from: tools/ci_records.py keys tested and behaves rows on it)
        self.assertEqual(seen, [[], ["0x10 src/x.cpp"]])   # emptied before pass 1; pass 1's rows there before pass 2
        self.assertEqual(listed, ["0x10 src/x.cpp", "0x20 src/x.cpp"])   # 0x20 reproduced in pass 2; 0x30 not,
        # 0x40 stale, 0x50 worse
        self.assertEqual(bad, 2)                    # 0x30 and 0x50

    def test_no_claim_leaves_an_empty_list(self):
        with tempfile.TemporaryDirectory() as tmp:
            t = Path(tmp)
            table = t / "eq.csv"
            table.write_text("address,digest,verdict,rules,detail\n0x10,a2:x,proved,11,\n", encoding="utf-8")
            out = t / "agreed.txt"
            out.write_text("0x10\n", encoding="utf-8")
            with mock.patch("builtins.print"):
                self.assertEqual(equiv_audit.run("2.1.0", table, set(), 1, t / "w", 60.0, agreed_out=out), 0)
            self.assertEqual(out.read_text(encoding="utf-8"), "")

    def test_a_missing_input_fails_before_anything_is_judged(self):
        with tempfile.TemporaryDirectory() as tmp:
            table = Path(tmp) / "eq.csv"
            table.write_text("address,digest,verdict,rules,detail\n0x10,a2:x,proved,11,\n", encoding="utf-8")
            judged = []
            with mock.patch.object(equiv_audit, "rejudge", lambda *a, **k: judged.append(a)), \
                    mock.patch("builtins.print"), \
                    mock.patch.object(equiv_audit, "missing_inputs", lambda version: ["build/port/pcode_cache.pickle"]):
                self.assertEqual(equiv_audit.run("2.1.0", table, None, 1, Path(tmp) / "w", 60.0), 1)
            self.assertEqual(judged, [])


if __name__ == "__main__":
    unittest.main()
