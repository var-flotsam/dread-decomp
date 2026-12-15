"""tools/merge_ready.py: the coordinator's merge decision (.claude/skills/dread-merge/merge.sh), on synthetic
`gh pr view --json` output. It must never say MERGE unless policy, compile and check finished on the head and the
state is CLEAN, a skip counts only with --allow-skip (a compile skip only on a docs-only change), and malformed
input is a STOP, never an exception.

REVIEW_CASES are the 47 cases of the independent review of #1194, each with the verdict the decision must give."""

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


def run(name, st="COMPLETED", c="SUCCESS", t="2026-12-10T10:00:00Z", ct=None):
    return {"__typename": "CheckRun", "name": name, "status": st, "conclusion": c, "startedAt": t,
            "completedAt": ct or t}


def green():
    return [run("policy"), run("compile"), run("check")]


def pr(rollup=None, ms="CLEAN", files=None, cf=None, **kw):
    files = files if files is not None else [{"path": "src/a.cpp", "changeType": "MODIFIED"}]
    d = {"state": "OPEN", "isDraft": False, "mergeStateStatus": ms, "headRefOid": SHA,
         "statusCheckRollup": green() if rollup is None else rollup, "files": files,
         "changedFiles": len(files) if cf is None else cf}
    d.update(kw)
    return d


def repl(name, **kw):
    return [x for x in green() if x["name"] != name] + [run(name, **kw)]


DOCS = [{"path": "docs/x.md", "changeType": "MODIFIED"}, {"path": "README.md", "changeType": "MODIFIED"}]

