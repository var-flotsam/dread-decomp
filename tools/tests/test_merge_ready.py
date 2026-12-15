"""tools/merge_ready.py: the coordinator's merge decision (.claude/skills/dread-merge/merge.sh), on synthetic
`gh pr view --json` output. It must never say MERGE unless policy, compile and check finished on the head and the
state is CLEAN; a skip counts only by the job that decides it (compile: build's docs-only; check: check
(self-hosted)'s changes, and never on a fork's pull request; policy never); and malformed input is a STOP, never an
exception.

CASES began as the 47 cases of the independent review of #1194; the skip cases were rewritten when a skip stopped
needing the operator's --allow-skip (friction audit A04, 2026-12-15), and DIRTY on our own branch became an update
(B59: GitHub's line merge reports keyed tables as conflicts that the table driver merges)."""

import json
import subprocess
import sys
import unittest
from pathlib import Path

from tools.tests import _path  # noqa: F401
import merge_ready

ROOT = Path(__file__).resolve().parents[2]
SHA = "a" * 40
OWN = {"headRefName": "claude/x", "isCrossRepository": False, "headRepositoryOwner": {"login": "var-flotsam"},
       "headRepository": {"name": "dread-decomp"}}


def run(name, st="COMPLETED", c="SUCCESS", t="2026-12-10T10:00:00Z", ct=None, wf=None):
    out = {"__typename": "CheckRun", "name": name, "status": st, "conclusion": c, "startedAt": t,
           "completedAt": ct or t}
    if wf is not None:
        out["workflowName"] = wf
    return out


def docs_only(**kw):
    return run("docs-only", wf="build", **kw)


def changes(**kw):
    return run("changes", wf="check (self-hosted)", **kw)


def green():
    return [run("policy"), run("compile"), run("check")]


def pr(rollup=None, ms="CLEAN", **kw):
    d = {"state": "OPEN", "isDraft": False, "mergeStateStatus": ms, "headRefOid": SHA,
         "statusCheckRollup": green() if rollup is None else rollup}
    d.update(kw)
    return d


def repl(name, **kw):
    return [x for x in green() if x["name"] != name] + [run(name, **kw)]


