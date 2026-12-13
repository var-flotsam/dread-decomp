"""tools/equiv_audit.py past the cap: a full re-judge of an earlier commit of the pull request counts for its head
only when that commit is an ancestor of the head and no verdict input changed since (the owner, 2026-12-13: "Build
option 2"). The git half runs in a temporary repository; nothing reaches the network."""
import json
import re
import subprocess
import tempfile
import unittest
from pathlib import Path
from unittest import mock

from tools.tests import _path  # noqa: F401
from tools.tests.test_decomp_paths import TOOLS, closure, data_files
import equiv_audit

ROOT = Path(__file__).resolve().parents[2]


class Repo:
    """A throwaway git repository with no remote: a missing commit cannot be fetched."""

    def __init__(self, path: Path):
        self.path = path
        path.mkdir(parents=True)
        self.git("init", "-q")

    def git(self, *args: str) -> str:
        return subprocess.run(["git", "-c", "user.name=t", "-c", "user.email=t@example.com", "-c",
                               "core.autocrlf=false", *args], cwd=self.path, check=True, capture_output=True,
                              text=True).stdout.strip()

    def commit(self, files: dict[str, str], message: str = "c") -> str:
        for name, body in files.items():
            p = self.path / name
            p.parent.mkdir(parents=True, exist_ok=True)
            p.write_text(body, encoding="utf-8")
        self.git("add", "-A")
        self.git("commit", "-qm", message)
        return self.git("rev-parse", "HEAD")


BASE = {"src/a.cpp": "int a;\n", "include/a.h": "int a;\n", "data/equivalence.csv": "address\n",
        "docs/a.md": "a\n", "tools/equiv_audit.py": "#\n", ".github/workflows/check-local.yml": "#\n",
        "tools/equiv_test.py": "#\n", "tools/dread/symbolic.py": "#\n", "tools/batch/lean/finish.py": "#\n"}


def run(sha: str, ident: int, created: str, job: str = "success", conclusion: str = "success") -> dict:
    return {"databaseId": ident, "headSha": sha, "event": "workflow_dispatch", "conclusion": conclusion,
            "createdAt": created, "jobs": [{"name": "check", "conclusion": "success"},
                                           {"name": equiv_audit.REJUDGE_JOB, "conclusion": job}]}


class OlderHead(unittest.TestCase):
    def setUp(self):
        self.tmp = tempfile.TemporaryDirectory()
        self.repo = Repo(Path(self.tmp.name) / "repo")
        self.first = self.repo.commit(BASE, "first")
        self.inputs = equiv_audit.verdict_inputs()      # (the workflow's own lists)

    def tearDown(self):
        self.tmp.cleanup()

    def clean(self, commit: str, head: str) -> tuple[bool, str]:
        with mock.patch("builtins.print"):
            return equiv_audit.older_head_clean(commit, head, cwd=self.repo.path, inputs=self.inputs)

    def test_an_ancestor_with_only_other_paths_changed_is_accepted(self):
        # #1216's case: a later main brought a lean-batch tool, tests, documents, and the comparator's own two files.
        head = self.repo.commit({"tools/batch/lean/finish.py": "# fixed\n", "tools/tests/test_x.py": "#\n",
                                 "docs/a.md": "b\n", "tools/equiv_audit.py": "# newer\n",
                                 ".github/workflows/check-local.yml": "# newer\n"})
        ok, why = self.clean(self.first, head)
        self.assertTrue(ok, why)
        self.assertIn("none a verdict input", why)

    def test_a_verdict_input_changed_since_is_refused(self):
        for path in ("src/a.cpp", "include/a.h", "data/equivalence.csv", "tools/equiv_test.py",
                     "tools/dread/symbolic.py", "tools/ghidra/pcode.py", "lib/x/y.c", "data/functions/main_00.csv"):
            with self.subTest(path=path):
                self.repo.git("checkout", "-q", "--detach", self.first)
                head = self.repo.commit({path: f"changed {path}\n", "docs/a.md": f"{path}\n"})
                ok, why = self.clean(self.first, head)
                self.assertFalse(ok)
                self.assertIn(path, why)
                self.assertNotIn("docs/a.md", why)

    def test_a_commit_not_in_the_head_s_history_is_refused(self):
        # (a force-push: the run's commit is a sibling of the head, even with nothing of substance between them)
        self.repo.git("checkout", "-q", "-b", "side")
        side = self.repo.commit({"docs/a.md": "side\n"})
        self.repo.git("checkout", "-q", "--detach", self.first)
        head = self.repo.commit({"docs/a.md": "head\n"})
        ok, why = self.clean(side, head)
        self.assertFalse(ok)
        self.assertIn("not in the history", why)
        ok, _ = self.clean(head, self.first)               # (the head's descendant is not its ancestor either)
        self.assertFalse(ok)

    def test_a_merge_counts_by_its_content(self):
        # The run's commit R on the branch; main moves on; update-branch merges main into the branch.
        self.repo.git("branch", "-M", "main")
        self.repo.git("checkout", "-q", "-b", "pr")
        r = self.repo.commit({"data/equivalence.csv": "address\n0x1\n"}, "the pull request's rows")
        self.repo.git("checkout", "-q", "main")
        self.repo.commit({"docs/a.md": "main\n"}, "documents on main")
        self.repo.git("checkout", "-q", "pr")
        self.repo.git("merge", "-q", "--no-edit", "main")
        ok, why = self.clean(r, self.repo.git("rev-parse", "HEAD"))
        self.assertTrue(ok, why)
        self.repo.git("checkout", "-q", "main")
        self.repo.commit({"src/b.cpp": "int b;\n"}, "a source on main")
        self.repo.git("checkout", "-q", "pr")
        self.repo.git("merge", "-q", "--no-edit", "main")
        ok, why = self.clean(r, self.repo.git("rev-parse", "HEAD"))
        self.assertFalse(ok)
        self.assertIn("src/b.cpp", why)

    def test_a_git_failure_is_refused(self):
        head = self.repo.commit({"docs/a.md": "b\n"})
        ok, why = self.clean("e" * 40, head)               # (absent, and no remote to fetch it from)
        self.assertFalse(ok)
        self.assertIn("cannot compare", why)
        with mock.patch.object(equiv_audit, "git", side_effect=RuntimeError("git: not found")):
            ok, why = self.clean(self.first, head)
        self.assertFalse(ok)
        self.assertIn("not found", why)
        with mock.patch.object(equiv_audit, "WORKFLOW_PATH", Path(self.tmp.name) / "none.yml"), \
                mock.patch("builtins.print"):
            ok, _ = equiv_audit.older_head_clean(self.first, head, cwd=self.repo.path)   # (the lists unreadable)
        self.assertFalse(ok)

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
            ok, why = self.clean(self.first, head)
        self.assertTrue(ok, why)
        fetch = [a for a in calls if a[0] == "fetch"]
        self.assertEqual(fetch, [("fetch", "--no-tags", "--quiet", "--unshallow", "origin", self.first, head)])


