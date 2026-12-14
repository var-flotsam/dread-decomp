"""The code-quality gates read file names exactly as git stores them (follow-up of #1236).

`git ls-files`, `git ls-tree --name-only` and `git diff --name-only` print a name with a non-ASCII character in quotes
with octal escapes (`"src/game/\\303\\234nk.cpp"`), which matches no `src/` prefix, and `.split()` of that text cut a
name at a space: such a file under src/ skipped tools/fakematch.py (--base, --ratchet), tools/decl_check.py (and
tools/struct_check.py, which reads through it), tools/fnlist_check.py, tools/lost_matches.py, tools/rename.py
--check and tools/family_read.py's side-file comparison. Each is run here over a temporary repository holding such a
name, and each refuses a name with a control character (tools/changed_paths.py's refuse_control, as
tools/policy_check.py does). Names with a control character are written straight into the index (no file), so the
tests run on Windows too. A gate's report names such a file on a cp1252 console (the default for piped Python on
Windows) rather than raising.
"""

import contextlib
import io
import subprocess
import tempfile
import unittest
from pathlib import Path
from unittest import mock

from tools.tests import _path  # noqa: F401
import changed_paths
import decl_check
import fakematch
import family_read
import fnlist_check
import lost_matches
import progress
import rename
import struct_check

NON_ASCII = "src/game/Ünk.cpp"
SPACED = "src/game/Two words.cpp"
CONTROL_NAMES = {"newline": "src/game/a\nb.cpp", "tab": "src/game/a\tb.cpp", "escape": "src/game/a\x1bb.cpp",
                 "bidi": "src/game/a‮b.cpp"}
BARE = 'void f(u64 n) {\n    asm("" : "+r"(n));\n}\n'
CSV = "address,size,name,name_source,subsystem,status\n0x7100000000,4,f,symbol,game,{status}\n"


def git(cwd: Path, *args: str, stdin: bytes | None = None) -> str:
    r = subprocess.run(["git", "-c", "user.name=t", "-c", "user.email=t@example.com", "-c", "core.autocrlf=false",
                        "-c", "core.protectNTFS=false", "-c", "core.hooksPath=", *args],
                       cwd=cwd, input=stdin, capture_output=True, check=True)
    return r.stdout.decode("utf-8", "surrogateescape").strip()


class Repo(unittest.TestCase):
    """A temporary repository with a base commit (tag `base`); every gate module's ROOT points at it."""

    def setUp(self):
        self.tmp = tempfile.TemporaryDirectory()
        self.addCleanup(self.tmp.cleanup)
        self.root = Path(self.tmp.name).resolve() / "repo"
        self.root.mkdir()
        git(self.root, "init", "-q", "-b", "main")
        self.write("src/game/Plain.cpp", "void g() {}\n")
        self.write("data/functions/main_00.csv", CSV.format(status="O"))
        self.commit()
        git(self.root, "tag", "base")
        for module in (decl_check, fakematch, fnlist_check, lost_matches, rename):
            patch = mock.patch.object(module, "ROOT", self.root)
            patch.start()
            self.addCleanup(patch.stop)

    def write(self, rel: str, text: str) -> None:
        f = self.root / rel
        f.parent.mkdir(parents=True, exist_ok=True)
        f.write_text(text, encoding="utf-8", newline="\n")

    def commit(self) -> None:
        git(self.root, "add", "-A")
        git(self.root, "commit", "-q", "--allow-empty", "-m", "c")

    def stage_only(self, name: str, text: str = "x\n") -> None:
        """`name` in the index with no file on disk (a name the file system may not allow)."""
        oid = git(self.root, "hash-object", "-w", "--stdin", stdin=text.encode())
        git(self.root, "update-index", "--add", "--cacheinfo", f"100644,{oid},{name}")

    def assert_quoted_by_git(self, name: str) -> None:
        """The premise: git's text output quotes `name`, so a prefix test on that text misses it."""
        listed = git(self.root, "-c", "core.quotePath=true", "ls-files").splitlines()
        self.assertIn(changed_paths.quote_path(name), listed)
        self.assertNotIn(name, listed)


