"""tools/family_read.py: a read is keyed on its sub-family's text and membership (owner, 2026-12-15, the friction
audit's 2.8), its seed is the key's, one read per key, nothing written before the read, and the file checks itself
and against its base; `migrate` rewrites the columns used before 2026-12-15. A made-up file, git and sub-family; no
game data."""
import contextlib
import io
import subprocess
import sys
import tempfile
import unittest
from pathlib import Path
from unittest import mock

from tools.tests import _path  # noqa: F401
import family_read as fr
import progress

FAM = "reflection-declared"
HEADER = ",".join(progress.FAMILY_COLUMNS)
OLD_HEADER = ",".join(fr.OLD_COLUMNS)


def classes(n: int = 30, family: str = FAM, text: str = "t") -> list[tuple[str, int, str, str, str]]:
    """A made-up sub-family of `n` functions (classes()' rows), each own text hashed from `text`."""
    return [(f"src/reflection/f{i // 10}.cpp", 0x7100000000 + 0x10 * i, f"C{i}::refl_Equals", family, text * 64)
            for i in range(n)]


class FakeGit:
    """A clean tree at HEAD c0ffee000000 unless `dirty` lists changed paths."""

    def __init__(self, dirty=()):
        self.dirty = list(dirty)

    def __call__(self, *args):
        if args[0] == "status":
            return 0, "\n".join(f" M {p}" for p in self.dirty).strip()
        if args[:3] == ("rev-parse", "--short=12", "HEAD"):
            return 0, "c0ffee000000"
        raise AssertionError(f"unexpected git {args}")


class Seed(unittest.TestCase):
    def test_one_key_one_seed(self):
        a, b = "a" * 64, "b" * 64
        self.assertEqual(fr.derive_seed(FAM, a), fr.derive_seed(FAM, a))
        self.assertNotEqual(fr.derive_seed(FAM, a), fr.derive_seed(FAM, b))
        self.assertNotEqual(fr.derive_seed(FAM, a), fr.derive_seed("reflection-open", a))
        self.assertLess(fr.derive_seed(FAM, a), 2 ** 64)