class Accepted(unittest.TestCase):
    HEAD = "0" * 39 + "1"
    OLD, OLDER = "0" * 39 + "2", "0" * 39 + "3"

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
                run("0" * 39 + "6", 9, "2026-12-14T01:00:00Z", conclusion="failure")]
        asked = []

        def older(sha):
            asked.append(sha)
            return (sha != "0" * 39 + "4", "checked")
        ok, why = equiv_audit.over_cap_accepted(self.HEAD, True, runs, older)
        self.assertTrue(ok)
        self.assertIn("run 5", why)
        self.assertEqual(asked, ["0" * 39 + "4", self.OLD])                 # (newest first; the older never asked)

    def test_pr_rows_takes_the_branch_from_the_environment_and_prints_the_run(self):
        with tempfile.TemporaryDirectory() as tmp:
            t = Path(tmp)
            (t / "eq.csv").write_text("address,digest,verdict,rules,detail\n" + "".join(
                f"{a:#x},a3:x,proved,14,\n" for a in range(1, 30)), encoding="utf-8")
            equiv_audit.write_addresses(t / "rows.txt", list(range(1, 30)))
            seen = {}

            def runs(repo, head, branch):
                seen.update(repo=repo, head=head, branch=branch)
                return [run(self.OLD, 5, "2026-12-12T00:00:00Z")]
            argv = ["equiv_audit.py", "pr-rows", "--version", "2.1.0", "--table", str(t / "eq.csv"), "--rows",
                    str(t / "rows.txt"), "--out", str(t / "out.txt"), "--head", self.HEAD, "--repo", "o/r",
                    "--over-cap-label"]
            with mock.patch("sys.argv", argv), mock.patch.dict("os.environ", {"PR_BRANCH": "claude/x"}), \
                    mock.patch.object(equiv_audit, "dispatch_runs", runs), \
                    mock.patch.object(equiv_audit, "older_head_clean", lambda sha, head: (True, "2 paths, none")), \
                    mock.patch("builtins.print") as out:
                rc = equiv_audit.main()
            said = " ".join(str(c[0][0]) for c in out.call_args_list if c[0])
            self.assertEqual(rc, 0)
            self.assertEqual(seen, {"repo": "o/r", "head": self.HEAD, "branch": "claude/x"})
            self.assertIn(f"run 5 re-judged every claim on {self.OLD[:12]}", said)
            self.assertEqual(len(equiv_audit.read_addresses([f"@{t / 'out.txt'}"])), equiv_audit.CAP)


