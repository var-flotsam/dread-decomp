"""tools/policy_check.py and tools/hooks/pre-commit read paths exactly as git stores them.

`git ls-files` and `git diff --name-only` print a name with a non-ASCII or control character in quotes with octal
escapes (`"orig/\\303\\234.dat"`), which matches no `orig/`, `build/` or extension pattern: such a file used to escape
the whole-tree and `--base` forms. Here each form (whole tree, --base, --commits, and the pre-commit hook against an
index) is run over temporary repositories whose trees are built in the index directly (no files, so a newline in a
name works on Windows too). The forbidden names are ordinary strings of this test; no game data.
"""

import contextlib
import io
import shutil
import subprocess
import sys
import tempfile
import unittest
from pathlib import Path
from unittest import mock

from tools.tests import _path  # noqa: F401
import policy_check

HOOK = Path(__file__).resolve().parent.parent / "hooks" / "pre-commit"
PLAIN = ["src/game/Plain.cpp", "docs/notes.md"]
NON_ASCII_OK = ["src/game/Ünk.cpp"]   # a non-ASCII name that is allowed
BAD = {
    "orig_non_ascii": "orig/Ü.dat",
    "nso_non_ascii": "src/Ü.nso",
    "upper_ext_non_ascii": "src/Ü.NSO",
    "build_non_ascii": "build/über/x.txt",
    "newline": "src/a\nb.cpp",
    "newline_hiding_tail": "src/a\n.nso",
    "tab": "src/a\tb.cpp",
}


def git(cwd: Path, *args: str, stdin: bytes | None = None) -> str:
    r = subprocess.run(["git", "-c", "user.name=t", "-c", "user.email=t@example.com", "-c", "core.autocrlf=false",
                        "-c", "core.protectNTFS=false", "-c", "core.hooksPath=", *args],
                       cwd=cwd, input=stdin, capture_output=True, check=True)
    return r.stdout.decode("utf-8", "surrogateescape").strip()


class Repo(unittest.TestCase):
    def setUp(self):
        self.tmp = tempfile.TemporaryDirectory()
        self.addCleanup(self.tmp.cleanup)
        self.repo = Path(self.tmp.name) / "repo"
        self.repo.mkdir()
        git(self.repo, "init", "-q", "-b", "main")
        self.base = self.commit(["README.md"])
        git(self.repo, "tag", "base")

    def blob(self, data: bytes = b"x\n") -> str:
        return git(self.repo, "hash-object", "-w", "--stdin", stdin=data)

    def stage(self, names: list[str], data: bytes = b"x\n") -> None:
        oid = self.blob(data)
        for name in names:
            git(self.repo, "update-index", "--add", "--cacheinfo", f"100644,{oid},{name}")

    def commit(self, names: list[str]) -> str:
        self.stage(names)
        git(self.repo, "commit", "-q", "--allow-empty", "-m", "c")
        return git(self.repo, "rev-parse", "HEAD")

    def run_main(self, *argv: str) -> tuple[int, str]:
        out = io.StringIO()
        with mock.patch.object(policy_check, "ROOT", self.repo), \
                mock.patch.object(sys, "argv", ["policy_check.py", *argv]), contextlib.redirect_stdout(out):
            return policy_check.main(), out.getvalue()

    def commits(self) -> tuple[int, str]:
        out = io.StringIO()
        with contextlib.redirect_stdout(out):
            rc = policy_check.check_blobs(self.repo, ["HEAD"], ["base"], False, "t")
        return rc, out.getvalue()

    def hook(self) -> subprocess.CompletedProcess:
        sh = shutil.which("sh")
        if not sh:
            self.skipTest("no POSIX sh")
        return subprocess.run([sh, HOOK.as_posix()], cwd=self.repo, capture_output=True, text=True,
                              encoding="utf-8", errors="replace")