class DrawAndRecord(unittest.TestCase):
    def setUp(self):
        # FAM counts by the script checks since 2026-12-28 and is not drawn; it stands here for a family that is.
        uncounted = mock.patch.object(progress, "COUNTED_BY_CHECKS", frozenset())
        uncounted.start()
        self.addCleanup(uncounted.stop)
        self.tmp = tempfile.TemporaryDirectory()
        self.addCleanup(self.tmp.cleanup)
        self.path = Path(self.tmp.name) / "family_reads.csv"
        self.path.write_text(HEADER + "\n", encoding="utf-8")
        self.classes = classes()

    def draw(self, cls=None, git=None, **kw):
        return fr.draw(FAM, self.path, kw.pop("count", 20), "9.9.9", git=git or FakeGit(),
                       classes=self.classes if cls is None else cls, **kw)

    def record(self, seed, failed=0, names=(), cls=None, git=None, **kw):
        return fr.record(FAM, self.path, seed, failed, kw.pop("reader", "independent subagent"), kw.pop("notes", ""),
                         names, git=git or FakeGit(), classes=self.classes if cls is None else cls,
                         today=kw.pop("today", "2026-12-16"), **kw)

    def test_draw_writes_nothing_and_gives_the_key_s_seed_every_time(self):
        before = self.path.read_text(encoding="utf-8")
        got = self.draw()
        self.assertEqual(self.path.read_text(encoding="utf-8"), before)
        key = progress.split_keys(self.classes)[FAM]
        self.assertEqual((got["key"], got["seed"], got["commit"]), (key, fr.derive_seed(FAM, key), "c0ffee000000"))
        self.assertEqual(len(got["sample"]), 20)
        self.assertEqual(got["population"], 30)
        self.assertEqual(self.draw(), got)   # drawing again on the same tree: the same sample

    def test_the_sample_is_the_one_refl_families_draws(self):
        import random
        got = self.draw()
        pool = [c for c in self.classes if c[3] == FAM]
        want = random.Random(got["seed"]).sample(pool, 20)
        self.assertEqual(got["sample"], [(c[0], c[1], c[2]) for c in want])

    def test_a_pass_is_recorded_with_its_key_and_stands(self):
        got = self.draw()
        row = self.record(got["seed"])
        self.assertEqual((row["verdict"], row["failed"], row["seed"], row["key"], row["sample_size"]),
                         ("pass", "0", str(got["seed"]), got["key"], "20"))
        self.assertIn(f"at key {got['key'][:12]}", row["notes"])
        self.assertEqual(fr.problems(self.path), [])
        # the key has its read: no second draw or record of it
        with self.assertRaisesRegex(SystemExit, "already has a read"):
            self.draw()
        with self.assertRaisesRegex(SystemExit, "already has a read"):
            self.record(got["seed"])
        states = progress.family_states(progress.read_family_reads(self.path), progress.split_keys(self.classes))
        self.assertEqual(states[FAM]["state"], "passed")

    def test_a_fail_names_its_functions_and_stands_until_the_text_changes(self):
        got = self.draw()
        first = got["sample"][0]
        row = self.record(got["seed"], 1, [first[2]], notes="its member is untyped")
        self.assertEqual((row["verdict"], row["failed"]), ("fail", "1"))
        self.assertIn(f"failed: {first[2]} ({first[1]:#x})", row["notes"])
        self.assertTrue(row["notes"].endswith("; its member is untyped"))
        with self.assertRaisesRegex(SystemExit, "already has a read"):
            self.draw()
        # a function's own text changes (a fix merged): another key, another seed, a new read allowed
        changed = list(self.classes)
        changed[0] = changed[0][:4] + ("u" * 64,)
        again = self.draw(changed)
        self.assertNotEqual(again["key"], got["key"])
        self.assertNotEqual(again["seed"], got["seed"])
        keys = progress.split_keys(changed)
        self.assertEqual(progress.family_states(progress.read_family_reads(self.path), keys)[FAM]["state"], "changed")
        self.record(again["seed"], cls=changed, today="2026-12-17")
        self.assertEqual(progress.family_states(progress.read_family_reads(self.path), keys)[FAM]["state"], "passed")
        self.assertEqual(fr.problems(self.path), [])

    def test_membership_changes_the_key(self):
        key = self.draw()["key"]
        moved = [c if i else c[:3] + ("reflection-open",) + c[4:] for i, c in enumerate(self.classes)]
        self.assertNotEqual(self.draw(moved)["key"], key)                         # a function left
        self.assertNotEqual(self.draw(self.classes + classes(31)[30:])["key"], key)   # one joined
        renamed = [c if i else c[:2] + ("D0::refl_Equals",) + c[3:] for i, c in enumerate(self.classes)]
        self.assertNotEqual(self.draw(renamed)["key"], key)
        other = [c[:3] + ("reflection-open",) + c[4:] for c in classes(5)]   # another family's functions
        self.assertEqual(self.draw(self.classes + other)["key"], key)

    def test_record_refuses_a_seed_that_is_not_the_key_s(self):
        got = self.draw()
        changed = [c if i else c[:4] + ("u" * 64,) for i, c in enumerate(self.classes)]
        with self.assertRaisesRegex(SystemExit, "changed since the draw"):
            self.record(got["seed"], cls=changed)
        self.assertEqual(self.path.read_text(encoding="utf-8"), HEADER + "\n")

    def test_record_checks_the_count_names_and_reader(self):
        got = self.draw()
        name = got["sample"][0][2]
        with self.assertRaisesRegex(SystemExit, "between 0 and"):
            self.record(got["seed"], 21)
        with self.assertRaisesRegex(SystemExit, "name each sampled function"):
            self.record(got["seed"], 1)
        with self.assertRaisesRegex(SystemExit, "not a function of this read's sample"):
            self.record(got["seed"], 1, ["Nope::refl_Equals"])
        short = name.split("::", 1)[1]
        with self.assertRaisesRegex(SystemExit, "did you mean"):
            self.record(got["seed"], 1, [short])
        with self.assertRaisesRegex(SystemExit, "--reader is required"):
            self.record(got["seed"], reader=" ")
        self.assertEqual(self.path.read_text(encoding="utf-8"), HEADER + "\n")

    def test_refused_on_a_changed_tree(self):
        with self.assertRaisesRegex(SystemExit, "differ from HEAD or are untracked .*src/reflection/x.cpp"):
            self.draw(git=FakeGit(["src/reflection/x.cpp"]))
        got = self.draw()
        with self.assertRaisesRegex(SystemExit, "a read's key must be a commit's"):
            self.record(got["seed"], git=FakeGit(["include/a.h"]))

    def test_a_smaller_sample_is_never_drawn_and_a_larger_needs_a_reason(self):
        # decision 8: one read of 20, not one read of any size; a reason in the notes does not make a short read count
        for count in (1, 5, 19):
            with self.assertRaisesRegex(SystemExit, "fewer than 20, never counts"):
                self.draw(count=count, size_why="a test")
        with self.assertRaisesRegex(SystemExit, "needs --size-why"):
            self.draw(count=25)
        got = self.draw(count=25, size_why="a test")
        row = self.record(got["seed"], count=25, size_why="a test")
        self.assertIn("sample size 25 because a test", row["notes"])
        self.assertEqual(fr.problems(self.path), [])
        states = progress.family_states(progress.read_family_reads(self.path), progress.split_keys(self.classes),
                                        progress.split_sizes(self.classes))
        self.assertEqual(states[FAM]["state"], "passed")

    def test_a_smaller_family_is_read_whole_and_counts(self):
        small = classes(7)
        got = self.draw(small)
        self.assertEqual((len(got["sample"]), got["population"]), (7, 7))
        row = self.record(got["seed"], cls=small, today="2026-12-17")
        self.assertIn("sample size 7 because the family has only 7 functions", row["notes"])
        self.assertEqual(fr.problems(self.path), [])
        states = progress.family_states(progress.read_family_reads(self.path), progress.split_keys(small),
                                        progress.split_sizes(small))
        self.assertEqual(states[FAM]["state"], "passed")

    def test_only_the_rule_s_counted_sub_families(self):
        with self.assertRaisesRegex(SystemExit, "not a family this tool draws for"):
            fr.draw("reflection", self.path, 20, "9.9.9", git=FakeGit(), classes=self.classes)
        with self.assertRaisesRegex(SystemExit, "never counts"):
            fr.draw("reflection-untyped-pointee", self.path, 20, "9.9.9", git=FakeGit(), classes=self.classes)
        with self.assertRaisesRegex(SystemExit, "no functions in check.py's cache"):
            fr.draw("reflection-open", self.path, 20, "9.9.9", git=FakeGit(), classes=self.classes)


