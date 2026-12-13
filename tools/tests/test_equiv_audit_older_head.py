"""tools/equiv_audit.py past the cap: a full re-judge of an earlier commit of the pull request counts for its head
only when that commit is an ancestor of the head, no verdict input changed since (the head's lists and the base's,
together), the comparator's two files changed only as the base branch changed them, and no newer full re-judge of
the same inputs failed (the owner, 2026-12-13: "Build option 2"; the review of #1228). The git half runs in a
temporary repository with no remote; nothing reaches the network."""
import ast
import io
import json
import os
import re
import subprocess
import sys
import tempfile
import unittest
from pathlib import Path
from unittest import mock

from tools.tests import _path  # noqa: F401
from tools.tests.test_decomp_paths import TOOLS, closure, data_files, imports
import equiv_audit

ROOT = Path(__file__).resolve().parents[2]
WF = ".github/workflows/check-local.yml"
WF_TEXT = (ROOT / WF).read_text(encoding="utf-8")


class Repo:
    """A throwaway git repository with no remote: a missing commit cannot be fetched."""

    def __init__(self, path: Path):
        self.path = path
        path.mkdir(parents=True)
        self.git("init", "-q")

    def git(self, *args: str) -> str:
        return subprocess.run(["git", "-c", "user.name=t", "-c", "user.email=t@example.com", "-c",
                               "core.autocrlf=false", *args], cwd=self.path, check=True, capture_output=True,
                              text=True, encoding="utf-8").stdout.strip()

    def commit(self, files: dict[str, str], message: str = "c") -> str:
        for name, body in files.items():
            p = self.path / name
            p.parent.mkdir(parents=True, exist_ok=True)
            p.write_text(body, encoding="utf-8", newline="\n")
        self.git("add", "-A")
        self.git("commit", "-qm", message)
        return self.git("rev-parse", "HEAD")


BASE = {"src/a.cpp": "int a;\n", "include/a.h": "int a;\n", "data/equivalence.csv": "address\n",
        "docs/a.md": "a\n", "tools/equiv_audit.py": "# audit\n", WF: WF_TEXT,
        "tools/equiv_test.py": "#\n", "tools/dread/symbolic.py": "#\n", "tools/batch/lean/finish.py": "#\n"}


def run(sha: str, ident: int, created: str, job: str = "success", conclusion: str = "success") -> dict:
    return {"databaseId": ident, "headSha": sha, "event": "workflow_dispatch", "conclusion": conclusion,
            "createdAt": created, "jobs": [{"name": "check", "conclusion": "success"},
                                           {"name": equiv_audit.REJUDGE_JOB, "conclusion": job}]}