class WholeTreeAndBase(Repo):
    def test_a_hostile_name_is_caught_by_the_whole_tree_form(self):
        for label, name in BAD.items():
            with self.subTest(label):
                self.stage([name])
                rc, text = self.run_main()
                self.assertEqual(rc, 1, text)
                self.assertNotIn("\n" + name, text)   # shown escaped, never raw
                git(self.repo, "update-index", "--force-remove", name)

    def test_a_hostile_name_is_caught_by_the_base_form(self):
        for label, name in BAD.items():
            with self.subTest(label):
                git(self.repo, "reset", "-q", "--soft", "base")
                git(self.repo, "read-tree", "base")
                self.commit([name])
                rc, text = self.run_main("--base", "base")
                self.assertEqual(rc, 1, text)

    def test_tracked_returns_the_names_unquoted(self):
        self.stage(list(BAD.values()))
        self.commit([])
        with mock.patch.object(policy_check, "ROOT", self.repo):
            self.assertTrue(set(BAD.values()) <= set(policy_check.tracked(None)))
            self.assertTrue(set(BAD.values()) <= set(policy_check.tracked("base")))
            self.assertTrue(set(BAD.values()) <= set(policy_check.changed_since("base")))

    def test_plain_names_still_pass_every_form(self):
        self.commit(PLAIN + NON_ASCII_OK)
        self.assertEqual(self.run_main()[0], 0)
        self.assertEqual(self.run_main("--base", "base")[0], 0)
        self.assertEqual(self.commits()[0], 0)

    def test_a_deleted_forbidden_name_is_not_a_problem(self):
        self.commit(["src/Ü.nso"])
        git(self.repo, "tag", "with")
        git(self.repo, "update-index", "--force-remove", "src/Ü.nso")
        git(self.repo, "commit", "-q", "-m", "drop")
        self.assertEqual(self.run_main("--base", "with")[0], 0)

    def test_a_symlink_turned_into_a_file_is_listed_by_the_base_form(self):
        oid = self.blob(b"target")
        git(self.repo, "update-index", "--add", "--cacheinfo", f"120000,{oid},src/link.cpp")
        git(self.repo, "commit", "-q", "-m", "link")
        git(self.repo, "tag", "linked")
        git(self.repo, "update-index", "--add", "--cacheinfo", f"100644,{self.blob(b'y' * 9)},src/link.cpp")
        git(self.repo, "commit", "-q", "-m", "file")
        with mock.patch.object(policy_check, "ROOT", self.repo):
            self.assertIn("src/link.cpp", policy_check.tracked("linked"))

    def test_odd_segments_and_invisible_characters_are_refused(self):
        for name in ("./orig/x.dat", "a//b.cpp", "src/../orig/x.dat", "src/.", "src/a\x85b.cpp", "src/a‮b.cpp",
                     "src/a‏b.cpp"):
            with self.subTest(name):
                self.assertTrue(policy_check.path_problems(name))

    def test_the_path_rules(self):
        self.assertTrue(policy_check.path_problems("src/a\nb"))
        self.assertTrue(policy_check.path_problems("src/a\x1bb"))
        self.assertTrue(policy_check.path_problems("Orig/x.txt"))
        self.assertFalse(policy_check.path_problems("src/game/Ünk.cpp"))


