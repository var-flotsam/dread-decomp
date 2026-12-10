"""tools/merge_ready.py: the coordinator's merge decision (.claude/skills/dread-merge/merge.sh), on synthetic
`gh pr view --json` output. It must never say MERGE unless policy, compile and check finished on the head and the
state is CLEAN, and a skip counts only with --allow-skip (a compile skip only on a docs-only change)."""

import json
import subprocess
import sys
import unittest
from pathlib import Path

from tools.tests import _path  # noqa: F401
import merge_ready

ROOT = Path(__file__).resolve().parents[2]
SHA = "a" * 40


def run(name, conclusion="SUCCESS", status="COMPLETED", started="2026-12-10T10:00:00Z"):
    return {"__typename": "CheckRun", "name": name, "status": status, "conclusion": conclusion if status == "COMPLETED"
            else "", "startedAt": started, "completedAt": started if status == "COMPLETED" else None}


def pr(merge_state="CLEAN", checks=None, files=("src/a.cpp",), state="OPEN", **extra):
    checks = checks if checks is not None else {"policy": "SUCCESS", "compile": "SUCCESS", "check": "SUCCESS"}
    rollup = [run("docs-only"), run("changes")] + [run(n, c) if c != "PENDING" else run(n, status="IN_PROGRESS")
                                                   for n, c in checks.items()]
    out = {"state": state, "isDraft": False, "mergeStateStatus": merge_state, "headRefOid": SHA,
           "statusCheckRollup": rollup, "files": [{"path": p, "changeType": "MODIFIED"} for p in files],
           "changedFiles": len(files)}
    out.update(extra)
    return out


class Decide(unittest.TestCase):
    def verdict(self, p, allow=False):
        return merge_ready.decide(p, allow)[0]

    def test_clean_and_green_merges_at_the_head(self):
        self.assertEqual(merge_ready.decide(pr())[:2], ("MERGE", SHA))

    def test_states_that_stop(self):
        self.assertEqual(self.verdict(pr("DIRTY")), "STOP")
        self.assertEqual(self.verdict(pr(state="MERGED")), "STOP")
        self.assertEqual(self.verdict(pr(state="CLOSED")), "STOP")
        self.assertEqual(self.verdict(pr(isDraft=True)), "STOP")
        self.assertEqual(self.verdict(pr("UNSTABLE")), "STOP")
        self.assertEqual(self.verdict(pr("HAS_HOOKS")), "STOP")

    def test_behind_updates(self):
        self.assertEqual(self.verdict(pr("BEHIND")), "UPDATE")

    def test_pending_waits(self):
        self.assertEqual(self.verdict(pr(checks={"policy": "SUCCESS", "compile": "PENDING", "check": "SUCCESS"})),
                         "WAIT")
        self.assertEqual(self.verdict(pr("BLOCKED")), "WAIT")
        self.assertEqual(self.verdict(pr("UNKNOWN")), "WAIT")

    def test_failures_stop(self):
        for c in ("FAILURE", "CANCELLED", "TIMED_OUT", "ACTION_REQUIRED", "NEUTRAL", ""):
            for name in merge_ready.REQUIRED:
                checks = {"policy": "SUCCESS", "compile": "SUCCESS", "check": "SUCCESS", name: c}
                with self.subTest(name=name, conclusion=c):
                    self.assertEqual(self.verdict(pr(checks=checks), allow=True), "STOP")

    def test_missing_check_never_merges(self):
        p = pr(checks={"policy": "SUCCESS", "compile": "SUCCESS"})
        self.assertEqual(self.verdict(p), "STOP")
        self.assertEqual(self.verdict(pr("UNKNOWN", checks={"policy": "SUCCESS", "compile": "SUCCESS"})), "WAIT")

    def test_check_skip_needs_allowskip(self):
        p = pr(checks={"policy": "SUCCESS", "compile": "SUCCESS", "check": "SKIPPED"})
        self.assertEqual(self.verdict(p), "STOP")
        self.assertEqual(self.verdict(p, allow=True), "MERGE")

    def test_policy_skip_never_counts(self):
        p = pr(checks={"policy": "SKIPPED", "compile": "SUCCESS", "check": "SUCCESS"})
        self.assertEqual(self.verdict(p, allow=True), "STOP")

    def test_compile_skip_only_on_docs_only(self):
        skipped = {"policy": "SUCCESS", "compile": "SKIPPED", "check": "SKIPPED"}
        docs = pr(checks=skipped, files=("docs/HANDOFF.md", "README.md", "docs/status.svg"))
        self.assertEqual(self.verdict(docs), "STOP")
        self.assertEqual(self.verdict(docs, allow=True), "MERGE")
        self.assertEqual(self.verdict(pr(checks=skipped, files=("docs/a.md", "tools/x.py")), allow=True), "STOP")
        renamed = pr(checks=skipped, files=("docs/a.md",))
        renamed["files"][0]["changeType"] = "RENAMED"
        self.assertEqual(self.verdict(renamed, allow=True), "STOP")
        truncated = pr(checks=skipped, files=("docs/a.md",), changedFiles=150)
        self.assertEqual(self.verdict(truncated, allow=True), "STOP")
        self.assertEqual(self.verdict(pr(checks=skipped, files=()), allow=True), "STOP")

    def test_latest_run_decides_and_any_running_waits(self):
        p = pr()
        p["statusCheckRollup"].append(run("check", "FAILURE", started="2026-12-10T09:00:00Z"))
        self.assertEqual(self.verdict(p), "MERGE")
        p["statusCheckRollup"].append(run("check", "FAILURE", started="2026-12-10T11:00:00Z"))
        self.assertEqual(self.verdict(p), "STOP")
        p["statusCheckRollup"].append(run("check", status="QUEUED", started=""))
        self.assertEqual(self.verdict(p), "WAIT")

    def test_status_context(self):
        p = pr(checks={"policy": "SUCCESS", "compile": "SUCCESS"})
        p["statusCheckRollup"].append({"__typename": "StatusContext", "context": "check", "state": "PENDING"})
        self.assertEqual(self.verdict(p), "WAIT")
        p["statusCheckRollup"][-1]["state"] = "SUCCESS"
        self.assertEqual(self.verdict(p), "MERGE")


class Script(unittest.TestCase):
    def call(self, text, *args):
        r = subprocess.run([sys.executable, str(ROOT / "tools" / "merge_ready.py"), *args], input=text,
                           capture_output=True, text=True)
        self.assertEqual(r.returncode, 0)
        return r.stdout.strip()

    def test_stdin(self):
        self.assertTrue(self.call(json.dumps(pr())).startswith(f"MERGE {SHA} "))
        p = pr(checks={"policy": "SUCCESS", "compile": "SUCCESS", "check": "SKIPPED"})
        self.assertTrue(self.call(json.dumps(p)).startswith("STOP "))
        self.assertTrue(self.call(json.dumps(p), "--allow-skip").startswith("MERGE "))
        self.assertTrue(self.call("not json").startswith("STOP - "))
        self.assertTrue(self.call("[]").startswith("STOP - "))

    def test_script_names_the_fields_it_reads(self):
        script = (ROOT / ".claude" / "skills" / "dread-merge" / "merge.sh").read_text(encoding="utf-8")
        self.assertIn(f"fields={merge_ready.FIELDS}", script)
        self.assertIn("--match-head-commit", script)
        self.assertNotIn("--admin", script)
        self.assertNotIn("--force", script)


if __name__ == "__main__":
    unittest.main()
