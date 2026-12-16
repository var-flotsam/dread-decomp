"""The file-list readers outside the gates read names exactly as git stores them (follow-up of #1238, its "known
and left" list).

`git ls-files`, `git ls-tree --name-only` and `git diff --name-only` print a name with a non-ASCII character in quotes
with octal escapes (`"src/game/\\303\\234nk.cpp"`), which matches no `src/` prefix and no `.csv` ending, and
`.split()` of that text cut a name at a space. tools/test_gate_paths.py covers the gates; here each other reader that
listed files that way is run over a temporary repository holding such names: tools/progress.py (the memo's key, the
changed and untracked files), one_definition.py, dread/check_orphans.py, baseline.py, daily.py, status_card.py,
sample_review.py, journal_sync.py, member_batch.py, rename.py (tools_mentioning), objsame.py, unit_move.py,
verify.py, name_batch.py, batch/lean/finish.py and batch/lean/usage.py, through tools/changed_paths.py's helpers.
Each test first checks the premise: git's text output does quote the name. Plain ASCII names are read as before
(ChangedPathsListings compares each new helper with git's own text listing on them).
"""

import importlib.util
import subprocess
import tempfile
import types
import unittest
from pathlib import Path
from unittest import mock

from tools.tests import _path  # noqa: F401
import baseline
import changed_paths
import daily
import journal_sync
import member_batch
import name_batch
import objsame
import one_definition
import policy_check
import progress
import rename
import sample_review
import status_card
import unit_move
import verify
from dread import check_orphans

KIT = Path(__file__).resolve().parents[1] / "batch" / "lean"

NON_ASCII = "src/game/Ünk.cpp"
SPACED = "src/game/Two words.cpp"
CSV = "address,size,name,name_source,subsystem,status\n{addr},4,f_{n},symbol,game,{status}\n"


def load(name: str):
    spec = importlib.util.spec_from_file_location(f"reader_paths_{name}", KIT / f"{name}.py")
    module = importlib.util.module_from_spec(spec)
    spec.loader.exec_module(module)
    return module


finish = load("finish")
usage = load("usage")


def git(cwd: Path, *args: str) -> str:
    r = subprocess.run(["git", "-c", "user.name=t", "-c", "user.email=t@example.com", "-c", "core.autocrlf=false",
                        "-c", "core.hooksPath=", *args], cwd=cwd, capture_output=True, check=True)
    return r.stdout.decode("utf-8", "surrogateescape")


def text_git(cwd: Path):
    """A stand-in git that answers text, as progress._git and finish's runner do: git's own output, quoted names
    and all (core.quotePath=true, git's default, set here whatever the machine's configuration says)."""
    return lambda *args: git(cwd, "-c", "core.quotePath=true", *args)


def csv_row(n: int, status: str = "O") -> str:
    return CSV.format(addr=f"{0x7100000000 + 16 * n:#x}", n=n, status=status)


class Repo(unittest.TestCase):
    """A temporary repository with a base commit (tag `base`) of plain names."""

    def setUp(self):
        self.tmp = tempfile.TemporaryDirectory()
        self.addCleanup(self.tmp.cleanup)
        self.root = Path(self.tmp.name).resolve() / "repo"
        self.root.mkdir()
        git(self.root, "init", "-q", "-b", "main")
        self.write("src/game/Plain.cpp", "void g() {}\n")
        self.write("data/functions/main_00.csv", csv_row(0))
        self.commit()
        git(self.root, "tag", "base")

    def patch(self, module, name: str, value) -> None:
        p = mock.patch.object(module, name, value)
        p.start()
        self.addCleanup(p.stop)

    def write(self, rel: str, text: str = "x\n") -> None:
        f = self.root / rel
        f.parent.mkdir(parents=True, exist_ok=True)
        f.write_text(text, encoding="utf-8", newline="\n")

    def commit(self) -> str:
        git(self.root, "add", "-A")
        git(self.root, "commit", "-q", "--allow-empty", "-m", "c")
        return git(self.root, "rev-parse", "HEAD").strip()

    def assert_quoted_by_git(self, name: str, *args: str) -> None:
        """The premise: git's text listing (`args`, ls-files when none) quotes `name`, so a prefix or suffix test on
        that text misses it."""
        listed = git(self.root, "-c", "core.quotePath=true", *(args or ("ls-files",))).splitlines()
        self.assertIn(changed_paths.quote_path(name), listed)
        self.assertNotIn(name, listed)