class DispatchRuns(unittest.TestCase):
    def test_the_head_and_the_branch_are_both_looked_up_and_merged(self):
        calls = []

        def gh(cmd, **kw):
            calls.append(cmd)
            if cmd[1:3] == ["run", "list"]:
                ident = 1 if "--commit" in cmd else 2
                out = [{"databaseId": 1, "headSha": "a"}] + ([{"databaseId": ident, "headSha": "b"}])
            else:
                out = {"jobs": [{"name": equiv_audit.REJUDGE_JOB, "conclusion": "success"}]}
            return subprocess.CompletedProcess(cmd, 0, json.dumps(out), "")
        with mock.patch("subprocess.run", gh):
            got = equiv_audit.dispatch_runs("o/r", "a" * 40, "claude/x")
        self.assertEqual(sorted(r["databaseId"] for r in got), [1, 2])
        lists = [c for c in calls if c[1:3] == ["run", "list"]]
        self.assertTrue(any("--commit" in c and "a" * 40 in c for c in lists))
        self.assertTrue(any("--branch" in c and "claude/x" in c for c in lists))
        self.assertTrue(all(c[c.index("--event") + 1] == "workflow_dispatch" for c in lists))

    def test_gh_unreachable_gives_none(self):
        def gh(cmd, **kw):
            if "--branch" in cmd:
                return subprocess.CompletedProcess(cmd, 1, "", "HTTP 502")
            return subprocess.CompletedProcess(cmd, 0, "[]", "")
        with mock.patch("subprocess.run", gh), mock.patch("builtins.print"):
            self.assertEqual(equiv_audit.dispatch_runs("o/r", "a" * 40, "claude/x"), [])
        with mock.patch("subprocess.run", side_effect=OSError("no gh")), mock.patch("builtins.print"):
            self.assertEqual(equiv_audit.dispatch_runs("o/r", "a" * 40, "claude/x"), [])


class InputSet(unittest.TestCase):
    """The paths a verdict depends on are the workflow's DECOMP_PATHS and EQUIV_TOOLS, read from it, not a copy."""

    def test_every_module_equiv_test_loads_and_every_data_file_they_name_is_an_input(self):
        inputs = equiv_audit.verdict_inputs()
        mods = closure(TOOLS / "equiv_test.py")
        paths = {p.relative_to(ROOT).as_posix() for p in mods}
        for p in mods:
            paths |= data_files(p)
        # port_lift.py runs tools/ghidra/pcode.py (which loads common.py beside it) for the P-code the cache lacks.
        paths |= {"tools/ghidra/pcode.py", "tools/ghidra/common.py", "data/equivalence.csv"}
        self.assertEqual(sorted(p for p in paths if not equiv_audit.verdict_input_paths([p], inputs)), [])

    def test_the_p_code_scripts_are_proof_tools(self):
        text = equiv_audit.WORKFLOW_PATH.read_text(encoding="utf-8")
        tools = re.compile(equiv_audit.workflow_pattern(text, "EQUIV_TOOLS"))
        decomp = re.compile(equiv_audit.workflow_pattern(text, "DECOMP_PATHS"))
        for p in ("tools/ghidra/pcode.py", "tools/ghidra/common.py"):
            self.assertTrue(tools.search(p) and decomp.search(p), p)

    def test_only_the_comparator_is_excepted(self):
        inputs = equiv_audit.verdict_inputs()
        self.assertEqual(sorted(equiv_audit.COMPARATOR), [".github/workflows/check-local.yml", "tools/equiv_audit.py"])
        for p in equiv_audit.COMPARATOR:
            self.assertTrue(inputs.search(p), p)                  # (matched, so the exception is what lets them by)
            self.assertEqual(equiv_audit.verdict_input_paths([p], inputs), [])
        for p in ("docs/maintaining.md", "tools/tests/test_equiv_audit.py", "tools/batch/lean/finish.py"):
            self.assertFalse(inputs.search(p), p)

    def test_the_step_gives_the_branch_and_the_workflow_keeps_one_line_lists(self):
        text = equiv_audit.WORKFLOW_PATH.read_text(encoding="utf-8")
        check = text[text.index("\n  check:"):text.index("\n  rejudge:")]
        self.assertIn("PR_BRANCH: ${{ github.event.pull_request.head.ref }}", check)
        for key in equiv_audit.INPUT_KEYS:
            self.assertTrue(equiv_audit.workflow_pattern(text, key))


if __name__ == "__main__":
    unittest.main()