class Check(unittest.TestCase):
    def setUp(self):
        self.tmp = tempfile.TemporaryDirectory()
        self.addCleanup(self.tmp.cleanup)
        self.path = Path(self.tmp.name) / "family_reads.csv"

    def problems(self, *rows: str, legacy: int = 0) -> list[str]:
        self.path.write_text(HEADER + "\n" + "".join(r + "\n" for r in rows), encoding="utf-8")
        return fr.problems(self.path, legacy=legacy)

    @staticmethod
    def row(verdict="pass", failed="0", key="a" * 64, date="2026-12-16", size="20", notes="n", family=FAM,
            seed=None) -> str:
        if seed is None:
            seed = str(fr.derive_seed(family, key)) if key else "7"
        return f"{family},src/reflection/*.cpp,c0ffee000000,{date},{size},{verdict},r,{notes},{failed},{seed},{key}"

    def test_the_tracked_file(self):
        self.assertEqual(fr.problems(progress.FAMILY_READS), [])

    def test_a_good_file(self):
        self.assertEqual(self.problems(self.row(), self.row("fail", "2", "b" * 64)), [])

    def test_counts_agree_with_verdicts(self):
        self.assertIn("verdict pass with 1 failed", self.problems(self.row(failed="1"))[0])
        self.assertIn("verdict fail with 0 failed", self.problems(self.row("fail", "0"))[0])
        self.assertIn("21 failed of a sample of 20", self.problems(self.row("fail", "21"))[0])
        self.assertIn("is not a number", self.problems(self.row(failed=""))[0])
        self.assertIn("not one of pass, fail", self.problems(self.row("pending"))[0])

    def test_dates_in_order_and_the_standard_size(self):
        got = self.problems(self.row(date="2026-12-17"), self.row(key="b" * 64, date="2026-12-16"))
        self.assertIn("earlier than the row above's", got[0])
        self.assertIn("do not say why", self.problems(self.row(size="25"))[0])
        self.assertEqual(self.problems(self.row(size="25", notes="sample size 25 because more")), [])
        # history (no key): a reason is enough, as it was
        self.assertEqual(self.problems(self.row(size="12", key="", notes="sample size 12 because few"), legacy=1), [])

    def test_a_keyed_read_smaller_than_20_is_of_the_whole_family(self):
        # a reason alone no longer makes a short keyed read pass the check (smallread: 1 of 13,177 functions)
        whole = ("drawn by tools/family_read.py: random.Random(1).sample over the {} functions tools/refl_families.py "
                 "puts in reflection-declared sorted by address at key aaaaaaaaaaaa; sample size {} because {}")
        got = self.problems(self.row(size="1", notes=whole.format(13177, 1, "a test")))
        self.assertEqual(len(got), 1, got)
        self.assertIn("a keyed read of 1 functions of the family's 13177: a read smaller than 20 is of the whole "
                      "family or none", got[0])
        got = self.problems(self.row(size="12", notes="sample size 12 because few"))
        self.assertIn("a keyed read of 12 functions: a read smaller than 20", got[0])
        self.assertEqual(self.problems(self.row(size="7", notes=whole.format(7, 7, "the family has only 7 "
                                                                                    "functions"))), [])

    def test_a_key_its_seed_and_one_read_per_key(self):
        self.assertIn("is not the one its family and key give", self.problems(self.row(seed="12345"))[0])
        self.assertIn("is not 64 lowercase hex", self.problems(self.row(key="A" * 64, seed="1"))[0])
        got = self.problems(self.row(), self.row("fail", "1"))
        self.assertTrue(any("a second read of" in p for p in got), got)
        got = self.problems(self.row(family="reflection"))
        self.assertIn("reflection is not a sub-family", got[0])

    def test_rows_without_a_key_are_the_legacy_rows_only(self):
        self.assertEqual(self.problems(self.row(key=""), legacy=1), [])
        got = self.problems(self.row(key=""), self.row(key="", date="2026-12-17", seed="8"), legacy=1)
        self.assertEqual(len(got), 1)
        self.assertIn("no key: a read after the first 1 rows", got[0])

    def test_the_old_header_points_at_migrate_and_side_files_are_gone(self):
        self.path.write_text(OLD_HEADER + "\n", encoding="utf-8")
        self.assertIn("tools/family_read.py migrate", fr.problems(self.path)[0])
        (Path(self.tmp.name) / "family_reads").mkdir()
        (Path(self.tmp.name) / "family_reads" / "x.csv").write_text("", encoding="utf-8")
        got = self.problems(self.row())
        self.assertIn("side files of text hashes are no longer kept", got[0])