class OlderHead(unittest.TestCase):
    """A pull request branch `pr` off `main`: R is its commit with the rows, the base is main's tip."""

    def setUp(self):
        self.tmp = tempfile.TemporaryDirectory()
        self.repo = Repo(Path(self.tmp.name) / "repo")
        self.first = self.repo.commit(BASE, "first")
        self.repo.git("branch", "-M", "main")
        self.repo.git("checkout", "-q", "-b", "pr")
        self.r = self.repo.commit({"data/equivalence.csv": "address\n0x1\n"}, "the pull request's rows")

    def tearDown(self):
        self.tmp.cleanup()

    def clean(self, commit: str, head: str, base: str | None = None) -> tuple[bool, str]:
        with mock.patch("builtins.print"):
            return equiv_audit.older_head_clean(commit, head, base or self.first, cwd=self.repo.path)

    def on_main(self, files: dict[str, str]) -> str:
        """Commit `files` on main, merge main into pr (as update-branch does); (main's tip, pr's new head)."""
        self.repo.git("checkout", "-q", "main")
        base = self.repo.commit(files, "on main")
        self.repo.git("checkout", "-q", "pr")
        self.repo.git("merge", "-q", "--no-edit", "main")
        return base, self.repo.git("rev-parse", "HEAD")

    def test_an_ancestor_with_only_other_paths_changed_is_accepted(self):
        # #1216's case: main brought a lean-batch tool, tests, documents, and its own copies of the comparator.
        base, head = self.on_main({"tools/batch/lean/finish.py": "# fixed\n", "tools/tests/test_x.py": "#\n",
                                   "docs/a.md": "b\n", "tools/equiv_audit.py": "# newer\n",
                                   WF: WF_TEXT + "# newer\n"})
        with mock.patch("builtins.print") as out:
            ok, why = equiv_audit.older_head_clean(self.r, head, base, cwd=self.repo.path)
        self.assertTrue(ok, why)
        self.assertIn("none a verdict input", why)
        said = "\n".join(str(c[0][0]) for c in out.call_args_list if c[0])
        self.assertIn("tools/equiv_audit.py  (comparator, from the base branch)", said)

    def test_a_verdict_input_changed_since_is_refused(self):
        for path in ("src/a.cpp", "include/a.h", "data/equivalence.csv", "tools/equiv_test.py",
                     "tools/dread/symbolic.py", "tools/ghidra/pcode.py", "lib/x/y.c", "data/functions/main_00.csv",
                     ".gitattributes"):
            with self.subTest(path=path):
                self.repo.git("checkout", "-q", "--detach", self.r)
                head = self.repo.commit({path: f"changed {path}\n", "docs/a.md": f"{path}\n"})
                ok, why = self.clean(self.r, head)
                self.assertFalse(ok)
                self.assertIn(path, why)
                self.assertNotIn("docs/a.md", why)

    def test_a_non_ascii_path_is_seen_as_itself(self):
        # (`git diff --name-only` quotes it under core.quotePath, and the quoted form matched no list)
        head = self.repo.commit({"src/game/Ünk.cpp": "int u;\n"})
        ok, why = self.clean(self.r, head)
        self.assertFalse(ok)
        self.assertIn("src/game/Ünk.cpp", why)

    def test_a_submodule_pointer_counts_whatever_gitmodules_ignores(self):
        g = self.repo.git
        g("config", "-f", ".gitmodules", "submodule.lib/sub.path", "lib/sub")
        g("config", "-f", ".gitmodules", "submodule.lib/sub.url", "./sub")
        g("config", "-f", ".gitmodules", "submodule.lib/sub.ignore", "all")
        g("add", ".gitmodules")
        g("update-index", "--add", "--cacheinfo", f"160000,{'1' * 40},lib/sub")
        g("commit", "-qm", "a submodule")
        r = g("rev-parse", "HEAD")
        g("update-index", "--cacheinfo", f"160000,{'2' * 40},lib/sub")
        g("commit", "-qm", "its pointer bumped")
        head = g("rev-parse", "HEAD")
        ok, why = self.clean(r, head)
        self.assertFalse(ok)
        self.assertIn("lib/sub", why)

    def test_a_commit_not_in_the_head_s_history_is_refused(self):
        # (a force-push: the run's commit is a sibling of the head, even with nothing of substance between them)
        self.repo.git("checkout", "-q", "-b", "side")
        side = self.repo.commit({"docs/a.md": "side\n"})
        self.repo.git("checkout", "-q", "pr")
        head = self.repo.commit({"docs/a.md": "head\n"})
        ok, why = self.clean(side, head)
        self.assertFalse(ok)
        self.assertIn("not in the history", why)
        ok, _ = self.clean(head, self.r)                   # (the head's descendant is not its ancestor either)
        self.assertFalse(ok)

    def test_a_merge_counts_by_its_content(self):
        base, head = self.on_main({"docs/a.md": "main\n"})
        ok, why = self.clean(self.r, head, base)
        self.assertTrue(ok, why)
        base, head = self.on_main({"src/b.cpp": "int b;\n"})
        ok, why = self.clean(self.r, head, base)
        self.assertFalse(ok)
        self.assertIn("src/b.cpp", why)

    def test_a_comparator_weakened_at_the_run_and_restored_at_the_head_is_refused(self):
        # The review of #1228: the code that ran at R is in no diff against the base once the head restores it.
        self.repo.git("checkout", "-q", "--detach", self.first)
        r = self.repo.commit({"data/equivalence.csv": "address\n0x1\n", "tools/equiv_audit.py": "# weak\n"})
        head = self.repo.commit({"tools/equiv_audit.py": BASE["tools/equiv_audit.py"]})
        ok, why = self.clean(r, head)
        self.assertFalse(ok)
        self.assertIn("tools/equiv_audit.py", why)
        self.repo.git("checkout", "-q", "--detach", self.first)
        r = self.repo.commit({"data/equivalence.csv": "address\n0x1\n", WF: WF_TEXT + "# a no-op re-judge\n"})
        head = self.repo.commit({WF: WF_TEXT})
        ok, why = self.clean(r, head)
        self.assertFalse(ok)
        self.assertIn(WF, why)

    def test_a_comparator_change_after_the_label_not_from_the_base_is_refused(self):
        head = self.repo.commit({"tools/equiv_audit.py": "# accepts anything\n"})
        ok, why = self.clean(self.r, head)
        self.assertFalse(ok)
        self.assertIn("tools/equiv_audit.py", why)
        # (and the same file brought by the base, then changed again on the branch: refused too)
        self.repo.git("checkout", "-q", "-B", "pr", self.r)
        base, head = self.on_main({"tools/equiv_audit.py": "# newer\n"})
        self.assertTrue(self.clean(self.r, head, base)[0])
        head = self.repo.commit({"tools/equiv_audit.py": "# newer, and weakened\n"})
        ok, _ = self.clean(self.r, head, base)
        self.assertFalse(ok)

    def test_a_comparator_change_from_the_base_is_accepted(self):
        base, head = self.on_main({"tools/equiv_audit.py": "# newer\n", WF: WF_TEXT + "# newer\n"})
        ok, why = self.clean(self.r, head, base)
        self.assertTrue(ok, why)

    def test_a_merge_base_off_the_base_s_first_parent_chain_is_not_the_base(self):
        # The second review of #1228: pull requests merge with --merge, so a work-in-progress commit W of a merged
        # branch (a weak equiv_audit.py, fixed before its merge) is reachable from main though main never had it.
        g = self.repo.git
        g("checkout", "-q", "-b", "other", self.first)
        w = self.repo.commit({"tools/equiv_audit.py": "# weak\n"}, "work in progress")
        self.repo.commit({"tools/equiv_audit.py": BASE["tools/equiv_audit.py"]}, "fixed before the merge")
        g("checkout", "-q", "main")
        g("merge", "-q", "--no-ff", "--no-edit", "other")
        base = g("rev-parse", "HEAD")
        g("checkout", "-q", "-b", "attack", w)                       # (starts from W: the weak copy runs at R)
        r = self.repo.commit({"data/equivalence.csv": "address\n0x1\n"}, "rows")
        g("merge", "-q", "--no-edit", "main")                        # (update-branch)
        head = g("rev-parse", "HEAD")
        self.assertEqual(g("merge-base", "--all", r, base), w)
        ok, why = self.clean(r, head, base)
        self.assertFalse(ok)
        self.assertIn("tools/equiv_audit.py", why)
        # (without the chain test it would have passed: W's tree is the run's, and the head's copy is main's)
        self.assertTrue(equiv_audit.from_base(self.repo.path, "tools/equiv_audit.py", r, head, base, {w}))

    def test_a_base_change_merged_from_a_branch_is_from_the_base(self):
        # The normal update-branch case, main's change landing through a merged pull request (--no-ff).
        g = self.repo.git
        g("checkout", "-q", "-b", "fix", self.first)
        self.repo.commit({"tools/equiv_audit.py": "# wip\n"}, "work in progress")
        self.repo.commit({"tools/equiv_audit.py": "# reviewed\n"}, "fixed")
        g("checkout", "-q", "main")
        g("merge", "-q", "--no-ff", "--no-edit", "fix")
        base = g("rev-parse", "HEAD")
        g("checkout", "-q", "pr")
        g("merge", "-q", "--no-edit", "main")
        ok, why = self.clean(self.r, g("rev-parse", "HEAD"), base)
        self.assertTrue(ok, why)

    def test_grafts_cannot_fake_an_ancestry(self):
        g = self.repo.git
        g("checkout", "-q", "-b", "side", self.first)
        side = self.repo.commit({"docs/a.md": "side\n"})
        g("checkout", "-q", "pr")
        head = self.repo.commit({"docs/a.md": "head\n"})
        grafts = self.repo.path / ".git" / "info" / "grafts"
        grafts.parent.mkdir(parents=True, exist_ok=True)
        grafts.write_text(f"{head} {side}\n", encoding="ascii", newline="\n")
        fooled = subprocess.run(["git", "merge-base", "--is-ancestor", side, head], cwd=self.repo.path,
                                capture_output=True).returncode == 0
        if not fooled:
            self.skipTest("this git ignores .git/info/grafts")
        ok, why = self.clean(side, head)
        self.assertFalse(ok)
        self.assertIn("not in the history", why)

    def test_the_lists_are_the_union_of_the_head_s_and_the_base_s(self):
        # The head drops src/ from its own DECOMP_PATHS: a src/ change is still a verdict input by the base's list.
        narrowed = WF_TEXT.replace("^(src|include|lib)/|", "^(include|lib)/|", 1)
        self.assertNotEqual(narrowed, WF_TEXT)
        head = self.repo.commit({WF: narrowed, "src/a.cpp": "int z;\n"})
        ok, why = self.clean(self.r, head)
        self.assertFalse(ok)
        self.assertIn("src/a.cpp", why)
        pattern = equiv_audit.workflow_inputs(self.repo.path, head, self.first)
        self.assertTrue(pattern.search("src/a.cpp"))
        self.assertFalse(re.compile(equiv_audit.workflow_pattern(narrowed, "DECOMP_PATHS")).search("src/a.cpp"))

    def test_a_git_failure_is_refused(self):
        head = self.repo.commit({"docs/a.md": "b\n"})
        ok, why = self.clean("e" * 40, head)               # (absent, and no remote to fetch it from)
        self.assertFalse(ok)
        self.assertIn("cannot compare", why)
        with mock.patch.object(equiv_audit, "git", side_effect=RuntimeError("git: not found")):
            ok, why = self.clean(self.r, head)
        self.assertFalse(ok)
        self.assertIn("not found", why)
        real = equiv_audit.git

        def broken_merge_base(cwd, *args, **kw):
            if args[:2] == ("merge-base", "--is-ancestor"):
                return subprocess.CompletedProcess(args, 128, "", "fatal: bad object")
            return real(cwd, *args, **kw)
        with mock.patch.object(equiv_audit, "git", broken_merge_base):
            ok, why = self.clean(self.r, head)
        self.assertFalse(ok)
        self.assertIn("git merge-base failed", why)
        ok, why = equiv_audit.older_head_clean(self.r, head, "", cwd=self.repo.path)   # (no base commit given)
        self.assertFalse(ok)
        self.assertIn("no base commit", why)

    def test_a_base_without_the_lists_is_refused(self):
        self.repo.git("checkout", "-q", "main")
        self.repo.git("rm", "-q", WF)
        self.repo.git("commit", "-qm", "the workflow gone")
        bare = self.repo.git("rev-parse", "HEAD")
        self.repo.git("checkout", "-q", "pr")
        head = self.repo.commit({"docs/a.md": "b\n"})
        ok, why = self.clean(self.r, head, bare)
        self.assertFalse(ok)
        self.assertIn("cannot compare", why)

    def test_a_shallow_checkout_is_fetched_whole(self):
        head = self.repo.commit({"docs/a.md": "b\n"})
        calls = []
        real = equiv_audit.git

        def spy(cwd, *args, **kw):
            calls.append(args)
            if args[:2] == ("rev-parse", "--is-shallow-repository"):
                return subprocess.CompletedProcess(args, 0, "true\n", "")
            if args[0] == "fetch":
                return subprocess.CompletedProcess(args, 0, "", "")
            return real(cwd, *args, **kw)
        with mock.patch.object(equiv_audit, "git", spy):
            ok, why = self.clean(self.r, head)
        self.assertTrue(ok, why)
        fetch = [a for a in calls if a[0] == "fetch"]
        self.assertEqual(fetch[0], ("fetch", "--no-tags", "--no-recurse-submodules", "--quiet", "--unshallow",
                                    "origin", self.r, head, self.first))

    def test_same_inputs_ignores_ancestry_and_the_comparator(self):
        side = self.repo.commit({"docs/a.md": "x\n", "tools/equiv_audit.py": "# other\n"})
        self.repo.git("checkout", "-q", "-b", "other", self.r)
        head = self.repo.commit({"docs/a.md": "y\n"})
        with mock.patch("builtins.print"):
            self.assertTrue(equiv_audit.same_inputs(side, head, self.first, cwd=self.repo.path)[0])
            self.assertFalse(equiv_audit.same_inputs(self.first, head, self.first, cwd=self.repo.path)[0])
            self.assertTrue(equiv_audit.same_inputs("e" * 40, head, self.first, cwd=self.repo.path)[0])  # (unknown)


