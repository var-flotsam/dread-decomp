"""tools/family_read.py: a read's seed is derived from committed state and written with the row, a second draw of
the same family and release waits for the first to be recorded, a failed read stops re-reads of its release, and
the file checks itself: derived seeds recomputed, dates in order, the standard sample size (owner, 2026-12-09, the
second review's R2-6). A made-up file, git and sampler; no game data."""
import contextlib
import io
import re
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
BASE = "b" * 40

# The one problem `check` reports only for want of history: a drawn row's generator_commit is older than a shallow
# clone's tip. The hosted `compile` and `tool tests (Windows)` jobs check out shallow; the gate itself is the `policy`
# job's `family_read.py check`, whose checkout has the whole history (fetch-depth: 0), where nothing is tolerated.
NEEDS_HISTORY = re.compile(r"git cannot name its generator_commit '[0-9a-f]+' \(a full clone is needed to check the "
                           r"seed\)$")


def is_shallow(root: Path = progress.REPO) -> bool:
    """Whether the clone at `root` is shallow (git rev-parse --is-shallow-repository)."""
    code, out = progress._git("rev-parse", "--is-shallow-repository", root=root)
    return code == 0 and out.strip() == "true"


def without_history_problems(problems: list[str], shallow: bool) -> list[str]:
    """The problems a test asserts absent: all of them in a full clone; in a shallow one, all but NEEDS_HISTORY."""
    return [p for p in problems if not (shallow and NEEDS_HISTORY.search(p))]