class ChangedPathsListings(Repo):
    def test_each_listing_is_unquoted_and_whole(self):
        self.write(NON_ASCII)
        self.write(SPACED)
        self.write("data/functions/main_Ü1.csv", csv_row(1))
        self.write("data/functions/sub/main_02.csv", csv_row(2))
        self.commit()
        self.assert_quoted_by_git(NON_ASCII)
        self.write("src/game/Ünew.cpp")
        (self.root / "src/game/Plain.cpp").write_text("void g2() {}\n", encoding="utf-8")
        (self.root / NON_ASCII).write_text("changed\n", encoding="utf-8")
        self.assertEqual(changed_paths.tracked(self.root, ("src",)), sorted([NON_ASCII, SPACED, "src/game/Plain.cpp"]))
        self.assertEqual(changed_paths.untracked(self.root), ["src/game/Ünew.cpp"])
        self.assertEqual(changed_paths.own_files(self.root, "HEAD", "data/functions"),
                         ["data/functions/main_00.csv", "data/functions/main_Ü1.csv", "data/functions/sub"])
        self.assertEqual(changed_paths.own_files(self.root, "base", "data/functions/"), ["data/functions/main_00.csv"])
        self.assertEqual(changed_paths.worktree_changes(self.root, "base", ("src",)),
                         sorted([NON_ASCII, SPACED, "src/game/Plain.cpp"]))   # the untracked file is not compared
        self.write("src/Ü dir/a.cpp")
        self.commit()
        self.assertEqual(changed_paths.dirs(self.root, "HEAD", ("src",)), ["src", "src/game", "src/Ü dir"])

    def test_plain_names_list_as_git_lists_them(self):
        """On ASCII names each helper gives what git's own text listing it stands for gives."""
        self.write("src/game/B.cpp")
        self.write("include/game/B.h")
        self.write("data/functions/main_01.csv", csv_row(1))
        self.write("data/functions/sub/x.csv", csv_row(2))
        self.commit()
        self.write("src/game/New.cpp")
        (self.root / "src/game/B.cpp").write_text("changed\n", encoding="utf-8")

        def lines(*args):
            return sorted(n for n in git(self.root, *args).splitlines() if n)
        self.assertEqual(changed_paths.tracked(self.root), lines("ls-files"))
        self.assertEqual(changed_paths.tracked(self.root, ("src", "include")), lines("ls-files", "--", "src", "include"))
        self.assertEqual(changed_paths.untracked(self.root), lines("ls-files", "--others", "--exclude-standard"))
        self.assertEqual(changed_paths.own_files(self.root, "HEAD", "data/functions"),
                         lines("ls-tree", "--name-only", "HEAD", "data/functions/"))
        self.assertEqual(changed_paths.dirs(self.root, "HEAD", ("src",)),
                         lines("ls-tree", "-r", "-d", "--name-only", "HEAD", "--", "src"))
        self.assertEqual(changed_paths.worktree_changes(self.root, "base"),
                         lines("diff", "--name-only", "--no-renames", "base", "--"))

    def test_unquoted_lines_reads_git_text_back(self):
        names = [NON_ASCII, SPACED, 'src/game/q"uote.cpp', "src/game/back\\slash.cpp", "src/game/Plain.cpp"]
        text = "".join(changed_paths.quote_path(n) + "\n" for n in names) + "\n"
        self.assertEqual(changed_paths.unquoted_lines(text), names)
        self.assertEqual(changed_paths.unquoted_lines(""), [])

    def test_a_failure_is_an_error(self):
        for call in (lambda: changed_paths.own_files(self.root, "no-such-ref", "data/functions"),
                     lambda: changed_paths.dirs(self.root, "no-such-ref"),
                     lambda: changed_paths.worktree_changes(self.root, "no-such-ref")):
            with self.assertRaises(RuntimeError):
                call()