class Migrate(unittest.TestCase):
    def test_the_old_columns_into_today_s(self):
        with tempfile.TemporaryDirectory() as d:
            path = Path(d) / "family_reads.csv"
            side = Path(d) / "family_reads"
            side.mkdir()
            (side / f"{FAM}-11.csv").write_text("file,address,function,hash,headers\n", encoding="utf-8")
            rows = [f"reflection,src/reflection/*.cpp,aaa,2026-11-23,20,fail,r,\"a, quoted note\",12,20261123,,,,,",
                    f"{FAM},src/reflection/*.cpp,bbb,2026-12-12,20,fail,r,n,1,11,{'b' * 40},include/x.h,"
                    "C1::refl_Equals,,0x7100000010",
                    f"{FAM},src/reflection/*.cpp,ccc,2026-12-13,20,pass,r,n2,0,12,{'c' * 40},,,C1::refl_Equals,",
                    f"{FAM},src/reflection/*.cpp,ddd,2026-12-14,20,pending,,n3,,13,{'d' * 40},,,,"]
            path.write_text(OLD_HEADER + "\n" + "\n".join(rows) + "\n", encoding="utf-8")
            self.assertEqual(fr.migrate(path), (3, 1, [f"family_reads/{FAM}-11.csv"]))
            self.assertFalse(side.exists())
            got = progress.read_family_reads(path)
            self.assertEqual(path.read_text(encoding="utf-8").splitlines()[0], HEADER)
            self.assertEqual([r["date"] for r in got], ["2026-11-23", "2026-12-12", "2026-12-13"])
            self.assertEqual(got[0]["notes"], "a, quoted note")
            self.assertEqual(got[1]["notes"], f"n [columns dropped 2026-12-15: seed derived with origin/main at "
                                              f"{'b' * 40}; cause include/x.h; failed functions C1::refl_Equals "
                                              "(at 0x7100000010)]")
            self.assertIn("re-judged first C1::refl_Equals", got[2]["notes"])
            self.assertTrue(all(r["key"] == "" for r in got))
            self.assertEqual([(r["verdict"], r["failed"], r["seed"]) for r in got],
                             [("fail", "12", "20261123"), ("fail", "1", "11"), ("pass", "0", "12")])
            self.assertEqual(fr.problems(path, legacy=3), [])
            self.assertEqual(fr.migrate(path), (0, 0, []))   # once