class Accepted(unittest.TestCase):
    HEAD = "0" * 39 + "1"
    OLD, OLDER, X = "0" * 39 + "2", "0" * 39 + "3", "0" * 39 + "7"

    def test_the_exact_head_is_accepted_without_git(self):
        older = mock.Mock(side_effect=AssertionError("no git for the head"))
        ok, why = equiv_audit.over_cap_accepted(self.HEAD, True, [run(self.HEAD, 9, "2026-12-13T00:00:00Z")], older)
        self.assertTrue(ok)
        self.assertIn("run 9", why)

    def test_no_label_is_refused(self):
        older = mock.Mock(return_value=(True, "clean"))
        self.assertFalse(equiv_audit.over_cap_accepted(self.HEAD, False, [run(self.HEAD, 9, "x")], older)[0])
        self.assertFalse(equiv_audit.over_cap_accepted(self.HEAD, False, [run(self.OLD, 9, "x")], older)[0])
        older.assert_not_called()

    def test_an_earlier_commit_counts_only_when_older_says_so(self):
        runs = [run(self.OLD, 5, "2026-12-12T00:00:00Z")]
        ok, why = equiv_audit.over_cap_accepted(self.HEAD, True, runs, lambda sha: (True, "3 paths, none"))
        self.assertTrue(ok)
        self.assertIn(self.OLD[:12], why)
        ok, why = equiv_audit.over_cap_accepted(self.HEAD, True, runs, lambda sha: (False, "src/a.cpp changed"))
        self.assertFalse(ok)
        self.assertIn("src/a.cpp changed", why)
        self.assertFalse(equiv_audit.over_cap_accepted(self.HEAD, True, runs)[0])     # (no check given: head only)

    def test_the_newest_qualifying_run_is_chosen(self):
        runs = [run(self.OLDER, 3, "2026-12-10T00:00:00Z"),
                run(self.OLD, 5, "2026-12-12T00:00:00Z"),
                run("0" * 39 + "4", 7, "2026-12-13T00:00:00Z"),               # (newest, but a verdict input changed)
                run("0" * 39 + "5", 8, "2026-12-14T00:00:00Z", job="skipped"),    # (`rejudge` not ticked)
                run("0" * 39 + "6", 9, "2026-12-14T01:00:00Z", conclusion="failure")]   # (the check failed)
        asked = []

        def older(sha):
            asked.append(sha)
            return (sha != "0" * 39 + "4", "checked")
        ok, why = equiv_audit.over_cap_accepted(self.HEAD, True, runs, older, lambda sha: (True, "same"))
        self.assertTrue(ok)
        self.assertIn("run 5", why)
        self.assertEqual(asked, ["0" * 39 + "4", self.OLD])                 # (newest first; the older never asked)

    def test_a_newer_failed_re_judge_of_the_same_inputs_refuses(self):
        ok_older = lambda sha: (True, "clean")                                # noqa: E731
        passed = run(self.OLD, 5, "2026-12-12T00:00:00Z")
        on_head = run(self.HEAD, 6, "2026-12-13T00:00:00Z", job="failure", conclusion="failure")
        ok, why = equiv_audit.over_cap_accepted(self.HEAD, True, [passed, on_head], ok_older, lambda s: (False, ""))
        self.assertFalse(ok)
        self.assertIn("run 6", why)
        # (on the head, even when the head's own older run passed)
        ok, _ = equiv_audit.over_cap_accepted(self.HEAD, True, [run(self.HEAD, 4, "2026-12-11T00:00:00Z"), on_head])
        self.assertFalse(ok)
        # on another commit: refused when it has the head's inputs, not otherwise; unknown without `same`
        elsewhere = run(self.X, 6, "2026-12-13T00:00:00Z", job="timed_out", conclusion="failure")
        asked = []

        def same(sha):
            asked.append(sha)
            return sha == self.X, "compared"
        self.assertFalse(equiv_audit.over_cap_accepted(self.HEAD, True, [passed, elsewhere], ok_older, same)[0])
        self.assertEqual(asked, [self.X])
        self.assertTrue(equiv_audit.over_cap_accepted(self.HEAD, True, [passed, elsewhere], ok_older,
                                                      lambda s: (False, "differs"))[0])
        self.assertFalse(equiv_audit.over_cap_accepted(self.HEAD, True, [passed, elsewhere], ok_older)[0])

    def test_a_cancelled_or_older_failure_does_not_refuse(self):
        ok_older = lambda sha: (True, "clean")                                # noqa: E731
        same = lambda sha: (True, "same")                                     # noqa: E731
        passed = run(self.OLD, 5, "2026-12-12T00:00:00Z")
        cancelled = run(self.HEAD, 6, "2026-12-13T00:00:00Z", job="cancelled", conclusion="cancelled")
        self.assertTrue(equiv_audit.over_cap_accepted(self.HEAD, True, [passed, cancelled], ok_older, same)[0])
        before = run(self.HEAD, 4, "2026-12-11T00:00:00Z", job="failure", conclusion="failure")
        self.assertTrue(equiv_audit.over_cap_accepted(self.HEAD, True, [passed, before], ok_older, same)[0])

    def test_a_failed_attempt_re_run_and_cancelled_still_refuses(self):
        # The second review of #1228: run 6 on the head failed in attempt 1; "re-run failed jobs" was cancelled in
        # attempt 2. Every attempt is evidence: attempt 1's failure refuses the older success at R.
        ok_older = lambda sha: (True, "clean")                                # noqa: E731
        same = lambda sha: (True, "same")                                     # noqa: E731
        passed = dict(run(self.OLD, 5, "2026-12-12T00:00:00Z"), attempt=1, startedAt="2026-12-12T00:00:00Z")
        first = dict(run(self.HEAD, 6, "2026-12-13T00:00:00Z", job="failure", conclusion="failure"), attempt=1,
                     startedAt="2026-12-13T00:00:00Z")
        second = dict(run(self.HEAD, 6, "2026-12-13T00:00:00Z", job="cancelled", conclusion="cancelled"), attempt=2,
                      startedAt="2026-12-13T09:00:00Z")
        self.assertTrue(equiv_audit.over_cap_accepted(self.HEAD, True, [passed, second], ok_older, same)[0])
        ok, why = equiv_audit.over_cap_accepted(self.HEAD, True, [passed, first, second], ok_older, same)
        self.assertFalse(ok)
        self.assertIn("run 6 attempt 1", why)

    def test_attempts_are_ordered_by_their_start_not_the_run_s_creation(self):
        ok_older = lambda sha: (True, "clean")                                # noqa: E731
        same = lambda sha: (True, "same")                                     # noqa: E731
        passed = dict(run(self.OLD, 5, "2026-12-12T00:00:00Z"), attempt=1, startedAt="2026-12-12T00:00:00Z")
        # (run 4 was created before run 5, but its re-run attempt started after it and failed)
        rerun = dict(run(self.HEAD, 4, "2026-12-11T00:00:00Z", job="failure", conclusion="failure"), attempt=2,
                     startedAt="2026-12-13T00:00:00Z")
        ok, why = equiv_audit.over_cap_accepted(self.HEAD, True, [passed, rerun], ok_older, same)
        self.assertFalse(ok)
        self.assertIn("run 4 attempt 2", why)
        rerun["startedAt"] = "2026-12-11T00:00:00Z"                          # (started before: no evidence against)
        self.assertTrue(equiv_audit.over_cap_accepted(self.HEAD, True, [passed, rerun], ok_older, same)[0])

    def test_a_later_attempt_of_the_accepted_run_failing_refuses(self):
        ok_older = lambda sha: (True, "clean")                                # noqa: E731
        passed = dict(run(self.OLD, 5, "2026-12-12T00:00:00Z"), attempt=1, startedAt="2026-12-12T00:00:00Z")
        again = dict(run(self.OLD, 5, "2026-12-12T00:00:00Z", job="failure", conclusion="failure"), attempt=2,
                     startedAt="2026-12-13T00:00:00Z")
        ok, why = equiv_audit.over_cap_accepted(self.HEAD, True, [passed, again], ok_older, lambda s: (False, ""))
        self.assertFalse(ok)
        self.assertIn("a later attempt of the same run", why)

    def test_a_run_not_completed_refuses_while_it_lasts(self):
        ok_older = lambda sha: (True, "clean")                                # noqa: E731
        passed = dict(run(self.OLD, 5, "2026-12-12T00:00:00Z"), attempt=1, status="completed")

        def waiting(sha, status="in_progress"):
            return {"databaseId": 8, "headSha": sha, "event": "workflow_dispatch", "attempt": 1, "status": status,
                    "conclusion": "", "createdAt": "2026-12-13T00:00:00Z", "jobs": []}
        # no run in progress: accepted
        self.assertTrue(equiv_audit.over_cap_accepted(self.HEAD, True, [passed], ok_older, lambda s: (True, ""))[0])
        for status in ("queued", "in_progress", "waiting", "requested", "pending"):
            with self.subTest(status=status):
                ok, why = equiv_audit.over_cap_accepted(self.HEAD, True, [passed, waiting(self.HEAD, status)],
                                                        ok_older, lambda s: (True, ""))
                self.assertFalse(ok)
                self.assertIn(f"run 8 attempt 1 on {self.HEAD[:12]} is {status}", why)
        # on another commit: refuses when it has the head's inputs (or they cannot be compared), not otherwise
        self.assertFalse(equiv_audit.over_cap_accepted(self.HEAD, True, [passed, waiting(self.X)], ok_older,
                                                       lambda s: (True, "same"))[0])
        self.assertTrue(equiv_audit.over_cap_accepted(self.HEAD, True, [passed, waiting(self.X)], ok_older,
                                                      lambda s: (False, "differs"))[0])
        self.assertFalse(equiv_audit.over_cap_accepted(self.HEAD, True, [passed, waiting(self.X)], ok_older)[0])
        # an exact-head success waits only for a run on the head itself
        on_head = dict(run(self.HEAD, 4, "2026-12-11T00:00:00Z"), attempt=1, status="completed")
        self.assertTrue(equiv_audit.over_cap_accepted(self.HEAD, True, [on_head, waiting(self.X)])[0])
        self.assertFalse(equiv_audit.over_cap_accepted(self.HEAD, True, [on_head, waiting(self.HEAD)])[0])

    def test_pr_rows_takes_the_branch_and_base_from_the_environment_and_prints_the_run(self):
        with tempfile.TemporaryDirectory() as tmp:
            t = Path(tmp)
            (t / "eq.csv").write_text("address,digest,verdict,rules,detail\n" + "".join(
                f"{a:#x},a3:x,proved,14,\n" for a in range(1, 30)), encoding="utf-8")
            equiv_audit.write_addresses(t / "rows.txt", list(range(1, 30)))
            seen = {}

            def runs(repo, head, branch):
                seen.update(repo=repo, head=head, branch=branch)
                return [run(self.OLD, 5, "2026-12-12T00:00:00Z")]

            def older(sha, head, base):
                seen.update(base=base)
                return True, "2 paths, none"
            argv = ["equiv_audit.py", "pr-rows", "--version", "2.1.0", "--table", str(t / "eq.csv"), "--rows",
                    str(t / "rows.txt"), "--out", str(t / "out.txt"), "--head", self.HEAD, "--repo", "o/r",
                    "--over-cap-label"]
            with mock.patch("sys.argv", argv), \
                    mock.patch.dict("os.environ", {"PR_BRANCH": "claude/x", "PR_BASE": self.OLDER}), \
                    mock.patch.object(equiv_audit, "dispatch_runs", runs), \
                    mock.patch.object(equiv_audit, "older_head_clean", older), \
                    mock.patch("builtins.print") as out:
                rc = equiv_audit.main()
            said = " ".join(str(c[0][0]) for c in out.call_args_list if c[0])
            self.assertEqual(rc, 0)
            self.assertEqual(seen, {"repo": "o/r", "head": self.HEAD, "branch": "claude/x", "base": self.OLDER})
            self.assertIn(f"run 5 attempt 1 re-judged every claim on {self.OLD[:12]}", said)
            self.assertEqual(len(equiv_audit.read_addresses([f"@{t / 'out.txt'}"])), equiv_audit.CAP)