class FakeGit:
    """HEAD c0ffee000000, origin/main BASE, every release file's blob `blob-<n>` (n changes with `bump`)."""

    def __init__(self, dirty=False, base=BASE, version=1):
        self.dirty, self.base, self.version = dirty, base, version

    def __call__(self, *args):
        if args[:2] == ("diff", "--quiet"):
            return (1, "") if self.dirty else (0, "")
        if args[:2] == ("rev-parse", "--short=12"):
            return 0, "c0ffee000000"
        if args[:3] == ("rev-parse", "--verify", "--quiet"):
            ref = args[3][: -len("^{commit}")]
            if ref == "origin/main":
                return 0, self.base
            return (0, ref) if ref in ("c0ffee000000", self.base, "a" * 40) else (1, "")
        if args[0] == "rev-parse" and ":" in args[1]:
            commit, path = args[1].split(":", 1)
            return (0, f"blob-{self.version}-{path}") if commit == "c0ffee000000" else (128, "")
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
        return fr.draw(FAM, self.path, kw.pop("count", 20), "2.1.0", git=kw.pop("git", FakeGit()),
                       state=kw.pop("state", CURRENT), sampler=sampler, today="2026-12-10", **kw)

    def test_draw_writes_a_pending_row_with_its_derived_seed(self):
        row, picked = self.draw()
        self.assertEqual(len(picked), 20)
        rows = progress.read_family_reads(self.path)
        self.assertEqual(len(rows), 1)
        r = rows[0]
        self.assertEqual((r["family"], r["generator_commit"], r["verdict"], r["sample_size"], r["failed"],
                          r["seed_from"]), (FAM, "c0ffee000000", "pending", "20", "", BASE))
        release = fr.release_id("c0ffee000000", progress.release_paths(r), FakeGit())
        self.assertEqual(r["seed"], str(fr.derive_seed(FAM, release, BASE, 0)))
        self.assertIn(f"random.Random({r['seed']}).sample over the 500 functions", r["notes"])
        self.assertEqual(fr.problems(self.path, git=FakeGit(), legacy=0, imports_from=0), [])
        # a pending draw counts for nothing
        self.assertEqual(progress.family_states(rows, state=CURRENT), {})

    def test_discarding_the_draw_and_drawing_again_gives_the_same_seed(self):
        first, _ = self.draw()
        self.path.write_text(HEADER + "\n", encoding="utf-8")   # the working tree discarded
        again, _ = self.draw()
        self.assertEqual(first["seed"], again["seed"])
        # another origin/main commit or another release gives another seed
        self.path.write_text(HEADER + "\n", encoding="utf-8")
        self.assertNotEqual(self.draw(git=FakeGit(base="a" * 40))[0]["seed"], first["seed"])
        self.path.write_text(HEADER + "\n", encoding="utf-8")
        self.assertNotEqual(self.draw(git=FakeGit(version=2))[0]["seed"], first["seed"])

    def test_a_second_draw_waits_for_the_first_to_be_recorded(self):
        first, _ = self.draw()
        with self.assertRaisesRegex(SystemExit, "pending"):
            self.draw()
        fr.record(FAM, self.path, 0, "independent subagent", "20 of 20 passed")
        second, _ = self.draw()   # recorded and passed: another read of the same release may be drawn
        self.assertNotEqual(first["seed"], second["seed"])   # one more earlier row of the family
        self.assertEqual([r["verdict"] for r in progress.read_family_reads(self.path)], ["pass", "pending"])
        self.assertEqual(fr.problems(self.path, git=FakeGit(), legacy=0, imports_from=0), [])

    def test_no_re_read_after_a_failed_read_of_the_release(self):
        first, _ = self.draw()
        row = fr.record(FAM, self.path, 2, "independent subagent", "18 of 20 passed")
        self.assertEqual((row["verdict"], row["failed"]), ("fail", "2"))
        with self.assertRaisesRegex(SystemExit, "no re-read counts"):
            self.draw()
        # once the generator or its data changed, the old read is another release's, and a draw is allowed
        self.draw(state=lambda r: ("changed", "x") if r["seed"] == first["seed"] else ("current", ""))

    def test_refused_while_the_generator_differs_from_head(self):
        with self.assertRaisesRegex(SystemExit, "differ from HEAD"):
            self.draw(git=FakeGit(dirty=True))

    def test_another_size_needs_a_reason(self):
        with self.assertRaisesRegex(SystemExit, "--size-why"):
            self.draw(count=10)
        row, _ = self.draw(count=10, size_why="a second look at the ten that failed last time")
        self.assertIn("sample size 10 because a second look", row["notes"])
        self.assertEqual(fr.problems(self.path, git=FakeGit(), legacy=0, imports_from=0), [])

    def test_only_the_rule_s_sub_families(self):
        with self.assertRaisesRegex(SystemExit, "not a family"):
            fr.draw("tables", self.path, 20, "2.1.0", git=FakeGit(), state=CURRENT, sampler=sampler)

    def test_record_checks_its_count_and_needs_a_pending_row(self):
        with self.assertRaisesRegex(SystemExit, "0 pending"):
            fr.record(FAM, self.path, 0, "r", "")
        self.draw()
        with self.assertRaisesRegex(SystemExit, "between 0"):
            fr.record(FAM, self.path, 21, "r", "")
        with self.assertRaisesRegex(SystemExit, "--reader"):
            fr.record(FAM, self.path, 0, " ", "")

    def test_record_keeps_the_other_lines_as_they_are(self):
        old = HEADER + '\nreflection,src/reflection/*.cpp,abc,2026-11-23,20,fail,"independent agent",note,12,\n'
        self.path.write_text(old, encoding="utf-8")
        self.draw()
        fr.record(FAM, self.path, 0, "reader", "")
        self.assertTrue(self.path.read_text(encoding="utf-8").startswith(old))


