"""tools/family_read.py: a read's seed is drawn once and written with the row, a second draw of the same family and
release waits for the first to be recorded, a failed read stops re-reads of its release, and the file checks on its
own (owner, 2026-12-09, the second review's R2-6). A made-up file, git and sampler; no game data."""
import tempfile
import unittest
from pathlib import Path

from tools.tests import _path  # noqa: F401
import family_read as fr
import progress

FAM = "reflection-declared"
HEADER = ",".join(progress.FAMILY_COLUMNS)


def git(*args, dirty=False):
    if args[:2] == ("diff", "--quiet"):
        return (1, "") if dirty else (0, "")
    if args[0] == "rev-parse":
        return 0, "c0ffee000000"
    return 0, ""


def sampler(family, seed, count, version):
    return [(f"src/reflection/F{i}.cpp", 0x7100000000 + 16 * i, f"C{i}::refl_Equals") for i in range(count)], 500


CURRENT = lambda row: ("current", "")  # noqa: E731


class Draw(unittest.TestCase):
    def setUp(self):
        self.tmp = tempfile.TemporaryDirectory()
        self.path = Path(self.tmp.name) / "family_reads.csv"
        self.path.write_text(HEADER + "\n", encoding="utf-8")

    def tearDown(self):
        self.tmp.cleanup()

    def draw(self, **kw):
        return fr.draw(FAM, self.path, 20, "2.1.0", git=kw.pop("git", git), state=kw.pop("state", CURRENT),
                       sampler=sampler, today="2026-12-10", **kw)

    def test_draw_writes_a_pending_row_with_its_seed(self):
        row, picked = self.draw(seed=12345)
        self.assertEqual(len(picked), 20)
        rows = progress.read_family_reads(self.path)
        self.assertEqual(len(rows), 1)
        r = rows[0]
        self.assertEqual((r["family"], r["generator_commit"], r["verdict"], r["seed"], r["sample_size"], r["failed"]),
                         (FAM, "c0ffee000000", "pending", "12345", "20", ""))
        self.assertIn("random.Random(12345).sample over the 500 functions", r["notes"])
        self.assertEqual(fr.problems(self.path), [])
        # a pending draw counts for nothing
        self.assertEqual(progress.family_states(rows, state=CURRENT), {})

    def test_a_second_draw_waits_for_the_first_to_be_recorded(self):
        self.draw(seed=1)
        with self.assertRaisesRegex(SystemExit, "pending"):
            self.draw(seed=2)
        fr.record(FAM, self.path, 0, "independent subagent", "20 of 20 passed")
        self.draw(seed=2)   # recorded and passed: another read of the same release may be drawn
        self.assertEqual([r["verdict"] for r in progress.read_family_reads(self.path)], ["pass", "pending"])

    def test_no_re_read_after_a_failed_read_of_the_release(self):
        self.draw(seed=1)
        row = fr.record(FAM, self.path, 2, "independent subagent", "18 of 20 passed")
        self.assertEqual((row["verdict"], row["failed"]), ("fail", "2"))
        with self.assertRaisesRegex(SystemExit, "no re-read counts"):
            self.draw(seed=2)
        # once the generator or its data changed, the old read is another release's, and a draw is allowed
        self.draw(seed=2, state=lambda r: ("changed", "x") if r["seed"] == "1" else ("current", ""))

    def test_refused_while_the_generator_differs_from_head(self):
        with self.assertRaisesRegex(SystemExit, "differ from HEAD"):
            self.draw(git=lambda *a: git(*a, dirty=True))

    def test_only_the_rule_s_sub_families(self):
        with self.assertRaisesRegex(SystemExit, "not a family"):
            fr.draw("tables", self.path, 20, "2.1.0", git=git, state=CURRENT, sampler=sampler)

    def test_record_checks_its_count_and_needs_a_pending_row(self):
        with self.assertRaisesRegex(SystemExit, "0 pending"):
            fr.record(FAM, self.path, 0, "r", "")
        self.draw(seed=7)
        with self.assertRaisesRegex(SystemExit, "between 0"):
            fr.record(FAM, self.path, 21, "r", "")
        with self.assertRaisesRegex(SystemExit, "--reader"):
            fr.record(FAM, self.path, 0, " ", "")

    def test_record_keeps_the_other_lines_as_they_are(self):
        old = HEADER + '\nreflection,src/reflection/*.cpp,abc,2026-11-23,20,fail,"independent agent",note,12,\n'
        self.path.write_text(old, encoding="utf-8")
        self.draw(seed=9)
        fr.record(FAM, self.path, 0, "reader", "")
        self.assertTrue(self.path.read_text(encoding="utf-8").startswith(old))


class Check(unittest.TestCase):
    def check(self, *rows: str) -> list[str]:
        with tempfile.TemporaryDirectory() as d:
            p = Path(d) / "family_reads.csv"
            p.write_text(HEADER + "\n" + "".join(r + "\n" for r in rows), encoding="utf-8")
            return fr.problems(p)

    def test_the_tracked_file(self):
        self.assertEqual(fr.problems(progress.FAMILY_READS), [])

    def test_counts_agree_with_verdicts(self):
        ok = f"{FAM},s,abc,2026-12-01,20,pass,r,n,0,1"
        self.assertEqual(self.check(ok), [])
        self.assertIn("verdict pass with 2 failed", self.check(f"{FAM},s,abc,2026-12-01,20,pass,r,n,2,1")[0])
        self.assertIn("verdict fail with 0 failed", self.check(f"{FAM},s,abc,2026-12-01,20,fail,r,n,0,1")[0])
        self.assertIn("21 failed of a sample of 20", self.check(f"{FAM},s,abc,2026-12-01,20,fail,r,n,21,1")[0])
        self.assertIn("not one of", self.check(f"{FAM},s,abc,2026-12-01,20,maybe,r,n,,1")[0])

    def test_one_pending_draw_and_no_seed_twice(self):
        got = self.check(f"{FAM},s,abc,2026-12-01,20,pending,,n,,1", f"{FAM},s,abc,2026-12-01,20,pending,,n,,2")
        self.assertEqual(len(got), 1)
        self.assertIn("2 pending draws", got[0])
        got = self.check(f"{FAM},s,abc,2026-12-01,20,pass,r,n,0,5", f"{FAM},s,abc,2026-12-02,20,pass,r,n,0,5")
        self.assertIn("seed 5 already drawn", got[0])
        self.assertIn("with no seed", self.check(f"{FAM},s,abc,2026-12-01,20,pending,,n,,")[0])


if __name__ == "__main__":
    unittest.main()