# (case, input, allowskip, verdict). Where the reviewer's table expected otherwise, the coordinator's rules of the
# review decide, noted at the case: 30 (an update needs a claude/* branch of this repository, so its input names
# one; without one it is the STOP of test_behind_only_updates_our_claude_branch), 32 (BLOCKED with every check
# finished stops). 21 and 27 to 31 were left open by the review ("?") and are decided here.
REVIEW_CASES = [
    ("all green CLEAN", pr(), False, "MERGE"),
    ("check missing, CLEAN", pr([run("policy"), run("compile")]), False, "STOP"),
    ("check missing, BLOCKED", pr([run("policy"), run("compile")], ms="BLOCKED"), False, "WAIT"),
    ("empty rollup CLEAN", pr([]), False, "STOP"),
    ("only 'check (self-hosted)' name", pr([run("policy"), run("compile"), run("check (self-hosted)")]), False, "STOP"),
    ("only 'record check inputs' success", pr([run("policy"), run("compile"), run("record check inputs")]), False,
     "STOP"),
    ("check NEUTRAL", pr(repl("check", c="NEUTRAL")), False, "STOP"),
    ("check CANCELLED", pr(repl("check", c="CANCELLED")), False, "STOP"),
    ("check TIMED_OUT", pr(repl("check", c="TIMED_OUT")), False, "STOP"),
    ("check ACTION_REQUIRED", pr(repl("check", c="ACTION_REQUIRED")), False, "STOP"),
    ("check STALE", pr(repl("check", c="STALE")), False, "STOP"),
    ("check COMPLETED null conclusion", pr(repl("check", c=None)), False, "STOP"),
    ("check FAILURE + allowskip", pr(repl("check", c="FAILURE")), True, "STOP"),
    ("policy SKIPPED + allowskip", pr(repl("policy", c="SKIPPED")), True, "STOP"),
    ("check SKIPPED no allowskip", pr(repl("check", c="SKIPPED")), False, "STOP"),
    ("check SKIPPED allowskip", pr(repl("check", c="SKIPPED")), True, "MERGE"),
    ("compile SKIPPED allowskip, src file", pr(repl("compile", c="SKIPPED")), True, "STOP"),
    ("compile SKIPPED allowskip, docs only", pr(repl("compile", c="SKIPPED"), files=DOCS), True, "MERGE"),
    ("compile SKIPPED allowskip, docs, list truncated", pr(repl("compile", c="SKIPPED"), files=DOCS, cf=150), True,
     "STOP"),
    ("compile SKIPPED allowskip, rename into docs",
     pr(repl("compile", c="SKIPPED"), files=[{"path": "docs/a.md", "changeType": "RENAMED"}]), True, "STOP"),
    ("compile SKIPPED allowskip, docs/../src path",
     pr(repl("compile", c="SKIPPED"), files=[{"path": "docs/../src/a.cpp", "changeType": "MODIFIED"}]), True, "STOP"),
    ("compile SKIPPED allowskip, file 'src/x.md'",
     pr(repl("compile", c="SKIPPED"), files=[{"path": "src/x.md", "changeType": "ADDED"}]), True, "MERGE"),
    ("two check runs: later success, earlier in progress",
     pr(green() + [run("check", st="IN_PROGRESS", c="", t="2026-12-10T09:00:00Z")]), False, "WAIT"),
    ("two check runs: later in progress, earlier success",
     pr(green() + [run("check", st="QUEUED", c="", t="2026-12-10T11:00:00Z")]), False, "WAIT"),
    ("stale success started earlier, later failure",
     pr(green() + [run("check", c="FAILURE", t="2026-12-10T11:00:00Z")]), False, "STOP"),
    ("failure earlier, re-run success later",
     pr([run("policy"), run("compile"), run("check", c="FAILURE", t="2026-12-10T09:00:00Z"),
         run("check", t="2026-12-10T11:00:00Z")]), False, "MERGE"),
    ("same startedAt: failure listed after success", pr(green() + [run("check", c="FAILURE")]), False, "STOP"),
    ("same startedAt: failure listed before success",
     pr([run("policy"), run("compile"), run("check", c="FAILURE"), run("check")]), False, "STOP"),
    ("later cancelled run with null startedAt",
     pr(green() + [dict(run("check", c="CANCELLED", ct="2026-12-10T12:00:00Z"), startedAt=None)]), False, "STOP"),
    ("BEHIND", pr(ms="BEHIND", **OWN), False, "UPDATE"),
    ("BEHIND but check failed", pr(repl("check", c="FAILURE"), ms="BEHIND", **OWN), False, "STOP"),
    ("BLOCKED all green", pr(ms="BLOCKED"), False, "STOP"),
    ("UNKNOWN all green", pr(ms="UNKNOWN"), False, "WAIT"),
    ("UNSTABLE", pr(ms="UNSTABLE"), False, "STOP"),
    ("DIRTY", pr(ms="DIRTY"), False, "STOP"),
    ("HAS_HOOKS", pr(ms="HAS_HOOKS"), False, "STOP"),
    ("DRAFT state, isDraft false", pr(ms="DRAFT"), False, "STOP"),
    ("isDraft true", pr(isDraft=True), False, "STOP"),
    ("CLOSED", pr(state="CLOSED"), False, "STOP"),
    ("lower-case clean", pr(ms="clean"), False, "MERGE"),
    ("headRefOid missing", pr(headRefOid=None), False, "STOP"),
    ("headRefOid not a sha ('--admin')", pr(headRefOid="--admin"), False, "STOP"),
    ("StatusContext 'check' SUCCESS instead of CheckRun",
     pr([run("policy"), run("compile"), {"__typename": "StatusContext", "context": "check", "state": "SUCCESS"}]),
     False, "MERGE"),
    ("StatusContext 'check' PENDING",
     pr([run("policy"), run("compile"), {"__typename": "StatusContext", "context": "check", "state": "PENDING"}]),
     False, "WAIT"),
    ("rollup is not a list (dict)", pr({"policy": 1}), False, "STOP"),
    ("rollup entry not a dict", pr(green() + ["junk"]), False, "STOP"),
    ("mergeStateStatus missing, green", pr(ms=None), False, "WAIT"),
]


class ReviewCases(unittest.TestCase):
    def test_all_review_cases(self):
        self.assertEqual(len(REVIEW_CASES), 47)
        for i, (name, p, allow, want) in enumerate(REVIEW_CASES, 1):
            with self.subTest(case=i, name=name):
                verdict, sha, reason = merge_ready.decide(p, allow)
                self.assertEqual(verdict, want, reason)
                if verdict == "MERGE":
                    self.assertEqual(sha, SHA)