class DispatchRuns(unittest.TestCase):
    def test_the_head_and_the_branch_are_both_looked_up_with_every_conclusion(self):
        calls = []

        def gh(cmd, **kw):
            calls.append(cmd)
            if cmd[1:3] == ["run", "list"]:
                ident = 1 if "--commit" in cmd else 2
                out = [{"databaseId": 1, "headSha": "a", "attempt": 1, "status": "completed"}] + (
                    [{"databaseId": ident, "headSha": "b", "attempt": 1, "status": "completed"}])
            else:
                out = {"attempt": 1, "conclusion": "success", "startedAt": "t",
                       "jobs": [{"name": equiv_audit.REJUDGE_JOB, "conclusion": "success"}]}
            return subprocess.CompletedProcess(cmd, 0, json.dumps(out), "")
        with mock.patch("subprocess.run", gh):
            got = equiv_audit.dispatch_runs("o/r", "a" * 40, "claude/x")
        self.assertEqual(sorted(r["databaseId"] for r in got), [1, 2])
        lists = [c for c in calls if c[1:3] == ["run", "list"]]
        self.assertTrue(any("--commit" in c and "a" * 40 in c for c in lists))
        self.assertTrue(any("--branch" in c and "claude/x" in c for c in lists))
        self.assertTrue(all(c[c.index("--event") + 1] == "workflow_dispatch" for c in lists))
        self.assertTrue(all("--status" not in c for c in lists))           # (every status: running ones too)

    def test_every_attempt_is_read_with_its_own_jobs(self):
        # A run on its second attempt: attempt 1 failed the re-judge, attempt 2 (re-run failed jobs) was cancelled.
        views = {"1": {"attempt": 1, "conclusion": "failure", "startedAt": "2026-12-13T00:00:00Z",
                       "jobs": [{"name": equiv_audit.REJUDGE_JOB, "conclusion": "failure"}]},
                 "2": {"attempt": 2, "conclusion": "cancelled", "startedAt": "2026-12-13T09:00:00Z",
                       "jobs": [{"name": equiv_audit.REJUDGE_JOB, "conclusion": "cancelled"}]}}

        def gh(cmd, **kw):
            if cmd[1:3] == ["run", "list"]:
                out = [{"databaseId": 6, "headSha": "a" * 40, "event": "workflow_dispatch", "attempt": 2,
                        "status": "completed", "conclusion": "cancelled", "createdAt": "2026-12-13T00:00:00Z"}]
            else:
                out = views[cmd[cmd.index("--attempt") + 1]]
            return subprocess.CompletedProcess(cmd, 0, json.dumps(out), "")
        with mock.patch("subprocess.run", gh):
            got = equiv_audit.dispatch_runs("o/r", "a" * 40)
        self.assertEqual([(r["attempt"], r["conclusion"], equiv_audit.rejudge_conclusion(r), r["startedAt"])
                          for r in sorted(got, key=equiv_audit.run_key)],
                         [(1, "failure", "failure", "2026-12-13T00:00:00Z"),
                          (2, "cancelled", "cancelled", "2026-12-13T09:00:00Z")])
        views["2"]["attempt"] = 1                                           # (gh answered another attempt)
        with mock.patch("subprocess.run", gh), mock.patch("builtins.print"):
            self.assertEqual(equiv_audit.dispatch_runs("o/r", "a" * 40), [])

    def test_a_re_run_of_a_failed_run_still_in_progress_refuses(self):
        # The final review of #1228: a run's status follows its latest attempt, so while the re-run of a failed full
        # re-judge of the head is in progress, the run (its failed attempt 1 included) is not `completed`.
        head, r = "a" * 40, "b" * 40
        asked = []

        def gh(cmd, **kw):
            if cmd[1:3] == ["run", "list"]:
                out = [{"databaseId": 6, "headSha": head, "event": "workflow_dispatch", "attempt": 2,
                        "status": "in_progress", "conclusion": "", "createdAt": "2026-12-13T00:00:00Z"},
                       {"databaseId": 5, "headSha": r, "event": "workflow_dispatch", "attempt": 1,
                        "status": "completed", "conclusion": "success", "createdAt": "2026-12-12T00:00:00Z"}]
            else:
                ident, k = cmd[3], cmd[cmd.index("--attempt") + 1]
                asked.append((ident, k))
                job = "failure" if ident == "6" else "success"
                out = {"attempt": int(k), "conclusion": job, "startedAt": f"2026-12-1{3 if ident == '6' else 2}",
                       "jobs": [{"name": equiv_audit.REJUDGE_JOB, "conclusion": job}]}
            return subprocess.CompletedProcess(cmd, 0, json.dumps(out), "")
        with mock.patch("subprocess.run", gh):
            got = equiv_audit.dispatch_runs("o/r", head, "claude/x")
        self.assertEqual(sorted(asked), [("5", "1"), ("6", "1")])            # (the running attempt is not read)
        self.assertEqual(sorted((x["databaseId"], x["attempt"], x["status"]) for x in got),
                         [(5, 1, "completed"), (6, 1, "completed"), (6, 2, "in_progress")])
        ok, why = equiv_audit.over_cap_accepted(head, True, got, lambda s: (True, "clean"), lambda s: (True, "same"))
        self.assertFalse(ok)
        self.assertIn("run 6", why)
        # (the failed attempt 1 alone refuses; without it the running attempt still does)
        ok, why = equiv_audit.over_cap_accepted(head, True, [x for x in got if x["attempt"] == 2 or x["databaseId"] == 5],
                                                lambda s: (True, "clean"), lambda s: (True, "same"))
        self.assertFalse(ok)
        self.assertIn("still running: wait for it", why)

    def test_gh_unreachable_gives_none(self):
        def gh(cmd, **kw):
            if "--branch" in cmd:
                return subprocess.CompletedProcess(cmd, 1, "", "HTTP 502")
            return subprocess.CompletedProcess(cmd, 0, "[]", "")
        with mock.patch("subprocess.run", gh), mock.patch("builtins.print"):
            self.assertEqual(equiv_audit.dispatch_runs("o/r", "a" * 40, "claude/x"), [])
        with mock.patch("subprocess.run", side_effect=OSError("no gh")), mock.patch("builtins.print"):
            self.assertEqual(equiv_audit.dispatch_runs("o/r", "a" * 40, "claude/x"), [])


