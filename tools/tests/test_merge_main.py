"""tools/merge_main.py: main merged into a pull request's branch here with the table driver, and the main checkout
fast-forwarded only when that is safe.

Real git in throwaway repositories (a bare `origin` and a clone with a second worktree); gh is never called: the pull
request's fields are given to update() directly. Nothing here reaches the network.
"""

import json
import os
import shlex
import shutil
import subprocess
import sys
import tempfile
import unittest
from pathlib import Path

from tools.tests import _path  # noqa: F401
import merge_main

ROOT = Path(__file__).resolve().parents[2]
TABLE = "data/equivalence.csv"   # a keyed table (tools/table_merge.py)
GIT_TIMEOUT = 60


def pr_fields(sha: str, branch: str = "claude/x", **over) -> dict:
    out = {"number": 7, "state": "OPEN", "isDraft": False, "headRefOid": sha, "headRefName": branch,
           "baseRefName": "main", "isCrossRepository": False, "headRepositoryOwner": {"login": "var-flotsam"},
           "headRepository": {"name": "dread-decomp"}}
    out.update(over)
    return out


class Updatable(unittest.TestCase):
    def test_what_may_be_updated(self):
        sha = "b" * 40
        self.assertEqual(merge_main.updatable(pr_fields(sha), sha), "")
        cases = {
            "closed": pr_fields(sha, state="CLOSED"),
            "a draft": pr_fields(sha, isDraft=True),
            "not a claude/* branch": pr_fields(sha, branch="main"),
            "a fork's branch": pr_fields(sha, isCrossRepository=True),
            "not var-flotsam/dread-decomp": pr_fields(sha, headRepositoryOwner={"login": "someone"}),
            "not main": pr_fields(sha, baseRefName="claude/base"),
            "not a commit id": pr_fields("abc"),
            "its head moved": pr_fields("c" * 40),
        }
        for why, fields in cases.items():
            with self.subTest(why=why):
                got = merge_main.updatable(fields, sha)
                self.assertTrue(got, why)
        self.assertIn("fork", merge_main.updatable(pr_fields(sha, isCrossRepository=True), sha))
        self.assertIn("moved", merge_main.updatable(pr_fields("c" * 40), sha))
        self.assertTrue(merge_main.updatable(None, sha))
        self.assertTrue(merge_main.updatable(pr_fields(sha, branch="claude/../main"), sha))

    def test_an_expect_that_is_not_a_commit_id_is_a_setup_error(self):
        with self.assertRaises(merge_main.Setup):
            merge_main.update(ROOT, 7, "HEAD", pr=pr_fields("b" * 40))


def git_env() -> dict:
    return {**os.environ, **merge_main.NO_PROMPT}


class Repos(unittest.TestCase):
    """origin (bare), `seed` (where branches are made) and `clone` (the merging session's clone, its main checkout on
    main) with a second worktree `session` on a branch of its own."""

    def setUp(self):
        self.tmp = tempfile.TemporaryDirectory()
        t = Path(self.tmp.name)
        self.origin = t / "origin.git"
        self.seed = t / "seed"
        self.clone = t / "clone"
        self.session = t / "session"
        self.quiet("git", "init", "-q", "--bare", "-b", "main", str(self.origin))
        self.quiet("git", "init", "-q", "-b", "main", str(self.seed))
        self.git(self.seed, "remote", "add", "origin", str(self.origin))
        self.commit(self.seed, {
            ".gitattributes": f"{TABLE} merge=table\n",
            "tools/table_merge.py": (ROOT / "tools" / "table_merge.py").read_text(encoding="utf-8"),
            TABLE: "address,verdict\n0x10,a\n0x30,c\n",
            "src/a.cpp": "int a = 0;\n"})
        self.git(self.seed, "push", "-q", "origin", "main")
        self.quiet("git", "clone", "-q", "-c", "core.autocrlf=false", str(self.origin), str(self.clone))
        for k, v in (("user.name", "merger"), ("user.email", "merger@example.com"),
                     ("merge.table.driver", f"{shlex.quote(sys.executable)} tools/table_merge.py %O %A %B %P")):
            self.git(self.clone, "config", k, v)
        self.git(self.clone, "worktree", "add", "-q", "-b", "claude/session", str(self.session))

    def tearDown(self):
        self.tmp.cleanup()

    def quiet(self, *cmd: str) -> None:
        subprocess.run(cmd, check=True, capture_output=True, stdin=subprocess.DEVNULL, env=git_env(),
                       timeout=GIT_TIMEOUT)

    def git(self, cwd: Path, *args: str) -> str:
        return subprocess.run(["git", "-c", "user.name=t", "-c", "user.email=t@example.com", "-c",
                               "core.autocrlf=false", *args], cwd=cwd, check=True, capture_output=True, text=True,
                              encoding="utf-8", stdin=subprocess.DEVNULL, env=git_env(),
                              timeout=GIT_TIMEOUT).stdout.strip()

    def commit(self, repo: Path, files: dict[str, str], message: str = "c") -> str:
        for name, body in files.items():
            p = repo / name
            p.parent.mkdir(parents=True, exist_ok=True)
            p.write_text(body, encoding="utf-8", newline="\n")
        self.git(repo, "add", "-A")
        self.git(repo, "commit", "-qm", message)
        return self.git(repo, "rev-parse", "HEAD")

    def branch(self, name: str, files: dict[str, str]) -> str:
        self.git(self.seed, "checkout", "-q", "-b", name, "main")
        sha = self.commit(self.seed, files, f"work on {name}")
        self.git(self.seed, "push", "-q", "origin", name)
        self.git(self.seed, "checkout", "-q", "main")
        return sha

    def move_main(self, files: dict[str, str]) -> str:
        self.git(self.seed, "checkout", "-q", "main")
        sha = self.commit(self.seed, files, "main moves")
        self.git(self.seed, "push", "-q", "origin", "main")
        return sha

    def on_origin(self, ref: str) -> str:
        return self.git(self.origin, "rev-parse", ref)

    def worktrees(self) -> int:
        return sum(1 for ln in self.git(self.clone, "worktree", "list", "--porcelain").splitlines()
                   if ln.startswith("worktree "))


