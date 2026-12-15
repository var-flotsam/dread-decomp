"""tools/worktree_setup.py: which inputs a worktree gets, that nothing existing is replaced, and that --remove never
deletes through a link.

Everything happens between two temporary folders standing in for the checkouts; no git (a fake one), no dump.
"""

import contextlib
import io
import os
import subprocess
import tempfile
import unittest
from pathlib import Path
from unittest import mock

from tools.tests import _path  # noqa: F401
import worktree_setup as ws


class Provide(unittest.TestCase):
    def setUp(self):
        self.tmp = tempfile.TemporaryDirectory()
        self.addCleanup(self.tmp.cleanup)
        self.src, self.dst = Path(self.tmp.name) / "main", Path(self.tmp.name) / "tree"
        (self.src / "orig" / "2.1.0").mkdir(parents=True)
        (self.src / "orig" / "2.1.0" / "main.elf").write_text("dump")
        (self.src / "build" / "recon" / "2.1.0").mkdir(parents=True)
        (self.src / "build" / "recon" / "2.1.0" / "main_eh_functions.json").write_text("[]")
        (self.src / "build" / "port").mkdir()
        for name in ("abi_facts_v9.pickle", "abi_facts_v15.pickle", "pcode_cache.pickle"):
            (self.src / "build" / "port" / name).write_text(name)
        self.dst.mkdir()

    def states(self, oracle=False, dry=False) -> dict[str, str]:
        return {i.path: ws.provide(i, self.src, self.dst, dry) for i in ws.items(self.src, "2.1.0", oracle)}

    def test_links_and_copies(self):
        s = self.states()
        self.assertEqual(s["orig"], "linked")
        self.assertEqual(s["build/recon/2.1.0"], "copied")
        # The link reads the source's files; the copy is a file of its own.
        self.assertEqual((self.dst / "orig" / "2.1.0" / "main.elf").read_text(), "dump")
        copy = self.dst / "build" / "recon" / "2.1.0" / "main_eh_functions.json"
        copy.write_text("changed")
        self.assertEqual((self.src / "build" / "recon" / "2.1.0" / "main_eh_functions.json").read_text(), "[]")

    def test_missing_sources_are_reported(self):
        s = self.states()
        self.assertEqual(s[".venv"], "no source")                # required: main() fails on it
        self.assertEqual(s["build/ghidra_export"], "no source")  # optional
        required = {i.path: i.required for i in ws.items(self.src, "2.1.0", False)}
        self.assertTrue(required[".venv"])
        self.assertFalse(required["build/ghidra_export"])

    def test_existing_paths_are_kept(self):
        (self.dst / "orig").mkdir()
        (self.dst / "orig" / "mine").write_text("keep")
        self.assertEqual(self.states()["orig"], "present")
        self.assertEqual((self.dst / "orig" / "mine").read_text(), "keep")
        self.assertEqual(self.states()["build/recon/2.1.0"], "present")  # a second run changes nothing

    def test_check_changes_nothing(self):
        s = self.states(dry=True)
        self.assertEqual((s["orig"], s["build/recon/2.1.0"]), ("missing", "missing"))
        self.assertEqual(list(self.dst.iterdir()), [])

    def test_oracle_takes_the_newest_facts(self):
        s = self.states(oracle=True)
        self.assertEqual(s["build/port/abi_facts_v15.pickle"], "copied")
        self.assertNotIn("build/port/abi_facts_v9.pickle", s)
        self.assertEqual((self.dst / "build" / "port" / "pcode_cache.pickle").read_text(), "pcode_cache.pickle")

    def test_oracle_without_facts(self):
        for p in (self.src / "build" / "port").glob("abi_facts_*"):
            p.unlink()
        self.assertEqual(self.states(oracle=True)["build/port/abi_facts_v*.pickle"], "no source")


def reckless_delete(tree: Path) -> None:
    """The worst `git worktree remove` there could be: a recursive delete that follows every link it meets."""
    for here, dirs, files in os.walk(tree, topdown=False, followlinks=True):
        for f in files:
            os.chmod(os.path.join(here, f), 0o666)
            os.unlink(os.path.join(here, f))
        for d in dirs:
            p = os.path.join(here, d)
            if os.path.islink(p):
                os.unlink(p)
            else:
                os.rmdir(p)
    os.rmdir(tree)