# (case, input, verdict). Where the reviewer's table expected otherwise, the coordinator's rules of the review
# decide, noted at the case: 30 (an update needs a claude/* branch of this repository, so its input names one;
# without one it is the STOP of test_behind_only_updates_our_claude_branch), 32 (BLOCKED with every check finished
# stops). 21 and 27 to 31 were left open by the review ("?") and are decided here.
CASES = [
    ("all green CLEAN", pr(), "MERGE"),
    ("check missing, CLEAN", pr([run("policy"), run("compile")]), "STOP"),
    ("check missing, BLOCKED", pr([run("policy"), run("compile")], ms="BLOCKED"), "WAIT"),
    ("empty rollup CLEAN", pr([]), "STOP"),
    ("only 'check (self-hosted)' name", pr([run("policy"), run("compile"), run("check (self-hosted)")]), "STOP"),
    ("only 'record check inputs' success", pr([run("policy"), run("compile"), run("record check inputs")]), "STOP"),
    ("check NEUTRAL", pr(repl("check", c="NEUTRAL")), "STOP"),
    ("check CANCELLED", pr(repl("check", c="CANCELLED")), "STOP"),
    ("check TIMED_OUT", pr(repl("check", c="TIMED_OUT")), "STOP"),
    ("check ACTION_REQUIRED", pr(repl("check", c="ACTION_REQUIRED")), "STOP"),
    ("check STALE", pr(repl("check", c="STALE")), "STOP"),
    ("check COMPLETED null conclusion", pr(repl("check", c=None)), "STOP"),
    ("check FAILURE, both deciding jobs green", pr(repl("check", c="FAILURE") + [docs_only(), changes()], **OWN),
     "STOP"),
    ("policy SKIPPED, both deciding jobs green", pr(repl("policy", c="SKIPPED") + [docs_only(), changes()], **OWN),
     "STOP"),
    # check SKIPPED: counts when check (self-hosted)'s changes job succeeded on our own branch
    ("check SKIPPED, changes SUCCESS", pr(repl("check", c="SKIPPED") + [changes()], **OWN), "MERGE"),
    ("check SKIPPED, no changes run", pr(repl("check", c="SKIPPED"), **OWN), "STOP"),
    ("check SKIPPED, changes FAILURE", pr(repl("check", c="SKIPPED") + [changes(c="FAILURE")], **OWN), "STOP"),
    ("check SKIPPED, changes CANCELLED", pr(repl("check", c="SKIPPED") + [changes(c="CANCELLED")], **OWN), "STOP"),
    ("check SKIPPED, changes SKIPPED", pr(repl("check", c="SKIPPED") + [changes(c="SKIPPED")], **OWN), "STOP"),
    ("check SKIPPED, changes still running",
     pr(repl("check", c="SKIPPED") + [changes(st="IN_PROGRESS", c="")], **OWN), "WAIT"),
    ("check SKIPPED, a 'changes' job of another workflow",
     pr(repl("check", c="SKIPPED") + [run("changes", wf="build")], **OWN), "STOP"),
    ("check SKIPPED, a 'changes' run with no workflow name", pr(repl("check", c="SKIPPED") + [run("changes")], **OWN),
     "STOP"),
    ("check SKIPPED, changes SUCCESS, a fork's pull request",
     pr(repl("check", c="SKIPPED") + [changes()], **{**OWN, "isCrossRepository": True}), "STOP"),
    ("check SKIPPED, changes SUCCESS, isCrossRepository not reported", pr(repl("check", c="SKIPPED") + [changes()]),
     "STOP"),
    ("check SKIPPED, changes re-run later failed",
     pr(repl("check", c="SKIPPED") + [changes(), changes(c="FAILURE", t="2026-12-10T11:00:00Z")], **OWN), "STOP"),
    # compile SKIPPED: counts when build's docs-only job succeeded
    ("compile SKIPPED, docs-only SUCCESS", pr(repl("compile", c="SKIPPED") + [docs_only()]), "MERGE"),
    ("compile SKIPPED, no docs-only run", pr(repl("compile", c="SKIPPED")), "STOP"),
    ("compile SKIPPED, docs-only FAILURE", pr(repl("compile", c="SKIPPED") + [docs_only(c="FAILURE")]), "STOP"),
    ("compile SKIPPED, a 'docs-only' job of another workflow",
     pr(repl("compile", c="SKIPPED") + [run("docs-only", wf="checks")]), "STOP"),
    ("compile SKIPPED, the changes job is no reason", pr(repl("compile", c="SKIPPED") + [changes()], **OWN), "STOP"),
    ("compile and check SKIPPED, both deciding jobs green",
     pr([run("policy"), run("compile", c="SKIPPED"), run("check", c="SKIPPED"), docs_only(), changes()], **OWN),
     "MERGE"),
    ("two check runs: later success, earlier in progress",
     pr(green() + [run("check", st="IN_PROGRESS", c="", t="2026-12-10T09:00:00Z")]), "WAIT"),
    ("two check runs: later in progress, earlier success",
     pr(green() + [run("check", st="QUEUED", c="", t="2026-12-10T11:00:00Z")]), "WAIT"),
    ("stale success started earlier, later failure",
     pr(green() + [run("check", c="FAILURE", t="2026-12-10T11:00:00Z")]), "STOP"),
    ("failure earlier, re-run success later",
     pr([run("policy"), run("compile"), run("check", c="FAILURE", t="2026-12-10T09:00:00Z"),
         run("check", t="2026-12-10T11:00:00Z")]), "MERGE"),
    ("same startedAt: failure listed after success", pr(green() + [run("check", c="FAILURE")]), "STOP"),
    ("same startedAt: failure listed before success",
     pr([run("policy"), run("compile"), run("check", c="FAILURE"), run("check")]), "STOP"),
    ("later cancelled run with null startedAt",
     pr(green() + [dict(run("check", c="CANCELLED", ct="2026-12-10T12:00:00Z"), startedAt=None)]), "STOP"),
    ("BEHIND", pr(ms="BEHIND", **OWN), "UPDATE"),
    ("BEHIND but check failed", pr(repl("check", c="FAILURE"), ms="BEHIND", **OWN), "STOP"),
    ("BLOCKED all green", pr(ms="BLOCKED"), "STOP"),
    ("UNKNOWN all green", pr(ms="UNKNOWN"), "WAIT"),
    ("UNSTABLE", pr(ms="UNSTABLE"), "STOP"),
    ("DIRTY, no branch named", pr(ms="DIRTY"), "STOP"),
    ("DIRTY on our own claude/* branch", pr(ms="DIRTY", **OWN), "UPDATE"),
    ("DIRTY on our branch, no checks ran (GitHub runs none on a conflict)", pr([], ms="DIRTY", **OWN), "UPDATE"),
    ("DIRTY on our branch but check failed", pr(repl("check", c="FAILURE"), ms="DIRTY", **OWN), "STOP"),
    ("DIRTY on a fork's branch", pr(ms="DIRTY", **{**OWN, "isCrossRepository": True}), "STOP"),
    ("HAS_HOOKS", pr(ms="HAS_HOOKS"), "STOP"),
    ("DRAFT state, isDraft false", pr(ms="DRAFT"), "STOP"),
    ("isDraft true", pr(isDraft=True), "STOP"),
    ("isDraft true and DIRTY on our branch", pr(isDraft=True, ms="DIRTY", **OWN), "STOP"),
    ("CLOSED", pr(state="CLOSED"), "STOP"),
    ("lower-case clean", pr(ms="clean"), "MERGE"),
    ("headRefOid missing", pr(headRefOid=None), "STOP"),
    ("headRefOid not a sha ('--admin')", pr(headRefOid="--admin"), "STOP"),
    ("StatusContext 'check' SUCCESS instead of CheckRun",
     pr([run("policy"), run("compile"), {"__typename": "StatusContext", "context": "check", "state": "SUCCESS"}]),
     "MERGE"),
    ("StatusContext 'check' PENDING",
     pr([run("policy"), run("compile"), {"__typename": "StatusContext", "context": "check", "state": "PENDING"}]),
     "WAIT"),
    ("rollup is not a list (dict)", pr({"policy": 1}), "STOP"),
    ("rollup entry not a dict", pr(green() + ["junk"]), "STOP"),
    ("mergeStateStatus missing, green", pr(ms=None), "WAIT"),
]