class ChangedPathsHelpers(Repo):
    def test_files_lists_non_ascii_names_unquoted(self):
        self.write(NON_ASCII, "void h() {}\n")
        self.commit()
        self.write("src/game/Ütracked_not.cpp", "")
        self.assert_quoted_by_git(NON_ASCII)
        self.assertIn(NON_ASCII, changed_paths.files(self.root, "HEAD", ("src",)))
        self.assertNotIn(NON_ASCII, changed_paths.files(self.root, "base", ("src",)))
        here = changed_paths.files(self.root, None, ("src",))
        self.assertIn(NON_ASCII, here)
        self.assertIn("src/game/Ütracked_not.cpp", here)   # untracked, not ignored
        self.assertEqual(changed_paths.files(self.root, "HEAD", ("data",)), ["data/functions/main_00.csv"])

    def test_refuse_control(self):
        self.assertEqual(changed_paths.refuse_control([NON_ASCII, SPACED], "t"), [NON_ASCII, SPACED])
        for label, name in CONTROL_NAMES.items():
            with self.subTest(label):
                with self.assertRaises(SystemExit) as e:
                    changed_paths.refuse_control([NON_ASCII, name], "t")
                self.assertIn("control character", str(e.exception.code))
                self.assertNotIn(name, str(e.exception.code))   # shown escaped, never raw


class FakematchBase(Repo):
    """--base (and --unset/--list with it): the sources the branch adds or changes under src/."""

    def test_non_ascii_and_spaced_names_are_scanned(self):
        self.write(NON_ASCII, BARE)
        self.write(SPACED, BARE)
        self.commit()
        self.assert_quoted_by_git(NON_ASCII)
        self.assertEqual(fakematch.changed_files("base"), [self.root / SPACED, self.root / NON_ASCII])

    def test_the_strict_list_fails_on_a_non_ascii_file(self):
        self.write(NON_ASCII, BARE)
        self.commit()
        out = io.StringIO()
        with mock.patch("sys.argv", ["fakematch.py", "--list", "--strict", "--base", "base"]), \
                contextlib.redirect_stdout(out):
            rc = fakematch.main()
        self.assertEqual(rc, 1)
        self.assertIn(f"{NON_ASCII}:2  barrier-no-comment", out.getvalue())

    def test_a_control_character_fails(self):
        self.stage_only(CONTROL_NAMES["newline"])
        git(self.root, "commit", "-q", "-m", "c")
        with self.assertRaises(SystemExit):
            fakematch.changed_files("base")

    def test_a_deleted_file_is_not_listed(self):
        (self.root / "src/game/Plain.cpp").unlink()
        self.commit()
        self.assertEqual(fakematch.changed_files("base"), [])


class FakematchRatchet(Repo):
    def test_an_uncommented_barrier_in_a_non_ascii_file_grows_the_ratchet(self):
        self.write(NON_ASCII, BARE)
        self.commit()
        before, after = fakematch.ratchet_files("base"), fakematch.ratchet_files(None)
        self.assertIn(NON_ASCII, after)
        self.assertIn(NON_ASCII, fakematch.ratchet_files("HEAD"))
        total, changed = fakematch.ratchet(before, after)
        self.assertEqual(total["barrier-no-comment"], 1)
        self.assertEqual([p for p, _, _ in changed], [NON_ASCII])
        with contextlib.redirect_stdout(io.StringIO()):
            self.assertEqual(fakematch.report_ratchet("base", total, changed), 1)

    def test_a_control_character_fails_in_either_tree(self):
        self.stage_only(CONTROL_NAMES["tab"])
        with self.assertRaises(SystemExit):
            fakematch.ratchet_files(None)
        git(self.root, "commit", "-q", "-m", "c")
        with self.assertRaises(SystemExit):
            fakematch.ratchet_files("HEAD")


