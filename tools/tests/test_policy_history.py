"""tools/policy_check.py over history (--commits, --push) and tools/hooks/pre-push, run by git itself against a
throwaway bare repository in a temporary directory. The forbidden content is assembled at run time so this file
itself passes the check; no game data, and nothing is pushed anywhere but the temporary repository."""

import io
import os
import subprocess
import sys
import tempfile
import unittest
from contextlib import redirect_stdout
from pathlib import Path

from tools.tests import _path  # noqa: F401
import policy_check

HOOKS = Path(__file__).resolve().parent.parent / "hooks"
HOME = "C:" + "\\Users\\" + "someone" + "\\notes.txt"   # a home-directory path with a user name in it


def git(cwd: Path, *args: str, check: bool = True, env: dict | None = None) -> subprocess.CompletedProcess:
    return subprocess.run(["git", *args], cwd=cwd, capture_output=True, text=True, check=check, env=env)


class Repo(unittest.TestCase):
    def setUp(self):
        self.tmp = tempfile.TemporaryDirectory()
        self.addCleanup(self.tmp.cleanup)
        base = Path(self.tmp.name)
        self.remote = base / "remote.git"
        git(base, "init", "-q", "--bare", str(self.remote))
        self.repo = base / "work"
        self.repo.mkdir()
        git(self.repo, "init", "-q", "-b", "main")
        git(self.repo, "config", "user.email", "t@example.com")
        git(self.repo, "config", "user.name", "t")
        git(self.repo, "config", "core.hooksPath", "")   # no hooks unless a test sets them
        git(self.repo, "remote", "add", "origin", str(self.remote))
        self.commit({"README.md": "clean\n"}, "one")
        git(self.repo, "push", "-q", "origin", "main")

    def commit(self, files: dict[str, str | None], msg: str) -> str:
        for name, text in files.items():
            p = self.repo / name
            if text is None:
                p.unlink()
            else:
                p.parent.mkdir(parents=True, exist_ok=True)
                p.write_text(text, encoding="utf-8")
        git(self.repo, "add", "-A")
        git(self.repo, "commit", "-q", "-m", msg)
        return git(self.repo, "rev-parse", "HEAD").stdout.strip()


class History(Repo):
    def check(self, include, exclude, all_remotes=False):
        buf = io.StringIO()
        with redirect_stdout(buf):
            rc = policy_check.check_blobs(self.repo, include, exclude, all_remotes, "t")
        return rc, buf.getvalue()

    def test_content_taken_out_in_a_later_commit_is_caught(self):
        git(self.repo, "checkout", "-q", "-b", "topic")
        self.commit({"notes.md": f"see {HOME}\n"}, "add")
        self.commit({"notes.md": None}, "take out")
        rc, out = self.check(["topic"], ["main"])
        self.assertEqual(rc, 1, out)
        self.assertIn("notes.md", out)
        self.assertIn("home path", out)
        # the final tree alone is clean: the old check would pass it
        self.assertFalse((self.repo / "notes.md").exists())

    def test_paths_and_sizes(self):
        git(self.repo, "checkout", "-q", "-b", "topic")
        self.commit({"build/x.txt": "x\n", "big.txt": "a" * (policy_check.MAX_BYTES + 1), "ok.md": "fine\n"}, "add")
        rc, out = self.check(["topic"], ["main"])
        self.assertEqual(rc, 1)
        self.assertIn("build/x.txt", out)
        self.assertIn("big.txt", out)
        self.assertNotIn("ok.md (", out)
        self.assertIn("3 blobs", out)

    def test_only_new_blobs_are_read(self):
        git(self.repo, "checkout", "-q", "-b", "topic")
        self.commit({"a.md": "a\n"}, "a")
        blobs = policy_check.added_blobs(self.repo, ["topic"], [], all_remotes=True)
        self.assertEqual([p for _, p in blobs], ["a.md"])   # README.md is on origin/main already

    def test_push_ranges(self):
        z = policy_check.ZERO
        inc, exc = policy_check.push_ranges([
            f"refs/heads/a {'1' * 40} refs/heads/a {'2' * 40}",
            f"refs/heads/new {'3' * 40} refs/heads/new {z}",
            f"(delete) {z} refs/heads/gone {'4' * 40}",
            "",
        ])
        self.assertEqual(inc, ["1" * 40, "3" * 40])
        self.assertEqual(exc, ["2" * 40, "4" * 40])
        self.assertEqual(policy_check.push_ranges([f"(delete) {z} refs/heads/gone {'4' * 40}"])[0], [])