class AgainstTheBase(unittest.TestCase):
    """`check --base` on a real repository: a read recorded at the merge base keeps what it was of and what it
    found; the base may be in the columns before 2026-12-15."""

    def test_a_recorded_read_cannot_be_edited_later(self):
        def git(cwd: Path, *args: str) -> str:
            return subprocess.run(["git", *args], cwd=cwd, check=True, capture_output=True, text=True).stdout.strip()
        with tempfile.TemporaryDirectory() as d:
            root = Path(d)
            (root / "data").mkdir()
            p = root / "data" / "family_reads.csv"
            old = [f"{FAM},s,c1,2026-12-12,20,fail,r,n,1,11,b,include/x.h,C1::refl_Equals,,0x10",
                   f"{FAM},s,c2,2026-12-13,20,pending,,n,,12,b,,,C1::refl_Equals,"]
            p.write_text(OLD_HEADER + "\n" + "\n".join(old) + "\n", encoding="utf-8")
            git(root, "init", "-q")
            git(root, "add", "data/family_reads.csv")
            git(root, "-c", "user.name=t", "-c", "user.email=t@t", "commit", "-q", "-m", "base")
            base = git(root, "rev-parse", "HEAD")
            g = lambda *a: progress._git(*a, root=root)  # noqa: E731

            def against(*lines: str) -> list[str]:
                p.write_text(HEADER + "\n" + "".join(ln + "\n" for ln in lines), encoding="utf-8")
                return fr.base_problems(p, base, git=g)
            kept = f"{FAM},s,c1,2026-12-12,20,fail,r,n [columns dropped],1,11,"
            # migrated: the pending draw dropped, the notes grown; nothing lost
            self.assertEqual(against(kept), [])
            self.assertIn("no longer in the file", against()[0])
            self.assertIn("its verdict changed", against(kept.replace(",fail,r,", ",pass,r,"))[0])
            self.assertIn("its failed changed", against(kept.replace(",1,11,", ",2,11,"))[0])
            # a keyed base: its key is kept too
            key = "a" * 64
            keyed = f"{FAM},s,c3,2026-12-16,20,pass,r,n,0,{fr.derive_seed(FAM, key)},{key}"
            against(kept, keyed)
            git(root, "-c", "user.name=t", "-c", "user.email=t@t", "commit", "-q", "-am", "keyed")
            base = git(root, "rev-parse", "HEAD")
            self.assertEqual(against(kept, keyed, keyed.replace("2026-12-16", "2026-12-17").replace(key, "b" * 64)),
                             [])
            self.assertIn("its key changed", against(kept, keyed.replace(key, "b" * 64))[0])


class HandSeed(unittest.TestCase):
    def test_refl_families_warns_that_a_hand_given_seed_is_no_read(self):
        import refl_families
        err = io.StringIO()
        with mock.patch.object(sys, "argv", ["refl_families.py", "--sample", FAM, "--seed", "7"]), \
                mock.patch.object(refl_families, "classified", return_value=[]), \
                mock.patch.object(refl_families.progress, "load", return_value=[]), \
                contextlib.redirect_stderr(err), contextlib.redirect_stdout(io.StringIO()):
            refl_families.main()
        self.assertIn("--seed 7 is a seed given by hand; this sample is not a recorded read", err.getvalue())
        self.assertIn("tools/family_read.py draw reflection-declared", err.getvalue())


if __name__ == "__main__":
    unittest.main()