class DeclAndStructCheck(Repo):
    """decl_check.tree_files is what decl_check (every form) and struct_check read."""

    def test_a_non_ascii_file_is_read_at_a_ref_and_in_the_working_tree(self):
        self.write(NON_ASCII, "struct Shared { int a; };\n")
        self.write("include/game/Shared.h", "struct Shared { long a; };\n")
        self.commit()
        self.assert_quoted_by_git(NON_ASCII)
        for ref in ("HEAD", None):
            with self.subTest(ref=ref):
                files = decl_check.tree_files(ref)
                self.assertEqual(files.get(NON_ASCII), "struct Shared { int a; };\n")
                defs = struct_check.collect(files)["Shared"]
                self.assertEqual(sorted(d.path for d in defs), ["include/game/Shared.h", NON_ASCII])
        self.assertNotIn(NON_ASCII, decl_check.tree_files("base"))

    def test_a_control_character_fails(self):
        self.stage_only(CONTROL_NAMES["bidi"])
        with self.assertRaises(SystemExit):
            decl_check.tree_files(None)
        git(self.root, "commit", "-q", "-m", "c")
        with self.assertRaises(SystemExit):
            decl_check.tree_files("HEAD")

    def test_a_control_character_outside_src_and_include_is_not_read(self):
        self.stage_only("docs/a\nb.md")
        git(self.root, "commit", "-q", "-m", "c")
        self.assertEqual(sorted(decl_check.tree_files("HEAD")), ["src/game/Plain.cpp"])


class FnlistCheck(Repo):
    def test_changed_files_are_unquoted_and_unsplit(self):
        self.write("tools/Ünk tool.py", "")
        self.commit()
        self.assertEqual(fnlist_check.changed_files(fnlist_check.merge_base("base", "HEAD"), "HEAD"),
                         ["tools/Ünk tool.py"])

    def test_working_tree_changes_are_unquoted(self):
        self.write("tools/Ünk.py", "a\n")
        self.commit()
        self.write("tools/Ünk.py", "b\n")
        self.assertEqual(fnlist_check.changed_files(fnlist_check.merge_base("base", None), None),
                         ["tools/Ünk.py"])

    def test_a_non_ascii_csv_is_read_at_a_ref(self):
        self.write("data/functions/main_Ü.csv", CSV.format(status="M").replace("0x7100000000", "0x7100100000"))
        self.commit()
        self.assertEqual(sorted(fnlist_check.files_at("HEAD")), ["main_00.csv", "main_Ü.csv"])

    def test_a_control_character_fails(self):
        self.stage_only("data/functions/a\nb.csv")
        git(self.root, "commit", "-q", "-m", "c")
        with self.assertRaises(SystemExit):
            fnlist_check.files_at("HEAD")
        with self.assertRaises(SystemExit):
            fnlist_check.changed_files(fnlist_check.merge_base("base", "HEAD"), "HEAD")


class LostMatches(Repo):
    def test_a_non_ascii_csv_is_read_at_a_ref_and_a_subdirectory_is_not(self):
        self.write("data/functions/main_Ü.csv", CSV.format(status="O").replace("0x7100000000", "0x7100100000"))
        self.write("data/functions/old/main_01.csv", CSV.format(status="O").replace("0x7100000000", "0x7100200000"))
        self.commit()
        self.assertEqual(sorted(lost_matches.statuses_at("HEAD")), [0x7100000000, 0x7100100000])

    def test_a_control_character_fails(self):
        self.stage_only("data/functions/a\tb.csv", CSV.format(status="O"))
        git(self.root, "commit", "-q", "-m", "c")
        with self.assertRaises(SystemExit):
            lost_matches.statuses_at("HEAD")


class RenameCheck(Repo):
    """rename.py --check reads every hand-written file for a placeholder the map has named."""

    def test_non_ascii_files_are_read_tracked_or_not(self):
        self.write(NON_ASCII, "void h() {}\n")
        self.commit()
        self.write("drafts/Ünk2.cpp", "void h2() {}\n")
        self.assertEqual(rename.tracked_files(), ["drafts/Ünk2.cpp", "src/game/Plain.cpp", NON_ASCII])

    def test_a_control_character_fails(self):
        self.stage_only(CONTROL_NAMES["escape"])
        with self.assertRaises(SystemExit):
            rename.tracked_files()


class QuotedText(Repo):
    def test_unquote_path_inverts_gits_own_quoting(self):
        names = [NON_ASCII, SPACED, "src/game/\u03a9.cpp", 'src/game/q"b.cpp', "src/game/b\\s.cpp",
                 *CONTROL_NAMES.values()]
        for name in names:
            self.stage_only(name)
        quoted = git(self.root, "-c", "core.quotePath=true", "ls-files").splitlines()
        self.assertTrue(all(q.isascii() for q in quoted))
        self.assertEqual(sorted(changed_paths.unquote_path(q) for q in quoted),
                         sorted(["data/functions/main_00.csv", "src/game/Plain.cpp", *names]))
        for name in names:
            self.assertEqual(changed_paths.unquote_path(changed_paths.quote_path(name)), name)
        with self.assertRaises(ValueError):
            changed_paths.unquote_path('"a\\qb"')