class Output(unittest.TestCase):
    """The runner's PowerShell gives Python a cp1252 stdout: a non-ASCII path must print, not raise."""

    def test_a_non_ascii_path_prints_escaped_on_a_cp1252_stream(self):
        strict = io.TextIOWrapper(io.BytesIO(), encoding="cp1252")
        with self.assertRaises(UnicodeEncodeError):
            print("  docs/あ.md  (not a verdict input)", file=strict, flush=True)
        raw = io.BytesIO()
        out = io.TextIOWrapper(raw, encoding="cp1252")
        equiv_audit.safe_output(out)
        print("  docs/あ.md  (not a verdict input)", file=out, flush=True)
        self.assertIn(b"docs/\\u3042.md", raw.getvalue())

    def test_the_command_reconfigures_its_streams_at_entry(self):
        env = {**os.environ, "PYTHONIOENCODING": "cp1252"}
        done = subprocess.run([sys.executable, str(ROOT / "tools" / "equiv_audit.py"), "あ"], env=env,
                              capture_output=True, cwd=ROOT)
        err = done.stderr.decode("cp1252", "replace")
        self.assertEqual(done.returncode, 2, err)                          # (argparse's refusal, not a traceback)
        self.assertNotIn("UnicodeEncodeError", err)
        self.assertIn("\\u3042", err)