class Cases(unittest.TestCase):
    def test_all_cases(self):
        for i, (name, p, want) in enumerate(CASES, 1):
            for allow in (False, True):   # --allow-skip changes nothing now
                with self.subTest(case=i, name=name, allow=allow):
                    verdict, sha, reason = merge_ready.decide(p, allow)
                    self.assertEqual(verdict, want, reason)
                    if verdict == "MERGE":
                        self.assertEqual(sha, SHA)

    def test_a_merge_needs_every_required_check_finished_or_a_skip_its_deciding_job_vouches_for(self):
        for name, p, want in CASES:
            if want != "MERGE":
                continue
            runs = merge_ready.required_runs(p["statusCheckRollup"])
            for check, r in runs.items():
                with self.subTest(name=name, check=check):
                    self.assertIsNotNone(r)
                    self.assertEqual(r[0], "COMPLETED")
                    self.assertIn(r[1], ("SUCCESS", "SKIPPED"))
                    if r[1] == "SKIPPED":
                        self.assertNotEqual(check, "policy")
                        self.assertEqual(merge_ready.skip_counts(p, check), ("", ""))


class Decide(unittest.TestCase):
    def verdict(self, p):
        return merge_ready.decide(p)[0]

    def test_behind_or_dirty_only_updates_our_claude_branch(self):
        for state in ("BEHIND", "DIRTY"):
            self.assertEqual(self.verdict(pr(ms=state)), "STOP")   # the review's case 30 as written: no branch named
            for change in ({"headRefName": "main"}, {"headRefName": "topic"}, {"isCrossRepository": True},
                           {"headRepositoryOwner": {"login": "someone"}}, {"headRepository": {"name": "fork"}},
                           {"headRepositoryOwner": None}):
                with self.subTest(state=state, change=change):
                    verdict, _, reason = merge_ready.decide(pr(ms=state, **{**OWN, **change}))
                    self.assertEqual(verdict, "STOP")
                    self.assertIn("ask the owner", reason)

    def test_behind_with_missing_or_failed_check_stops_first(self):
        self.assertEqual(self.verdict(pr([run("policy"), run("compile")], ms="BEHIND", **OWN)), "STOP")
        self.assertEqual(self.verdict(pr(repl("policy", c="FAILURE"), ms="BEHIND", **OWN)), "STOP")
        self.assertEqual(self.verdict(pr(repl("check", st="IN_PROGRESS", c=""), ms="BEHIND", **OWN)), "UPDATE")

    def test_dirty_names_the_table_driver(self):
        self.assertIn("table driver", merge_ready.decide(pr(ms="DIRTY", **OWN))[2])

    def test_blocked_and_unknown_reasons(self):
        self.assertIn("review threads", merge_ready.decide(pr(ms="BLOCKED"))[2])
        self.assertTrue(merge_ready.decide(pr(ms="UNKNOWN"))[2].startswith("UNKNOWN:"))
        self.assertFalse(merge_ready.decide(pr(repl("check", st="QUEUED", c=""), ms="UNKNOWN"))[2]
                         .startswith("UNKNOWN:"))

    def test_skip_reasons_name_the_deciding_job(self):
        self.assertIn("never counts", merge_ready.decide(pr(repl("policy", c="SKIPPED")))[2])
        self.assertIn("docs-only", merge_ready.decide(pr(repl("compile", c="SKIPPED")))[2])
        self.assertIn("changes", merge_ready.decide(pr(repl("check", c="SKIPPED"), **OWN))[2])
        self.assertIn("fork", merge_ready.decide(pr(repl("check", c="SKIPPED") + [changes()],
                                                    **{**OWN, "isCrossRepository": True}))[2])

    def test_head_must_be_a_sha(self):
        for bad in ("A" * 40, "a" * 39, "a" * 41, "g" * 40, 7, "", " " + "a" * 39):
            with self.subTest(sha=bad):
                self.assertEqual(merge_ready.decide(pr(headRefOid=bad))[:2], ("STOP", "-"))

    def test_malformed_never_raises(self):
        for p in (None, [], "x", pr([{"__typename": "CheckRun", "name": "check"}]), pr([{"status": "COMPLETED"}]),
                  pr([{"name": 5, "status": "COMPLETED"}]),
                  pr(repl("compile", c="SKIPPED") + [{"name": "docs-only", "workflowName": "build"}]),
                  pr(repl("check", c="SKIPPED") + [{"name": "changes", "workflowName": "check (self-hosted)"}], **OWN)):
            with self.subTest(p=p):
                self.assertEqual(merge_ready.decide(p, True)[0], "STOP")

    def test_the_fields_ask_for_no_file_list(self):
        fields = merge_ready.FIELDS.split(",")
        self.assertNotIn("files", fields)
        self.assertNotIn("changedFiles", fields)
        for needed in ("statusCheckRollup", "isCrossRepository", "headRefName", "mergeStateStatus", "headRefOid"):
            self.assertIn(needed, fields)