class Remove(unittest.TestCase):
    """--remove unlinks every link of the worktree before git deletes it, so nothing behind a link is deleted."""

    def setUp(self):
        self.tmp = tempfile.TemporaryDirectory()
        self.addCleanup(self.tmp.cleanup)
        base = Path(self.tmp.name)
        self.main, self.tree = base / "main", base / "tree"
        for d in ("orig", "build", "elsewhere"):
            (self.main / d).mkdir(parents=True)
            (self.main / d / "keep.txt").write_text(d)
        (self.main / ".git").mkdir()
        (self.tree / "src").mkdir(parents=True)
        (self.tree / "src" / "a.cpp").write_text("int a;")
        (self.tree / ".git").write_text("gitdir: elsewhere")
        ws.link_dir(self.main / "orig", self.tree / "orig")
        ws.link_dir(self.main / "build", self.tree / "build")
        ws.link_dir(self.main / "elsewhere", self.tree / "src" / "deep")   # one more, below the top
        self.status = ""
        self.listed = [f"worktree {self.main.as_posix()}\nHEAD 1111\nbranch refs/heads/main\n",
                       f"worktree {self.tree.as_posix()}\nHEAD 2222\nbranch refs/heads/topic\n"]
        self.holders = ""   # what for-each-ref --contains lists
        self.calls: list[list[str]] = []

    def fake_git(self, cmd, cwd):
        self.calls.append(cmd)
        if cmd[1] == "status":
            return subprocess.CompletedProcess(cmd, 0, self.status, "")
        if cmd[1:3] == ["worktree", "list"]:
            return subprocess.CompletedProcess(cmd, 0, "\n".join(self.listed), "")
        if cmd[1] == "for-each-ref":
            return subprocess.CompletedProcess(cmd, 0, self.holders, "")
        if cmd[1:3] == ["worktree", "remove"]:
            reckless_delete(Path(cmd[-1]))
            return subprocess.CompletedProcess(cmd, 0, "", "")
        raise AssertionError(f"unexpected command {cmd}")

    def remove(self) -> int:
        with mock.patch.object(ws, "run", self.fake_git), contextlib.redirect_stdout(io.StringIO()) as out:
            rc = ws.remove_worktree(self.tree, self.main)
        self.out = out.getvalue()
        return rc

    def kept(self) -> dict[str, bool]:
        return {d: (self.main / d / "keep.txt").is_file() for d in ("orig", "build", "elsewhere")}

    def test_finds_every_link_without_following_one(self):
        self.assertEqual([p.relative_to(self.tree).as_posix() for p in ws.links_in(self.tree)],
                         ["build", "orig", "src/deep"])

    def test_never_deletes_through_a_link(self):
        self.assertEqual(self.remove(), 0)
        self.assertFalse(self.tree.exists())
        self.assertEqual(self.kept(), {"orig": True, "build": True, "elsewhere": True})
        self.assertIn("unlinked   orig", self.out)
        self.assertEqual(self.calls[-1][:4], ["git", "worktree", "remove", "--force"])

    def test_a_worktree_with_changes_is_refused(self):
        self.status = " M src/a.cpp\n"
        self.assertEqual(self.remove(), 1)
        self.assertTrue((self.tree / "orig" / "keep.txt").is_file(), "links stay when nothing is removed")
        self.assertNotIn(["worktree", "remove"], [c[1:3] for c in self.calls])
        self.assertIn("nothing removed", self.out)

    def test_a_link_git_lists_is_not_a_change(self):
        self.status = "?? build\n?? orig\n"   # symbolic links a `build/` pattern does not ignore
        self.assertEqual(self.remove(), 0)
        self.assertEqual(self.kept(), {"orig": True, "build": True, "elsewhere": True})

    def test_a_link_that_stays_stops_it(self):
        with mock.patch.object(ws, "remove_link", lambda link: None):
            self.assertEqual(self.remove(), 1)
        self.assertNotIn(["worktree", "remove"], [c[1:3] for c in self.calls])
        self.assertEqual(self.kept(), {"orig": True, "build": True, "elsewhere": True})

    def refused(self) -> None:
        self.assertEqual(self.remove(), 1)
        self.assertNotIn(["worktree", "remove"], [c[1:3] for c in self.calls])
        self.assertTrue((self.tree / "build" / "keep.txt").is_file(), "links stay when nothing is removed")
        self.assertIn("nothing removed", self.out)

    def test_a_detached_head_no_branch_holds_is_refused(self):
        self.listed[1] = f"worktree {self.tree.as_posix()}\nHEAD 3333abc\ndetached\n"
        self.refused()
        self.assertIn("3333abc", self.out)
        self.holders = "refs/heads/topic\n"          # a branch holds it: nothing is lost
        self.assertEqual(self.remove(), 0)

    def test_a_locked_worktree_is_refused_before_its_links_go(self):
        self.listed[1] += "locked on a removable drive\n"
        self.refused()

    def test_a_folder_git_does_not_list_is_refused(self):
        del self.listed[1]                            # another repository's worktree, or none
        self.refused()

    def test_a_file_behind_a_link_is_not_a_change(self):
        self.status = "?? orig/keep.txt\n?? src/deep/keep.txt\n"   # git lists an un-ignored junction's files
        self.assertEqual(self.remove(), 0)
        self.assertEqual(self.kept(), {"orig": True, "build": True, "elsewhere": True})

    def test_a_file_beside_a_link_is_a_change(self):
        self.status = "?? original.txt\n"
        self.refused()

    def test_a_folder_it_cannot_look_in_stops_it(self):
        real = os.scandir

        def scandir(path):
            if Path(path) == self.tree / "src":
                raise PermissionError(13, "Access is denied", str(path))
            return real(path)
        with mock.patch.object(ws.os, "scandir", scandir):
            self.refused()

    def test_the_main_checkout_is_refused(self):
        with mock.patch.object(ws, "run", self.fake_git), contextlib.redirect_stdout(io.StringIO()):
            self.assertEqual(ws.remove_worktree(self.main, self.main), 1)
            self.assertEqual(ws.remove_worktree(self.main, self.tree), 1)   # its .git is a folder
        self.assertEqual(self.calls, [])


if __name__ == "__main__":
    unittest.main()