class Progress(Repo):
    def test_the_memo_s_key_reads_changed_files_by_their_own_names(self):
        self.write(NON_ASCII, "a\n")
        self.write(SPACED, "a\n")
        self.commit()
        self.assert_quoted_by_git(NON_ASCII)
        self.addCleanup(progress._DIGESTS.clear)

        def digest():
            progress._DIGESTS.clear()   # a new run
            return progress.inputs_digest("9.9.9", self.root)
        first = digest()
        self.assertIsNotNone(first)
        self.assertEqual(digest(), first)
        # a changed file is keyed by its content: read under a quoted name it would not be found, and two different
        # edits would give one key
        seen = {first}
        for rel, text in ((NON_ASCII, "b\n"), (NON_ASCII, "c\n"), (SPACED, "b\n"), (SPACED, "c\n"),
                          ("src/game/Ü new.cpp", "x\n"), ("src/game/Ü new.cpp", "y\n")):
            self.write(rel, text)
            now = digest()
            self.assertNotIn(now, seen, (rel, text))
            seen.add(now)


class OneDefinition(Repo):
    def test_known_list_under_a_non_ascii_name(self):
        rel = "data/one definition Ü.csv"
        self.patch(one_definition, "ROOT", self.root)
        self.patch(one_definition, "KNOWN_REL", rel)
        self.assertIsNone(one_definition.known_at("HEAD"))
        self.write(rel, "kind,name,count,reason\n")
        self.commit()
        self.assert_quoted_by_git(rel)
        self.assertEqual(one_definition.known_at("HEAD"), "kind,name,count,reason\n")
        self.assertIsNone(one_definition.known_at("base"))


class CheckOrphans(Repo):
    def test_a_non_ascii_source_at_the_ref_is_alive(self):
        self.write(NON_ASCII)
        self.write(SPACED)
        self.commit()
        self.assert_quoted_by_git(NON_ASCII)
        self.assertEqual(check_orphans.tracked_at(self.root, "HEAD"), {"game/Plain.cpp", "game/Ünk.cpp",
                                                                         "game/Two words.cpp"})
        self.assertIsNone(check_orphans.tracked_at(self.root, "no-such-ref"))


class Baseline(Repo):
    def test_hand_written_files_lists_non_ascii_names(self):
        self.write(NON_ASCII)
        self.commit()
        self.write("include/game/Ünew.h")   # untracked, not ignored: listed too, as before
        self.assert_quoted_by_git(NON_ASCII)
        self.patch(baseline, "ROOT", self.root)
        self.assertEqual(baseline.hand_written_files(), sorted(["include/game/Ünew.h", NON_ASCII, "src/game/Plain.cpp"]))


class FunctionListAtRef(Repo):
    """daily.py, status_card.py, sample_review.py, batch/lean/finish.py and batch/lean/usage.py read the function list
    at a commit: every data/functions/*.csv directly in the folder, by its own name."""

    def setUp(self):
        super().setUp()
        self.write("data/functions/main_Ü1.csv", csv_row(1, "M"))
        self.write("data/functions/main 02.csv", csv_row(2, "U"))
        self.write("data/functions/sub/main_03.csv", csv_row(3))   # a subfolder's file is not the list's
        self.head = self.commit()
        self.assert_quoted_by_git("data/functions/main_Ü1.csv")

    def names(self, rows) -> list[str]:
        return sorted(r["name"] for r in rows)

    def test_daily(self):
        self.patch(daily, "ROOT", self.root)
        row = daily.row_at(self.head, "2026-12-14")   # 4 bytes a function: one O, one M, one U
        self.assertEqual((row["matched_functions"], row["untouched_bytes"], row["total_bytes"]), (1, 4, 12))

    def test_status_card(self):
        self.patch(status_card, "ROOT", self.root)
        self.assertEqual(self.names(status_card.rows_at(self.head)), ["f_0", "f_1", "f_2"])

    def test_sample_review(self):
        self.patch(sample_review, "ROOT", self.root)
        self.assertEqual(sample_review.statuses_at(self.head),
                         {0x7100000000: "O", 0x7100000010: "M", 0x7100000020: "U"})

    def test_finish(self):
        c = types.SimpleNamespace(git=text_git(self.root), root=self.root)
        self.assertEqual(self.names(finish.function_rows(c, self.head)), ["f_0", "f_1", "f_2"])

    def test_usage(self):
        self.assertEqual(self.names(usage.function_rows_at(self.root, self.head)), ["f_0", "f_1", "f_2"])