class Script(unittest.TestCase):
    def call(self, text, *args):
        r = subprocess.run([sys.executable, str(ROOT / "tools" / "merge_ready.py"), *args], input=text,
                           capture_output=True, text=True)
        self.assertEqual(r.returncode, 0, r.stderr)
        return r.stdout.strip()

    def test_stdin(self):
        self.assertTrue(self.call(json.dumps(pr())).startswith(f"MERGE {SHA} "))
        p = pr(repl("check", c="SKIPPED"), **OWN)
        self.assertTrue(self.call(json.dumps(p)).startswith("STOP "))
        self.assertTrue(self.call(json.dumps(p), "--allow-skip").startswith("STOP "))   # accepted, changes nothing
        p = pr(repl("check", c="SKIPPED") + [changes()], **OWN)
        self.assertTrue(self.call(json.dumps(p)).startswith("MERGE "))
        for text in ("not json", "[]", "null", json.dumps(pr({"policy": 1}))):
            with self.subTest(text=text):
                self.assertTrue(self.call(text).startswith("STOP "))
        self.assertEqual(self.call("", "--fields"), merge_ready.FIELDS)

    def test_script(self):
        script = (ROOT / ".claude" / "skills" / "dread-merge" / "merge.sh").read_text(encoding="utf-8")
        for needed in ("--match-head-commit", "git show origin/main:tools/merge_ready.py",
                       "git show origin/main:tools/merge_main.py", "REPO=var-flotsam/dread-decomp",
                       "--git-common-dir", "dread-merge.lock", '"CLEAN $sha"', "--fields",
                       'main_tool update "$n" --expect "$sha"', "main_tool fast-forward || true"):
            self.assertIn(needed, script)
        for refused in ("--admin", "--force", "--no-verify", "update-branch", "gh api", "/files", "--allow-skip"):
            self.assertNotIn(refused, script)
        # the fast-forward follows the merge and never decides the exit status
        self.assertLess(script.index("gh pr merge"), script.index("main_tool fast-forward"))
        # A failing poll step names its reason when it first fails, not only at the final timeout.
        self.assertIn("step_failed", script)


if __name__ == "__main__":
    unittest.main()
