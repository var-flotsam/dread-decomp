"""tools/merge_ready.py: the coordinator's merge decision (.claude/skills/dread-merge/merge.sh), on synthetic
`gh pr view --json` output. It must never say MERGE unless policy, compile and check finished on the head and the
state is CLEAN; a skip counts only where neither the repository variable nor the pull request's own workflow can
have caused it (compile: every changed path documentation; check: check (self-hosted)'s witness job `check not
needed` green, never on a fork's pull request, and no file that decides the skip changed; policy never); and
malformed input is a STOP, never an exception.

CASES began as the 47 cases of the independent review of #1194; the skip cases were rewritten when a skip stopped
needing the operator's --allow-skip (friction audit A04, 2026-12-15), and again when the review of #1277 showed that
a green `changes` or `docs-only` job does not say why the check was skipped (the variable unset, or the pull
request's own copy of the workflow): FILE_CASES are those, with the changed-file list. DIRTY on our own branch
became an update (B59: GitHub's line merge reports keyed tables as conflicts that the table driver merges)."""

import json
import subprocess
import sys
import tempfile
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


def witness(**kw):
    return run("check not needed", wf="check (self-hosted)", **kw)


def listing(*paths, renamed=()):
    """The changed-file list as merge.sh writes it: one [path, old path or null] a line; `renamed`, (new, old)."""
    return "".join(json.dumps([p, None]) + "\n" for p in paths) + "".join(json.dumps([n, o]) + "\n"
                                                                         for n, o in renamed)


def listed(*paths, renamed=(), count=None):
    """(changedFiles, list text) for these paths."""
    return {"changedFiles": len(paths) + len(renamed) if count is None else count}, listing(*paths, renamed=renamed)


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
    ("check FAILURE, the other jobs green", pr(repl("check", c="FAILURE") + [docs_only(), changes(), witness()],
                                                **OWN),
     "STOP"),
    ("policy SKIPPED, the other jobs green", pr(repl("policy", c="SKIPPED") + [docs_only(), changes(), witness()],
                                                **OWN),
     "STOP"),
    # check SKIPPED: the witness `check not needed` must have succeeded on our own branch; then the changed files
    # decide (FILE_CASES), asked for only once the verdict would otherwise be MERGE
    ("check SKIPPED, witness SUCCESS: the files decide", pr(repl("check", c="SKIPPED") + [witness()], **OWN),
     "FILES"),
    ("check SKIPPED, only changes SUCCESS (the variable unset, or the check's condition edited)",
     pr(repl("check", c="SKIPPED") + [changes()], **OWN), "STOP"),
    ("check SKIPPED, no witness run", pr(repl("check", c="SKIPPED"), **OWN), "STOP"),
    ("check SKIPPED, witness FAILURE", pr(repl("check", c="SKIPPED") + [witness(c="FAILURE")], **OWN), "STOP"),
    ("check SKIPPED, witness CANCELLED", pr(repl("check", c="SKIPPED") + [witness(c="CANCELLED")], **OWN), "STOP"),
    ("check SKIPPED, witness SKIPPED", pr(repl("check", c="SKIPPED") + [witness(c="SKIPPED")], **OWN), "STOP"),
    ("check SKIPPED, witness still running",
     pr(repl("check", c="SKIPPED") + [witness(st="IN_PROGRESS", c="")], **OWN), "WAIT"),
    ("check SKIPPED, a 'check not needed' job of another workflow",
     pr(repl("check", c="SKIPPED") + [run("check not needed", wf="build")], **OWN), "STOP"),
    ("check SKIPPED, a 'check not needed' run with no workflow name",
     pr(repl("check", c="SKIPPED") + [run("check not needed")], **OWN), "STOP"),
    ("check SKIPPED, witness SUCCESS, a fork's pull request",
     pr(repl("check", c="SKIPPED") + [witness()], **{**OWN, "isCrossRepository": True}), "STOP"),
    ("check SKIPPED, witness SUCCESS, isCrossRepository not reported", pr(repl("check", c="SKIPPED") + [witness()]),
     "STOP"),
    ("check SKIPPED, witness re-run later failed",
     pr(repl("check", c="SKIPPED") + [witness(), witness(c="FAILURE", t="2026-12-10T11:00:00Z")], **OWN), "STOP"),
    ("check SKIPPED, witness SUCCESS, compile still running",
     pr([run("policy"), run("compile", st="IN_PROGRESS", c=""), run("check", c="SKIPPED"), witness()], **OWN),
     "WAIT"),
    # a skip that does not count is no reason to stop a branch that is behind: the update runs every workflow again
    ("check SKIPPED, no witness, BEHIND on our branch", pr(repl("check", c="SKIPPED") + [changes()], ms="BEHIND",
                                                           **OWN), "UPDATE"),
    ("check SKIPPED, no witness, DIRTY on our branch", pr(repl("check", c="SKIPPED") + [changes()], ms="DIRTY",
                                                          **OWN), "UPDATE"),
    ("check SKIPPED, no witness, BEHIND on another branch",
     pr(repl("check", c="SKIPPED") + [changes()], ms="BEHIND", **{**OWN, "headRefName": "topic"}), "STOP"),
    ("check SKIPPED, witness SUCCESS, BEHIND on our branch: no list needed",
     pr(repl("check", c="SKIPPED") + [witness()], ms="BEHIND", **OWN), "UPDATE"),
    # compile SKIPPED: the changed files decide, whatever the docs-only job says
    ("compile SKIPPED: the files decide", pr(repl("compile", c="SKIPPED")), "FILES"),
    ("compile SKIPPED, docs-only SUCCESS: the files still decide", pr(repl("compile", c="SKIPPED") + [docs_only()]),
     "FILES"),
    ("compile and check SKIPPED, witness green: the files decide",
     pr([run("policy"), run("compile", c="SKIPPED"), run("check", c="SKIPPED"), docs_only(), witness()], **OWN),
     "FILES"),
    ("compile and check SKIPPED, only changes and docs-only green",
     pr([run("policy"), run("compile", c="SKIPPED"), run("check", c="SKIPPED"), docs_only(), changes()], **OWN),
     "STOP"),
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


