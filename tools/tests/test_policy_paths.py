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