class Check(unittest.TestCase):
    def check(self, *rows: str, legacy: int = 10) -> list[str]:
        with tempfile.TemporaryDirectory() as d:
            p = Path(d) / "family_reads.csv"
            p.write_text(HEADER + "\n" + "".join(r + "\n" for r in rows), encoding="utf-8")
            return fr.problems(p, git=FakeGit(), legacy=legacy, imports_from=0)

    def test_the_tracked_file(self):
        # in a full clone, no problem at all; in a shallow one (two hosted jobs), every problem but a drawn row's
        # generator_commit that the clone has no history for (the policy job's full clone checks that seed)
        self.assertEqual(without_history_problems(fr.problems(progress.FAMILY_READS), is_shallow()), [])
        # the boundary: the first LEGACY_ROWS rows are the ones written by hand before the tool (to 2026-12-09)
        rows = progress.read_family_reads()
        self.assertGreaterEqual(len(rows), fr.LEGACY_ROWS)
        self.assertTrue(all(r["date"] <= "2026-12-09" and not r.get("seed_from") for r in rows[:fr.LEGACY_ROWS]))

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

    def test_dates_in_order_and_the_standard_size(self):
        got = self.check(f"{FAM},s,abc,2026-12-02,20,pass,r,n,0,1", f"{FAM},s,abc,2026-12-01,20,pass,r,n,0,2")
        self.assertEqual(len(got), 1)
        self.assertIn("earlier than the row above's 2026-12-02", got[0])
        self.assertIn("a sample of 19, not 20", self.check(f"{FAM},s,abc,2026-12-01,19,pass,r,n,0,1")[0])
        self.assertEqual(self.check(f"{FAM},s,abc,2026-12-01,19,pass,r,sample size 19 because one was a duplicate,0,1"),
                         [])

    def test_a_row_after_the_boundary_needs_its_derived_seed(self):
        release = fr.release_id("c0ffee000000", progress.release_paths({"family": FAM, "scope": "s"}), FakeGit())
        good = fr.derive_seed(FAM, release, BASE, 1)
        legacy = f"{FAM},s,abc,2026-12-01,20,pass,r,n,0,7"
        drawn = f"{FAM},s,c0ffee000000,2026-12-02,20,pass,r,n,0,{good},{BASE}"
        self.assertEqual(self.check(legacy, drawn, legacy=1), [])
        # a seed picked by hand, a row without seed_from, a seed_from git cannot name: each fails
        self.assertIn("not the one derived", self.check(legacy, drawn.replace(str(good), "12345"), legacy=1)[0])
        self.assertIn("no seed_from", self.check(legacy, f"{FAM},s,c0ffee000000,2026-12-02,20,pass,r,n,0,{good}",
                                                 legacy=1)[0])
        self.assertIn("cannot name its seed_from", self.check(legacy, drawn.replace(BASE, "c" * 40), legacy=1)[0])
        # its position counts: the same row with no earlier row of the family is another seed
        self.assertIn("not the one derived", self.check(drawn, legacy=0)[0])


class ShallowClone(unittest.TestCase):
    """A synthetic repository and a shallow clone of it: a drawn row whose generator_commit the clone lacks is the
    only problem tolerated there, and only there; the check itself stays as strict in both."""

    def git(self, cwd: Path, *args: str) -> str:
        return subprocess.run(["git", *args], cwd=cwd, check=True, capture_output=True, text=True).stdout.strip()

    def test_only_the_history_problem_is_tolerated_and_only_when_shallow(self):
        with tempfile.TemporaryDirectory() as d:
            full, shallow = Path(d) / "full", Path(d) / "shallow"
            full.mkdir()
            self.git(full, "init", "-q")
            for i in (1, 2):
                (full / "f.txt").write_text(str(i), encoding="utf-8")
                self.git(full, "add", "f.txt")
                self.git(full, "-c", "user.name=t", "-c", "user.email=t@t", "commit", "-q", "-m", str(i))
            old = self.git(full, "rev-parse", "HEAD~1")
            self.git(Path(d), "clone", "-q", "--depth", "1", full.resolve().as_uri(), "shallow")
            self.assertEqual((is_shallow(full), is_shallow(shallow)), (False, True))

            def problems(root: Path, seed: str | None = None, verdict: str = "pass") -> list[str]:
                git = lambda *a: progress._git(*a, root=root)  # noqa: E731
                if seed is None:
                    release = fr.release_id(old, progress.release_paths({"family": FAM, "scope": fr.SCOPE}), git)
                    seed = str(fr.derive_seed(FAM, release, old, 0))
                p = root / "family_reads.csv"
                p.write_text(f"{HEADER}\n{FAM},{fr.SCOPE},{old[:12]},2026-12-10,20,{verdict},r,n,"
                             f"{0 if verdict == 'pass' else ''},{seed},{old}\n", encoding="utf-8")
                return fr.problems(p, git=git, legacy=0, imports_from=0)

            # the full clone: the row's seed checks, nothing to tolerate; a wrong seed fails
            self.assertEqual(problems(full), [])
            self.assertIn("not the one derived", problems(full, seed="12345")[0])
            # the shallow clone: the check reports the missing history (it is not silent), and the test tolerates it
            got = problems(shallow, seed="12345")
            self.assertEqual(len(got), 1)
            self.assertRegex(got[0], NEEDS_HISTORY)
            self.assertEqual(without_history_problems(got, True), [])
            self.assertEqual(without_history_problems(got, False), got)   # never in a full clone
            # any other problem still shows in the shallow clone
            got = problems(shallow, seed="12345", verdict="maybe")
            self.assertEqual(len(without_history_problems(got, True)), 1)
            self.assertIn("not one of", without_history_problems(got, True)[0])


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