class History(Repo):
    def test_a_hostile_name_is_caught_by_the_commits_form(self):
        for label, name in BAD.items():
            with self.subTest(label):
                git(self.repo, "reset", "-q", "--soft", "base")
                git(self.repo, "read-tree", "base")
                self.commit([name])
                rc, text = self.commits()
                self.assertEqual(rc, 1, text)

    def test_a_hostile_name_is_caught_though_the_same_blob_has_a_harmless_name_first(self):
        self.commit(["aaa/ok.txt", "orig/Ü.dat"])   # one blob, two names: both are checked
        rc, text = self.commits()
        self.assertEqual(rc, 1, text)

    def test_a_name_added_then_removed_in_a_later_commit_is_still_caught(self):
        self.commit(["orig/Ü.dat"])
        git(self.repo, "update-index", "--force-remove", "orig/Ü.dat")
        git(self.repo, "commit", "-q", "-m", "drop")
        self.assertEqual(self.commits()[0], 1)

    def test_a_merge_resolution_blob_is_read(self):
        git(self.repo, "checkout", "-q", "-b", "side")
        self.commit(["side.txt"])
        git(self.repo, "checkout", "-q", "main")
        self.commit(["main.txt"])
        git(self.repo, "merge", "-q", "--no-ff", "--no-commit", "side")
        self.stage(["src/Ü.nso"])
        git(self.repo, "commit", "-q", "-m", "merge")
        self.assertEqual(self.commits()[0], 1)

    def big_tree(self) -> str:
        """A tree holding a 1 MB+ file, in no commit."""
        oid = self.blob(b"x" * (1024 * 1024 + 1))
        return git(self.repo, "mktree", stdin=f"100644 blob {oid}\tgame.dat\n".encode())

    def shapes(self) -> dict[str, str]:
        """Refs of every kind that is not a commit: to a tree, to a blob, and chains of tags ending in one."""
        tree, blob = self.big_tree(), self.blob(b"y" * (1024 * 1024 + 1))
        git(self.repo, "update-ref", "refs/light/tree", tree)
        git(self.repo, "update-ref", "refs/light/blob", blob)
        git(self.repo, "tag", "-a", "-m", "t", "tag-tree", tree)
        git(self.repo, "tag", "-a", "-m", "t", "tag-blob", blob)
        git(self.repo, "tag", "-a", "-m", "t", "chain-tree", "tag-tree")
        return {"tree": tree, "blob": blob, "light tree": "refs/light/tree", "light blob": "refs/light/blob",
                "tag of a tree": "tag-tree", "tag of a blob": "tag-blob", "chain ending in a tree": "chain-tree"}

    def test_a_pushed_ref_that_is_not_a_commit_is_refused_in_every_shape(self):
        for label, ref in self.shapes().items():
            with self.subTest(label):
                rc, text = self.check([ref], ["base"], True)
                self.assertEqual(rc, 1, text)
                self.assertIn("refused", text)

    def test_a_mixed_push_refuses_and_still_reads_the_commits(self):
        self.commit(["src/Ü.nso"])
        rc, text = self.check(["HEAD", self.shapes()["tree"]], ["base"])
        self.assertEqual(rc, 1)
        self.assertIn("refused", text)
        self.assertIn("console binary", text)

    def test_a_tag_of_a_commit_is_read_as_the_commit(self):
        self.commit(["src/Ü.nso"])
        git(self.repo, "tag", "-a", "-m", "t", "release", "HEAD")
        rc, text = self.check(["release"], ["base"])
        self.assertEqual(rc, 1, text)
        self.assertIn("console binary", text)

    def test_the_pre_push_form_refuses_a_tree_ref(self):
        tree = self.big_tree()
        include, exclude = policy_check.push_ranges([f"refs/tags/t {tree} refs/tags/t {'0' * 40}"])
        rc, text = self.check(include, exclude, True)
        self.assertEqual(rc, 1, text)

    def test_an_entry_that_names_a_tree_is_not_a_blob(self):
        inner = git(self.repo, "mktree", stdin=f"100644 blob {self.blob(b'z' * (1024 * 1024 + 1))}\tinner\n".encode())
        outer = git(self.repo, "hash-object", "-w", "-t", "tree", "--literally", "--stdin",
                    stdin=b"100644 big.dat\0" + bytes.fromhex(inner))
        commit = git(self.repo, "-c", "core.protectNTFS=false", "commit-tree", outer, "-p", "base", "-m", "x")
        git(self.repo, "update-ref", "HEAD", commit)
        rc, text = self.check(["HEAD"], ["base"])
        self.assertEqual(rc, 1, text)

    def check(self, include, exclude, all_remotes=False):
        buf = io.StringIO()
        with contextlib.redirect_stdout(buf):
            rc = policy_check.check_blobs(self.repo, include, exclude, all_remotes, "t")
        return rc, buf.getvalue()

    def test_a_problem_line_is_printed_on_a_cp1252_console(self):
        # (the address is assembled: this file must not hold one)
        self.stage(["docs/n.txt"], data=("mail 日本" + "@" + "gmx.de\n").encode())
        git(self.repo, "commit", "-q", "-m", "c")
        raw = io.BytesIO()
        stream = io.TextIOWrapper(raw, encoding="cp1252", errors="strict")
        with contextlib.redirect_stdout(stream):
            rc = policy_check.check_blobs(self.repo, ["HEAD"], ["base"], False, "t")
        stream.flush()
        self.assertEqual(rc, 1)
        self.assertIn(b"email address", raw.getvalue())

    def test_plain_history_passes(self):
        self.commit(PLAIN + NON_ASCII_OK)
        self.assertEqual(self.commits(), (0, "policy: 3 blobs t checked, 0 problems\n"))


class PreCommitHook(Repo):
    def test_each_hostile_staged_name_is_refused(self):
        for label, name in BAD.items():
            with self.subTest(label):
                self.stage([name])
                r = self.hook()
                self.assertEqual(r.returncode, 1, r.stderr)
                git(self.repo, "update-index", "--force-remove", name)

    def test_plain_and_non_ascii_names_pass(self):
        self.stage(PLAIN + NON_ASCII_OK)
        r = self.hook()
        self.assertEqual((r.returncode, r.stderr), (0, ""))

    def test_a_staged_file_over_1_mb_is_refused(self):
        self.stage(["src/big.cpp"], data=b"x" * (1024 * 1024 + 1))
        self.assertEqual(self.hook().returncode, 1)

    def test_a_big_file_with_a_non_ascii_name_is_refused(self):
        self.stage(["src/Übig.cpp"], data=b"x" * (1024 * 1024 + 1))
        self.assertEqual(self.hook().returncode, 1)

    def test_nothing_staged_passes(self):
        self.assertEqual(self.hook().returncode, 0)


if __name__ == "__main__":
    unittest.main()