class JournalSync(Repo):
    def test_only_the_journal_itself_counts(self):
        self.patch(journal_sync, "ROOT", self.root)
        self.write("x docs/JOURNAL.md")   # split at its space, this name read as docs/JOURNAL.md
        self.write("docs/Ü.md")
        spaced = self.commit()
        self.assertFalse(journal_sync.touched_journal(spaced))
        self.write("docs/JOURNAL.md")
        self.assertTrue(journal_sync.touched_journal(self.commit()))


class MemberBatch(Repo):
    def test_hand_files_lists_tracked_non_ascii_names(self):
        self.write(NON_ASCII)
        self.write(SPACED)
        self.write("include/game/Ü.h")
        self.write("src/reflection/Ü.cpp")
        self.commit()
        self.write("src/game/Untracked.cpp")   # not tracked: not listed, as before
        self.assert_quoted_by_git(NON_ASCII)
        self.patch(member_batch, "ROOT", self.root)
        self.assertEqual(member_batch.hand_files(), sorted(["include/game/Ü.h", NON_ASCII, SPACED, "src/game/Plain.cpp"]))


class Rename(Repo):
    def test_tools_mentioning_reads_a_non_ascii_tool(self):
        self.write("tools/Ü tool.py", "fn_7100000000()\n")
        self.write("tools/plain.py", "fn_7100000000()\n")
        self.write("tools/other.py", "fn_7100000010()\n")
        self.commit()
        self.assert_quoted_by_git("tools/Ü tool.py")
        self.patch(rename, "ROOT", self.root)
        self.assertEqual(sorted(rename.tools_mentioning("fn_7100000000")), ["tools/plain.py", "tools/Ü tool.py"])


class Objsame(Repo):
    def test_changed_since_lists_non_ascii_sources(self):
        self.write(NON_ASCII, "a\n")
        self.commit()
        self.write(NON_ASCII, "b\n")   # changed against HEAD
        self.write(SPACED)             # untracked
        self.write("docs/Ü.md")        # not a source
        self.assert_quoted_by_git(NON_ASCII, "diff", "--name-only", "HEAD")
        self.patch(objsame, "ROOT", self.root)
        self.patch(baseline, "ROOT", self.root)
        self.assertEqual(objsame.changed_since("HEAD"), sorted([NON_ASCII, SPACED]))


class UnitMove(Repo):
    def test_a_non_ascii_document_naming_a_moved_file_is_rewritten(self):
        self.write("src/game_old/a.cpp", "void a() {}\n")
        self.write("docs/Ü notes.md", "see src/game_old/a.cpp\n")
        self.commit()
        self.assert_quoted_by_git("docs/Ü notes.md")
        self.patch(unit_move, "ROOT", self.root)
        self.patch(unit_move, "SRC", self.root / "src")
        unit_move.apply({self.root / "src/game_old/a.cpp": self.root / "src/game/A.cpp"})
        self.assertEqual((self.root / "docs/Ü notes.md").read_text(encoding="utf-8"), "see src/game/A.cpp\n")


class Verify(Repo):
    def test_policy_files_lists_untracked_non_ascii_names(self):
        self.write("docs/Ü new.txt")
        self.assert_quoted_by_git("docs/Ü new.txt", "ls-files", "--others", "--exclude-standard")
        self.patch(verify, "ROOT", self.root)
        self.patch(policy_check, "ROOT", self.root)
        self.assertEqual(verify.policy_files(), ["data/functions/main_00.csv", "docs/Ü new.txt", "src/game/Plain.cpp"])


class NameBatch(Repo):
    def test_tree_lists_non_ascii_files_and_directories(self):
        self.write("src/game/CÜ/CÜ.cpp", "void f() {}\n")
        self.write("src/game/CFoo/Two words.cpp", "void g() {}\n")
        self.commit()
        self.assert_quoted_by_git("src/game/CÜ/CÜ.cpp")
        self.patch(name_batch, "ROOT", self.root)
        tree = name_batch.Tree("HEAD")
        self.assertEqual(tree.ls("src/game"), ["src/game/CFoo/Two words.cpp", "src/game/CÜ/CÜ.cpp",
                                               "src/game/Plain.cpp"])
        self.assertEqual(tree.read("src/game/CÜ/CÜ.cpp"), "void f() {}\n")
        self.assertEqual(tree.dirs("src"), ["src", "src/game", "src/game/CFoo", "src/game/CÜ"])
        with self.assertRaises(SystemExit):
            name_batch.Tree("no-such-ref").ls("src")


if __name__ == "__main__":
    unittest.main()