def skipped_check(*paths, renamed=(), count=None, rollup_extra=(), **kw):
    """(input, list): check SKIPPED with its witness green, on our own branch, changing these paths."""
    fields, text = listed(*paths, renamed=renamed, count=count)
    return pr(repl("check", c="SKIPPED") + [witness(), *rollup_extra], **{**OWN, **fields, **kw}), text


def skipped_compile(*paths, renamed=(), count=None, **kw):
    """(input, list): compile SKIPPED (docs-only green), changing these paths."""
    fields, text = listed(*paths, renamed=renamed, count=count)
    return pr(repl("compile", c="SKIPPED") + [docs_only()], **{**OWN, **fields, **kw}), text


# (case, (input, changed-file list), verdict): the skips the changed files decide (review of #1277).
FILE_CASES = [
    ("check SKIPPED, witness SUCCESS, drafts only", skipped_check("drafts/game/a.cpp", "drafts/index/0x7100000100.csv"),
     "MERGE"),
    ("check SKIPPED, witness SUCCESS, a tool the check does not read", skipped_check("tools/train.py"), "MERGE"),
    ("check SKIPPED, the pull request changes check-local.yml",
     skipped_check(".github/workflows/check-local.yml", "docs/a.md"), "STOP"),
    ("check SKIPPED, the pull request changes tools/changed_paths.py", skipped_check("tools/changed_paths.py"), "STOP"),
    ("check SKIPPED, the pull request changes tools/equiv_audit.py (changed_paths.py loads it)",
     skipped_check("tools/equiv_audit.py"), "STOP"),
    ("check SKIPPED, the rule moved away by a rename",
     skipped_check(renamed=(("tools/old_paths.py", "tools/changed_paths.py"),)), "STOP"),
    ("check SKIPPED, the list is cut short (the API's 3000)", skipped_check("drafts/a.cpp", count=3001), "STOP"),
    ("check SKIPPED, the list is longer than GitHub's count", skipped_check("drafts/a.cpp", "drafts/b.cpp", count=1),
     "STOP"),
    ("check SKIPPED, no changedFiles", (dict(skipped_check("drafts/a.cpp")[0], changedFiles=None), listing("x")),
     "STOP"),
    ("check SKIPPED, an empty list", skipped_check(), "STOP"),
    ("check SKIPPED, a line that is not JSON", (skipped_check("drafts/a.cpp")[0], "drafts/a.cpp\n"), "STOP"),
    ("check SKIPPED, a line that is not [path, old]", (skipped_check("drafts/a.cpp")[0], '["", null]\n'), "STOP"),
    ("check SKIPPED, a fork's pull request, with a list",
     skipped_check("drafts/a.cpp", isCrossRepository=True), "STOP"),
    # the review's case check_skipped_var_off_src_change: the variable unset, so only `changes` ran green
    ("check SKIPPED with the variable unset, src/ changed",
     (pr(repl("check", c="SKIPPED") + [changes(), docs_only()], **{**OWN, **listed("src/game/a.cpp")[0]}),
      listing("src/game/a.cpp")), "STOP"),
    ("compile SKIPPED, documentation only", skipped_compile("docs/a.md", "CLAUDE.md", "port/README.md"), "MERGE"),
    # the review's case compile_skipped_own_workflow: the pull request's own build.yml skipped compile
    ("compile SKIPPED, the pull request changes build.yml and src/",
     skipped_compile(".github/workflows/build.yml", "src/game/a.cpp"), "STOP"),
    ("compile SKIPPED, docs and build.yml", skipped_compile("docs/a.md", ".github/workflows/build.yml"), "STOP"),
    ("compile SKIPPED, docs and the helper the rule runs", skipped_compile("docs/a.md", "tools/changed_paths.py"),
     "STOP"),
    ("compile SKIPPED, a top-level README (not documentation by the rule)", skipped_compile("README.md"), "STOP"),
    ("compile SKIPPED, a skill's .md (the tool tests read it)", skipped_compile(".claude/skills/x/SKILL.md"), "STOP"),
    ("compile SKIPPED, a source moved into docs/",
     skipped_compile(renamed=(("docs/a.cpp", "src/game/a.cpp"),)), "STOP"),
    ("compile SKIPPED, a docs/ path with a line feed", skipped_compile("docs/a.md\nsrc/b.cpp"), "STOP"),
    ("compile SKIPPED, the list is cut short", skipped_compile("docs/a.md", count=3001), "STOP"),
    # the review's case both_skipped
    ("compile and check SKIPPED, the variable unset, src/ changed",
     (pr([run("policy"), run("compile", c="SKIPPED"), run("check", c="SKIPPED"), docs_only(), changes()],
         **{**OWN, **listed("src/game/a.cpp")[0]}), listing("src/game/a.cpp")), "STOP"),
    ("compile and check SKIPPED, witness green, documentation only",
     (pr([run("policy"), run("compile", c="SKIPPED"), run("check", c="SKIPPED"), witness()],
         **{**OWN, **listed("docs/a.md")[0]}), listing("docs/a.md")), "MERGE"),
    ("all green, a list given anyway", (pr(**listed("src/game/a.cpp")[0]), listing("src/game/a.cpp")), "MERGE"),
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

    def test_the_skips_the_changed_files_decide(self):
        for i, (name, (p, files), want) in enumerate(FILE_CASES, 1):
            for allow in (False, True):
                with self.subTest(case=i, name=name, allow=allow):
                    verdict, sha, reason = merge_ready.decide(p, allow, files)
                    self.assertEqual(verdict, want, reason)
                    self.assertNotEqual(verdict, "FILES")   # with the list given, it never asks for it again

    def test_a_merge_needs_every_required_check_finished_or_a_skip_that_counts(self):
        cases = [(name, p, None) for name, p, want in CASES if want == "MERGE"]
        cases += [(name, p, files) for name, (p, files), want in FILE_CASES if want == "MERGE"]
        for name, p, files in cases:
            runs = merge_ready.required_runs(p["statusCheckRollup"])
            for check, r in runs.items():
                with self.subTest(name=name, check=check):
                    self.assertIsNotNone(r)
                    self.assertEqual(r[0], "COMPLETED")
                    self.assertIn(r[1], ("SUCCESS", "SKIPPED"))
                    if r[1] == "SKIPPED":
                        self.assertNotEqual(check, "policy")
                        self.assertIsNotNone(files)   # a skip never counts without the changed files
                        self.assertEqual(merge_ready.skip_counts(p, check, files), ("", ""))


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

    def test_skip_reasons_name_what_decides(self):
        self.assertIn("never counts", merge_ready.decide(pr(repl("policy", c="SKIPPED")))[2])
        self.assertIn("changed files", merge_ready.decide(pr(repl("compile", c="SKIPPED")))[2])
        reason = merge_ready.decide(pr(repl("check", c="SKIPPED") + [changes()], **OWN))[2]
        self.assertIn("check not needed", reason)
        self.assertIn("SELF_HOSTED_CHECK", reason)
        self.assertIn("fork", merge_ready.decide(pr(repl("check", c="SKIPPED") + [witness()],
                                                    **{**OWN, "isCrossRepository": True}))[2])
        p, files = skipped_compile("docs/a.md", ".github/workflows/build.yml")
        self.assertIn(".github/workflows/build.yml", merge_ready.decide(p, False, files)[2])
        p, files = skipped_check("tools/changed_paths.py")
        self.assertIn("tools/changed_paths.py", merge_ready.decide(p, False, files)[2])
        p, files = skipped_check("drafts/a.cpp", count=3001)
        self.assertIn("3000", merge_ready.decide(p, False, files)[2])

    def test_documentation_is_the_docs_only_rule(self):
        for path in ("docs/a.md", "docs/sub/b.txt", "CLAUDE.md", "port/README.md", "port/x/y.md"):
            with self.subTest(path=path):
                self.assertTrue(merge_ready.documentation(path))
        for path in ("README.md", "CONTRIBUTING.md", "tools/x.md", ".claude/skills/a/SKILL.md", "port/x.cpp",
                     "src/docs/a.md", "xdocs/a.md", "docs/a\n", "docs/a\tb"):
            with self.subTest(path=path):
                self.assertFalse(merge_ready.documentation(path))

    def test_head_must_be_a_sha(self):
        for bad in ("A" * 40, "a" * 39, "a" * 41, "g" * 40, 7, "", " " + "a" * 39):
            with self.subTest(sha=bad):
                self.assertEqual(merge_ready.decide(pr(headRefOid=bad))[:2], ("STOP", "-"))

    def test_malformed_never_raises(self):
        for p in (None, [], "x", pr([{"__typename": "CheckRun", "name": "check"}]), pr([{"status": "COMPLETED"}]),
                  pr([{"name": 5, "status": "COMPLETED"}]),
                  pr(repl("check", c="SKIPPED") + [{"name": "check not needed",
                                                     "workflowName": "check (self-hosted)"}], **OWN),
                  pr(repl("check", c="SKIPPED") + [{"name": "changes", "workflowName": "check (self-hosted)"}], **OWN)):
            with self.subTest(p=p):
                self.assertEqual(merge_ready.decide(p, True)[0], "STOP")
        p = skipped_compile("docs/a.md")[0]
        for files in ("", "\x00", "[1, 2, 3]\n", "{}\n", '["docs/a.md", 5]\n', '["docs/a.md", ""]\n', "null\n"):
            with self.subTest(files=files):
                self.assertEqual(merge_ready.decide(p, True, files)[0], "STOP")

    def test_the_fields_ask_for_the_count_not_gh_s_cut_list(self):
        # gh pr view lists at most 100 files; merge.sh takes them from the paginated files API and checks the count
        fields = merge_ready.FIELDS.split(",")
        self.assertNotIn("files", fields)
        for needed in ("statusCheckRollup", "isCrossRepository", "headRefName", "mergeStateStatus", "headRefOid",
                       "changedFiles"):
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
        p, files = skipped_check("drafts/a.cpp")
        self.assertTrue(self.call(json.dumps(p)).startswith(f"FILES {SHA} "))
        with tempfile.TemporaryDirectory() as tmp:
            path = Path(tmp) / "files"
            path.write_text(files, encoding="utf-8")
            self.assertTrue(self.call(json.dumps(p), "--files", str(path)).startswith(f"MERGE {SHA} "))
            path.write_text(listing("tools/changed_paths.py"), encoding="utf-8")
            self.assertTrue(self.call(json.dumps(p), "--files", str(path)).startswith("STOP "))
            self.assertTrue(self.call(json.dumps(p), "--files", str(Path(tmp) / "absent")).startswith("STOP "))
        for text in ("not json", "[]", "null", json.dumps(pr({"policy": 1}))):
            with self.subTest(text=text):
                self.assertTrue(self.call(text).startswith("STOP "))
        self.assertEqual(self.call("", "--fields"), merge_ready.FIELDS)

    def test_script(self):
        script = (ROOT / ".claude" / "skills" / "dread-merge" / "merge.sh").read_text(encoding="utf-8")
        for needed in ("--match-head-commit", "git show origin/main:tools/merge_ready.py",
                       "git show origin/main:tools/merge_main.py", "REPO=var-flotsam/dread-decomp",
                       "--git-common-dir", "dread-merge.lock", '"CLEAN $sha"', "--fields",
                       'main_tool update "$n" --expect "$sha"', "main_tool fast-forward || true",
                       # FILES: GitHub's whole list (the paginated API, not gh pr view's first 100), once per head
                       'gh api --paginate "repos/$REPO/pulls/$n/files"', "[.filename, .previous_filename] | tojson",
                       'decide --files "$tmp/files"', "files_for=$sha"):
            self.assertIn(needed, script)
        for refused in ("--admin", "--force", "--no-verify", "update-branch", "--allow-skip", "gh api -f",
                        "--method"):
            self.assertNotIn(refused, script)
        # the list is asked for only on a FILES verdict, and a FILES left after it is no merge (the `*)` branch)
        self.assertLess(script.index('[ "$verdict" = FILES ]'), script.index("gh api --paginate"))
        self.assertNotRegex(script, r"(?m)^\s*FILES\)")
        # the fast-forward follows the merge and never decides the exit status
        self.assertLess(script.index("gh pr merge"), script.index("main_tool fast-forward"))
        # A failing poll step names its reason when it first fails, not only at the final timeout.
        self.assertIn("step_failed", script)


if __name__ == "__main__":
    unittest.main()