class Tree(Repo):
    """--tree: the tree a commit not made yet would hold (coord.py finish builds it with `git write-tree` in a
    temporary index, untracked files included), read from its blobs."""

    def tree(self) -> str:
        index = Path(self.tmp.name) / "tmp.index"
        env = {**os.environ, "GIT_INDEX_FILE": str(index)}
        git(self.repo, "read-tree", "HEAD", env=env)
        git(self.repo, "add", "-A", env=env)
        return git(self.repo, "write-tree", env=env).stdout.strip()

    def check(self, tree: str):
        buf = io.StringIO()
        with redirect_stdout(buf):
            rc = policy_check.check_tree(self.repo, tree, "main")
        return rc, buf.getvalue()

    def test_untracked_and_modified_files_are_read_from_the_tree(self):
        git(self.repo, "checkout", "-q", "-b", "topic")
        self.commit({"kept.md": "fine\n", "gone.md": "x\n"}, "topic")
        (self.repo / "new dir").mkdir()
        (self.repo / "new dir" / "café.md").write_text(f"see {HOME}\n", encoding="utf-8")   # untracked
        (self.repo / "kept.md").write_text("a" * (policy_check.MAX_BYTES + 1), encoding="utf-8")  # modified
        (self.repo / "gone.md").unlink()
        tree = self.tree()
        rc, out = self.check(tree)
        self.assertEqual(rc, 1, out)
        self.assertIn("new dir/café.md", out)
        self.assertIn("home path", out)
        self.assertIn("kept.md", out)
        self.assertIn(f"policy: 2 files of tree {tree[:12]} changed since main checked, 2 problems", out)
        self.assertEqual(git(self.repo, "status", "--porcelain").stdout.count("??"), 1)   # the real index as it was

    def test_a_path_the_console_cannot_encode_is_shown_escaped(self):
        git(self.repo, "checkout", "-q", "-b", "topic")
        (self.repo / "名前.md").write_text(f"see {HOME}\n", encoding="utf-8")
        raw = io.BytesIO()
        console = io.TextIOWrapper(raw, encoding="cp1252", errors="strict")   # a Windows console's code page
        with redirect_stdout(console):
            rc = policy_check.check_tree(self.repo, self.tree(), "main")
        console.flush()
        out = raw.getvalue().decode("cp1252")
        self.assertEqual(rc, 1, out)
        self.assertIn("policy: \\u540d\\u524d.md (blob ", out)
        self.assertIn("home path", out)
        self.assertIn("1 problems", out)

    def test_a_clean_tree_passes(self):
        git(self.repo, "checkout", "-q", "-b", "topic")
        (self.repo / "ok.md").write_text("fine\n", encoding="utf-8")
        rc, out = self.check(self.tree())
        self.assertEqual(rc, 0, out)
        self.assertIn("1 files of tree", out)


class PrePushHook(Repo):
    """The hook as git runs it: a clean push goes through, a forbidden blob anywhere in the pushed commits stops
    the push, and a push that only deletes passes."""

    def setUp(self):
        super().setUp()
        git(self.repo, "config", "core.hooksPath", str(HOOKS))
        self.env = dict(os.environ, DREAD_PYTHON=sys.executable)

    def push(self, *args: str) -> subprocess.CompletedProcess:
        return git(self.repo, "push", "origin", *args, check=False, env=self.env)

    def remote_has(self, branch: str) -> bool:
        return git(self.remote, "rev-parse", "--verify", "-q", f"refs/heads/{branch}", check=False).returncode == 0

    def test_clean_push(self):
        git(self.repo, "checkout", "-q", "-b", "clean")
        self.commit({"a.md": "fine\n"}, "a")
        r = self.push("clean")
        self.assertEqual(r.returncode, 0, r.stderr)
        self.assertIn("1 blobs pushed", r.stdout + r.stderr)
        self.assertTrue(self.remote_has("clean"))

    def test_forbidden_blob_in_an_earlier_commit_stops_the_push(self):
        git(self.repo, "checkout", "-q", "-b", "dirty")
        self.commit({"notes.md": f"see {HOME}\n"}, "add")
        self.commit({"notes.md": None}, "take out")
        r = self.push("dirty")
        self.assertNotEqual(r.returncode, 0)
        self.assertIn("home path", r.stdout + r.stderr)
        self.assertFalse(self.remote_has("dirty"))

    def test_a_deletion_passes(self):
        git(self.repo, "checkout", "-q", "-b", "gone")
        self.commit({"a.md": "fine\n"}, "a")
        self.assertEqual(self.push("gone").returncode, 0)
        r = self.push("--delete", "gone")
        self.assertEqual(r.returncode, 0, r.stderr)
        self.assertIn("0 blobs pushed", r.stdout + r.stderr)
        self.assertFalse(self.remote_has("gone"))


if __name__ == "__main__":
    unittest.main()