def cp1252() -> io.TextIOWrapper:
    """A console stream that cannot encode most non-ASCII characters, as piped Python's stdout on Windows."""
    return io.TextIOWrapper(io.BytesIO(), encoding="cp1252", newline="\n")


def written(stream: io.TextIOWrapper) -> str:
    stream.flush()
    return stream.buffer.getvalue().decode("cp1252")


class Cp1252Console(Repo):
    """A FAIL line names a file the console cannot encode, backslash-escaped, instead of raising."""
    OMEGA = "src/game/\u03a9nk.cpp"   # not in cp1252

    def test_safe_console(self):
        out = cp1252()
        with mock.patch("sys.stdout", out), mock.patch("sys.stderr", cp1252()):
            changed_paths.safe_console()
            print(self.OMEGA)
        self.assertEqual(written(out), "src/game/\\u03a9nk.cpp\n")

    def test_the_ratchet_names_the_file(self):
        self.write(self.OMEGA, BARE)
        self.commit()
        out = cp1252()
        with mock.patch("sys.argv", ["fakematch.py", "--ratchet", "--base", "base"]), mock.patch("sys.stdout", out):
            rc = fakematch.main()
        self.assertEqual(rc, 1)
        self.assertIn("src/game/\\u03a9nk.cpp: barrier-no-comment 0 -> 1", written(out))

    def test_the_strict_list_names_the_file(self):
        self.write(self.OMEGA, BARE)
        self.commit()
        out = cp1252()
        with mock.patch("sys.argv", ["fakematch.py", "--list", "--strict", "--base", "base"]), \
                mock.patch("sys.stdout", out):
            rc = fakematch.main()
        self.assertEqual(rc, 1)
        self.assertIn("src/game/\\u03a9nk.cpp:2  barrier-no-comment", written(out))


class DeclCheckUnreadableBase(Repo):
    def test_an_unreadable_base_fails_with_status_2(self):
        out = io.StringIO()
        with mock.patch("sys.argv", ["decl_check.py", "--strict", "--base", "no-such-ref"]), \
                contextlib.redirect_stdout(out):
            rc = decl_check.main()
        self.assertEqual(rc, 2)
        self.assertIn("FAIL decl_check: git ls-tree failed", out.getvalue())


class FamilyReadSideFiles(Repo):
    """check --base: every side file of text hashes at the base is kept, a non-ASCII name included."""
    TEXT = "function,address,path,hash,note\nf,0x7100000000,src/reflection/F0.cpp," + "a" * 64 + ",\n"

    def problems(self) -> list[str]:
        g = lambda *a: progress._git(*a, root=self.root)  # noqa: E731
        base = git(self.root, "rev-parse", "base")
        return family_read.side_problems(self.root / "data" / "family_reads.csv", base, g)

    def setUp(self):
        super().setUp()
        self.write("data/family_reads/Ünk-1.csv", self.TEXT)
        self.commit()
        git(self.root, "tag", "-f", "base")

    def test_a_non_ascii_side_file_is_compared_with_the_base(self):
        self.assertEqual(self.problems(), [])
        self.write("data/family_reads/Ünk-1.csv", self.TEXT.replace("a" * 64, "b" * 64))
        self.assertIn("data/family_reads/Ünk-1.csv: a side file of text hashes changed against the base; draw "
                      "writes it once", self.problems())
        (self.root / "data/family_reads/Ünk-1.csv").unlink()
        self.assertEqual(self.problems(), ["data/family_reads/Ünk-1.csv: a side file of text hashes at the base is "
                                           "gone"])

    def test_a_control_character_in_a_side_file_name_is_a_problem(self):
        self.stage_only("data/family_reads/a\nb.csv", self.TEXT)
        git(self.root, "commit", "-q", "-m", "c")
        git(self.root, "tag", "-f", "base")
        self.assertIn("data/family_reads/a\\x0ab.csv: control character (a newline, say) in the file name",
                      self.problems())


if __name__ == "__main__":
    unittest.main()