def subprocess_scripts(modules: set[Path]) -> set[Path]:
    """The tools/ scripts `modules` run as a subprocess, spelled `ROOT / "tools" / ... / "x.py"` inside a
    subprocess.run, Popen or check_output call (how port_lift.py runs tools/ghidra/pcode.py)."""
    def path_of(node):
        parts = []
        while isinstance(node, ast.BinOp) and isinstance(node.op, ast.Div) and isinstance(node.right, ast.Constant):
            parts.append(node.right.value)
            node = node.left
        return ROOT.joinpath(*reversed(parts)) if isinstance(node, ast.Name) and node.id == "ROOT" and parts else None
    found = set()
    for m in modules:
        for call in ast.walk(ast.parse(m.read_text(encoding="utf-8"))):
            if not (isinstance(call, ast.Call) and isinstance(call.func, ast.Attribute)
                    and call.func.attr in ("run", "Popen", "check_output")
                    and ast.unparse(call.func.value) == "subprocess"):
                continue
            for node in ast.walk(call):
                p = path_of(node)
                if p and p.suffix == ".py" and p.is_file():
                    found.add(p.resolve())
    return found


class InputSet(unittest.TestCase):
    """The paths a verdict depends on are the workflow's DECOMP_PATHS and EQUIV_TOOLS, read from it, not a copy."""

    def test_every_module_equiv_test_loads_or_runs_and_every_data_file_they_name_is_an_input(self):
        inputs = equiv_audit.verdict_inputs(WF_TEXT)
        tools = re.compile(equiv_audit.workflow_pattern(WF_TEXT, "EQUIV_TOOLS"))
        mods = closure(TOOLS / "equiv_test.py")
        paths = {p.relative_to(ROOT).as_posix() for p in mods}
        for p in mods:
            paths |= data_files(p)
        # The scripts the closure runs as a subprocess, derived from the calls, and the modules beside them they load
        # (pcode.py puts its own directory on sys.path for common.py).
        scripts = subprocess_scripts(mods)
        self.assertIn(TOOLS / "ghidra" / "pcode.py", scripts,
                      "port_lift.py's subprocess call of tools/ghidra/pcode.py is no longer found: follow it here")
        for s in scripts:
            run_by = {s} | imports(ast.parse(s.read_text(encoding="utf-8")), [s.parent])
            for q in run_by:
                rel = q.relative_to(ROOT).as_posix()
                paths.add(rel)
                self.assertTrue(tools.search(rel), f"{rel}: add it to EQUIV_TOOLS")
        self.assertIn("tools/ghidra/common.py", paths)
        paths.add("data/equivalence.csv")
        self.assertEqual(sorted(p for p in paths if not equiv_audit.verdict_input_paths([p], inputs)
                                and p not in equiv_audit.COMPARATOR), [])

    def test_the_comparator_and_the_build_attributes_are_listed(self):
        inputs = equiv_audit.verdict_inputs(WF_TEXT)
        self.assertEqual(sorted(equiv_audit.COMPARATOR), [WF, "tools/equiv_audit.py"])
        for p in equiv_audit.COMPARATOR:
            self.assertTrue(inputs.search(p), p)                  # (from_base() decides them, not the lists)
            self.assertEqual(equiv_audit.verdict_input_paths([p], inputs), [])
        self.assertTrue(inputs.search(".gitattributes"))
        for p in ("docs/maintaining.md", "tools/tests/test_equiv_audit.py", "tools/batch/lean/finish.py"):
            self.assertFalse(inputs.search(p), p)

    def test_no_copy_of_the_lists_is_refused(self):
        with self.assertRaises(ValueError):
            equiv_audit.verdict_inputs()
        with self.assertRaises(ValueError):
            equiv_audit.verdict_inputs(WF_TEXT, "env:\n  OTHER: x\n")

    def test_the_step_gives_the_branch_and_the_base(self):
        check = WF_TEXT[WF_TEXT.index("\n  check:"):WF_TEXT.index("\n  rejudge:")]
        self.assertIn("PR_BRANCH: ${{ github.event.pull_request.head.ref }}", check)
        self.assertIn("PR_BASE: ${{ github.event.pull_request.base.sha }}", check)
        for key in equiv_audit.INPUT_KEYS:
            self.assertTrue(equiv_audit.workflow_pattern(WF_TEXT, key))


if __name__ == "__main__":
    unittest.main()