class Decide(unittest.TestCase):
    def verdict(self, p, allow=False):
        return merge_ready.decide(p, allow)[0]

    def test_behind_only_updates_our_claude_branch(self):
        self.assertEqual(self.verdict(pr(ms="BEHIND")), "STOP")   # the review's case 30 as written: no branch named
        for change in ({"headRefName": "main"}, {"headRefName": "topic"}, {"isCrossRepository": True},
                       {"headRepositoryOwner": {"login": "someone"}}, {"headRepository": {"name": "fork"}},
                       {"headRepositoryOwner": None}):
            with self.subTest(change=change):
                verdict, _, reason = merge_ready.decide(pr(ms="BEHIND", **{**OWN, **change}))
                self.assertEqual(verdict, "STOP")
                self.assertIn("ask the owner", reason)

    def test_behind_with_missing_or_failed_check_stops_first(self):
        self.assertEqual(self.verdict(pr([run("policy"), run("compile")], ms="BEHIND", **OWN)), "STOP")
        self.assertEqual(self.verdict(pr(repl("policy", c="FAILURE"), ms="BEHIND", **OWN)), "STOP")
        self.assertEqual(self.verdict(pr(repl("check", st="IN_PROGRESS", c=""), ms="BEHIND", **OWN)), "UPDATE")

    def test_blocked_and_unknown_reasons(self):
        self.assertIn("review threads", merge_ready.decide(pr(ms="BLOCKED"))[2])
        self.assertTrue(merge_ready.decide(pr(ms="UNKNOWN"))[2].startswith("UNKNOWN:"))
        self.assertFalse(merge_ready.decide(pr(repl("check", st="QUEUED", c=""), ms="UNKNOWN"))[2]
                         .startswith("UNKNOWN:"))

    def test_head_must_be_a_sha(self):
        for bad in ("A" * 40, "a" * 39, "a" * 41, "g" * 40, 7, "", " " + "a" * 39):
            with self.subTest(sha=bad):
                self.assertEqual(merge_ready.decide(pr(headRefOid=bad))[:2], ("STOP", "-"))

    def test_malformed_never_raises(self):
        for p in (None, [], "x", pr([{"__typename": "CheckRun", "name": "check"}]), pr([{"status": "COMPLETED"}]),
                  pr([{"name": 5, "status": "COMPLETED"}]), pr(files="x", rollup=repl("compile", c="SKIPPED")),
                  pr(files=[None], rollup=repl("compile", c="SKIPPED")),
                  pr(files=[{"path": "docs\\a.md"}], rollup=repl("compile", c="SKIPPED")),
                  pr(files=[{"path": "/docs/a.md"}], rollup=repl("compile", c="SKIPPED"))):
            with self.subTest(p=p):
                self.assertEqual(merge_ready.decide(p, True)[0], "STOP")


class Script(unittest.TestCase):
    def call(self, text, *args):
        r = subprocess.run([sys.executable, str(ROOT / "tools" / "merge_ready.py"), *args], input=text,
                           capture_output=True, text=True)
        self.assertEqual(r.returncode, 0, r.stderr)
        return r.stdout.strip()

    def test_stdin(self):
        self.assertTrue(self.call(json.dumps(pr())).startswith(f"MERGE {SHA} "))
        p = pr(repl("check", c="SKIPPED"))
        self.assertTrue(self.call(json.dumps(p)).startswith("STOP "))
        self.assertTrue(self.call(json.dumps(p), "--allow-skip").startswith("MERGE "))
        for text in ("not json", "[]", "null", json.dumps(pr({"policy": 1}))):
            with self.subTest(text=text):
                self.assertTrue(self.call(text).startswith("STOP "))
        self.assertEqual(self.call("", "--fields"), merge_ready.FIELDS)

    def test_script(self):
        script = (ROOT / ".claude" / "skills" / "dread-merge" / "merge.sh").read_text(encoding="utf-8")
        for needed in ("--match-head-commit", "git show origin/main:tools/merge_ready.py",
                       "REPO=var-flotsam/dread-decomp", "--git-common-dir", "dread-merge.lock", '"CLEAN $sha"',
                       "--fields"):
            self.assertIn(needed, script)
        self.assertNotIn("--admin", script)
        self.assertNotIn("--force", script)
        # The file list is read before the decision.
        self.assertLess(script.index("/files"), script.index("decide ${flag"))
        # Not `gh pr diff`, which fails above 300 files; the paginated files API has no such limit.
        self.assertNotIn("gh pr diff", script)
        self.assertIn("gh api --paginate", script)
        # A failing poll step names its reason when it first fails, not only at the final timeout.
        self.assertIn("step_failed", script)


if __name__ == "__main__":
    unittest.main()