class Update(Repos):
    def test_a_table_conflict_by_line_merges_by_row_and_is_pushed(self):
        head = self.branch("claude/x", {TABLE: "address,verdict\n0x10,a\n0x20,x\n0x30,c\n"})
        main = self.move_main({TABLE: "address,verdict\n0x10,a\n0x25,m\n0x30,c\n"})
        before = (self.git(self.session, "rev-parse", "HEAD"), self.git(self.session, "status", "--porcelain"))
        line = merge_main.update(self.session, 7, head, pr=pr_fields(head))
        self.assertIn("pushed", line)
        tip = self.on_origin("refs/heads/claude/x")
        self.assertEqual(self.git(self.origin, "rev-parse", f"{tip}^1"), head)
        self.assertEqual(self.git(self.origin, "rev-parse", f"{tip}^2"), main)
        self.assertEqual(self.git(self.origin, "log", "-1", "--format=%s", tip), "Merge branch 'main' into claude/x")
        self.assertEqual(self.git(self.origin, "show", f"{tip}:{TABLE}"),
                         "address,verdict\n0x10,a\n0x20,x\n0x25,m\n0x30,c")
        # the session's own checkout was not touched, the scratch worktree and the fetched ref are gone
        self.assertEqual((self.git(self.session, "rev-parse", "HEAD"),
                          self.git(self.session, "status", "--porcelain")), before)
        self.assertEqual(self.worktrees(), 2)
        self.assertEqual(self.git(self.clone, "for-each-ref", "refs/merge-main/"), "")

    def test_a_real_conflict_pushes_nothing_and_names_the_file(self):
        head = self.branch("claude/x", {"src/a.cpp": "int a = 1;\n"})
        self.move_main({"src/a.cpp": "int a = 2;\n"})
        with self.assertRaises(merge_main.Stop) as e:
            merge_main.update(self.session, 7, head, pr=pr_fields(head))
        self.assertIn("src/a.cpp", str(e.exception))
        self.assertIn("nothing was pushed", str(e.exception))
        self.assertEqual(self.on_origin("refs/heads/claude/x"), head)
        self.assertEqual(self.worktrees(), 2)

    def test_a_head_that_moved_is_refused(self):
        head = self.branch("claude/x", {"src/b.cpp": "int b;\n"})
        self.move_main({"src/c.cpp": "int c;\n"})
        old = self.git(self.seed, "rev-parse", "main~1")
        with self.assertRaises(merge_main.Stop) as e:
            merge_main.update(self.session, 7, old, pr=pr_fields(old))
        self.assertIn("not " + old[:12], str(e.exception))
        self.assertEqual(self.on_origin("refs/heads/claude/x"), head)
        with self.assertRaises(merge_main.Stop):   # what gh reports differs from what was decided on
            merge_main.update(self.session, 7, head, pr=pr_fields(old))

    def test_a_branch_that_holds_main_is_left_alone(self):
        head = self.branch("claude/x", {"src/b.cpp": "int b;\n"})
        line = merge_main.update(self.session, 7, head, pr=pr_fields(head))
        self.assertIn("nothing to merge", line)
        self.assertEqual(self.on_origin("refs/heads/claude/x"), head)

    def test_no_push_merges_and_pushes_nothing(self):
        head = self.branch("claude/x", {"src/b.cpp": "int b;\n"})
        self.move_main({"src/c.cpp": "int c;\n"})
        line = merge_main.update(self.session, 7, head, push=False, pr=pr_fields(head))
        self.assertIn("cleanly", line)
        self.assertEqual(self.on_origin("refs/heads/claude/x"), head)
        self.assertEqual(self.worktrees(), 2)

    def test_without_the_driver_the_table_conflicts_and_says_so(self):
        self.git(self.clone, "config", "--unset", "merge.table.driver")
        self.assertIn("no merge.table.driver", merge_main.driver_note(self.clone))
        head = self.branch("claude/x", {TABLE: "address,verdict\n0x10,a\n0x20,x\n0x30,c\n"})
        self.move_main({TABLE: "address,verdict\n0x10,a\n0x25,m\n0x30,c\n"})
        with self.assertRaises(merge_main.Stop) as e:
            merge_main.update(self.session, 7, head, pr=pr_fields(head))
        self.assertIn(TABLE, str(e.exception))


class FastForward(Repos):
    def advance(self) -> str:
        return self.move_main({"src/b.cpp": "int b;\n"})

    def lock(self, worktree: Path | str, body: str | None = None) -> None:
        d = self.clone / "build" / "check" / "2.1.0"
        d.mkdir(parents=True, exist_ok=True)
        holder = {"pid": 1, "host": "h", "worktree": str(worktree), "command": "check.py", "started": 0,
                  "token": "t"}
        (d / merge_main.LOCK).write_text(body if body is not None else json.dumps(holder), encoding="utf-8")

    def test_a_clean_main_checkout_on_main_moves(self):
        main = self.advance()
        ok, line = merge_main.fast_forward(self.session)
        self.assertTrue(ok, line)
        self.assertEqual(self.git(self.clone, "rev-parse", "HEAD"), main)
        ok, line = merge_main.fast_forward(self.session)
        self.assertTrue(ok)
        self.assertIn("already", line)

    def test_what_keeps_it_where_it_is(self):
        before = self.git(self.clone, "rev-parse", "HEAD")
        self.advance()
        # another branch checked out
        self.git(self.clone, "checkout", "-q", "-b", "claude/other")
        ok, line = merge_main.fast_forward(self.session)
        self.assertFalse(ok)
        self.assertIn("not main", line)
        self.assertIn("merge --ff-only origin/main", line)
        self.git(self.clone, "checkout", "-q", "main")
        # a changed tracked file
        (self.clone / "src" / "a.cpp").write_text("int a = 9;\n", encoding="utf-8", newline="\n")
        ok, line = merge_main.fast_forward(self.session)
        self.assertFalse(ok)
        self.assertIn("src/a.cpp", line)
        self.git(self.clone, "checkout", "--", "src/a.cpp")
        # a check.py of its own holds the lock; an unreadable lock counts as one
        self.lock(self.clone)
        ok, line = merge_main.fast_forward(self.session)
        self.assertFalse(ok)
        self.assertIn("check.py runs there", line)
        self.lock(self.clone, body="not json")
        ok, line = merge_main.fast_forward(self.session)
        self.assertFalse(ok)
        self.assertIn("no holder that can be read", line)
        self.assertEqual(self.git(self.clone, "rev-parse", "HEAD"), before)

    def test_another_worktrees_check_does_not_hold_it_back(self):
        main = self.advance()
        self.lock(self.session)
        ok, line = merge_main.fast_forward(self.session)
        self.assertTrue(ok, line)
        self.assertEqual(self.git(self.clone, "rev-parse", "HEAD"), main)

    def test_an_untracked_file_does_not_hold_it_back(self):
        main = self.advance()
        (self.clone / "notes.txt").write_text("x\n", encoding="utf-8")
        ok, line = merge_main.fast_forward(self.session)
        self.assertTrue(ok, line)
        self.assertEqual(self.git(self.clone, "rev-parse", "HEAD"), main)


@unittest.skipUnless(shutil.which("bash"), "needs bash")
class Script(unittest.TestCase):
    def test_the_usage(self):
        r = subprocess.run([sys.executable, str(ROOT / "tools" / "merge_main.py"), "update", "7"], capture_output=True,
                           text=True)
        self.assertEqual(r.returncode, 2)   # --expect is required
        self.assertIn("--expect", r.stderr)

    def test_self_contained(self):
        # merge.sh runs main's copy with python -I from a temporary folder: only the standard library
        text = (ROOT / "tools" / "merge_main.py").read_text(encoding="utf-8")
        for line in text.splitlines():
            if line.startswith(("import ", "from ")) and "__future__" not in line:
                module = line.split()[1].split(".")[0]
                self.assertIn(module, sys.stdlib_module_names, line)


if __name__ == "__main__":
    unittest.main()
