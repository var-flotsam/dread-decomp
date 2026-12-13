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
                           r"(seed|cause)\)$")


def is_shallow(root: Path = progress.REPO) -> bool:
    """Whether the clone at `root` is shallow (git rev-parse --is-shallow-repository)."""
    code, out = progress._git("rev-parse", "--is-shallow-repository", root=root)
    return code == 0 and out.strip() == "true"


def without_history_problems(problems: list[str], shallow: bool) -> list[str]:
    """The problems a test asserts absent: all of them in a full clone; in a shallow one, all but NEEDS_HISTORY."""
    return [p for p in problems if not (shallow and NEEDS_HISTORY.search(p))]


class FakeGit:
    """HEAD `head` (c0ffee000000 unless given), origin/main BASE; every release file's blob `blob-<n>` at HEAD (n is
    `version`) and `blob-1` at c0ffee000000 (so a HEAD of another commit and version is another release); every path
    a file tracked at those two but `missing.h`; `changed`: the paths that differ between any two commits (a failed
    read's cause files); `generated`: the paths .gitattributes marks generated."""

    def __init__(self, dirty=False, base=BASE, version=1, changed=(), generated=(), head="c0ffee000000"):
        self.dirty, self.base, self.version, self.head = dirty, base, version, head
        self.changed, self.generated = set(changed), set(generated)

    def __call__(self, *args):
        if args[:2] == ("diff", "--quiet"):
            return (1, "") if self.dirty else (0, "")
        if args[:4] == ("--literal-pathspecs", "diff", "--no-renames", "--name-only"):
            return 0, "\n".join(p for p in args[args.index("--") + 1:] if p in self.changed)
        if args[:2] == ("cat-file", "-t"):
            commit, path = args[2].split(":", 1)
            known = commit in ("c0ffee000000", self.head)
            return (0, "blob") if known and not path.endswith("missing.h") else (128, "")
        if args[0] == "check-attr":
            p = args[-1]
            return 0, f"{p}: linguist-generated: {'true' if p in self.generated else 'unspecified'}"
        if args[:2] == ("rev-parse", "--short=12"):
            return 0, self.head
        if args[:3] == ("rev-parse", "--verify", "--quiet"):
            ref = args[3][: -len("^{commit}")]
            if ref == "origin/main":
                return 0, self.base
            return (0, ref) if ref in ("c0ffee000000", self.head, self.base, "a" * 40) else (1, "")
        if args[0] == "rev-parse" and ":" in args[1]:
            commit, path = args[1].split(":", 1)
            if commit == self.head:
                return 0, f"blob-{self.version}-{path}"
            return (0, f"blob-1-{path}") if commit == "c0ffee000000" else (128, "")
        return 0, ""


def address(i: int) -> int:
    return 0x7100000000 + 16 * i


def sampler(family, seed, count, version):
    return [(f"src/reflection/F{i}.cpp", address(i), f"C{i}::refl_Equals") for i in range(count)], 500


OTHER = "reflection-other"   # another sub-family, for a function the generator moved


def members_but(*drop: int, renamed: dict | None = None, moved: tuple = ()):
    """A fake generated(): the family's functions C0 to C29 (the sampler's names and addresses), without those in
    `drop` (not generated at all), with those in `renamed` (index -> new name) under another name at the same address,
    and those in `moved` in the sub-family OTHER; and one function of OTHER of its own."""
    renamed = renamed or {}
    return lambda version: [(f"src/reflection/F{i}.cpp", address(i), renamed.get(i, f"C{i}::refl_Equals"),
                             OTHER if i in moved else FAM) for i in range(30) if i not in drop] + [
        ("src/reflection/G.cpp", address(99), "G::refl_Equals", OTHER)]


CURRENT = lambda row: ("current", "")  # noqa: E731


def fake_hash(file, name, root=None, headers=None):
    """read_hash.text_hash for the made-up sample: a hash of the name, and one header."""
    import hashlib
    return hashlib.sha256(name.encode()).hexdigest(), ["include/reflected/X.h"]


class Draw(unittest.TestCase):
    def setUp(self):
        self.tmp = tempfile.TemporaryDirectory()
        self.path = Path(self.tmp.name) / "family_reads.csv"
        self.path.write_text(HEADER + "\n", encoding="utf-8")
        # record draws the sample again (its failed functions are names of it) and finds the functions to re-judge
        # among the family's: the fake ones, never check.py's cache
        for name, fake in (("sample", sampler), ("generated", members_but())):
            patcher = mock.patch.object(fr, name, fake)
            patcher.start()
            self.addCleanup(patcher.stop)
        # draw hashes each sampled function's text (read_hash): a made-up hash of its name, never the tree's text
        patcher = mock.patch.object(fr.read_hash, "text_hash", fake_hash)
        patcher.start()
        self.addCleanup(patcher.stop)

    def tearDown(self):
        self.tmp.cleanup()

    def draw(self, **kw):
        """draw's row and sample; the re-judge entries of the last draw in self.entries."""
        row, picked, self.entries = fr.draw(FAM, self.path, kw.pop("count", 20), "2.1.0", git=kw.pop("git", FakeGit()),
                                            state=kw.pop("state", CURRENT), sampler=sampler, today="2026-12-10", **kw)
        return row, picked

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

    def side(self, row: dict) -> Path:
        return self.path.with_suffix("") / f"{FAM}-{row['seed']}.csv"

    def test_draw_writes_the_side_file_of_text_hashes(self):
        row, picked = self.draw()
        found = fr.read_hash.read(self.side(row))
        self.assertEqual([(r["file"], int(r["address"], 16), r["function"]) for r in found], picked)
        self.assertEqual([r["hash"] for r in found], [fake_hash(f, n)[0] for f, _, n in picked])
        self.assertEqual({r["headers"] for r in found}, {"include/reflected/X.h"})
        self.assertEqual(fr.problems(self.path, git=FakeGit(), legacy=0, imports_from=0, hashes_from=0), [])

    def test_a_draw_with_a_function_it_cannot_hash_is_refused_and_writes_nothing(self):
        with mock.patch.object(fr.read_hash, "text_hash", lambda f, n, root=None, headers=None: None):
            with self.assertRaisesRegex(SystemExit, "no text hash for C0::refl_Equals"):
                self.draw()
        self.assertEqual(progress.read_family_reads(self.path), [])
        self.assertFalse(self.path.with_suffix("").exists())

    def test_check_wants_each_side_file_and_no_other(self):
        row, _ = self.draw()
        side = self.side(row)
        kept = side.read_text()
        side.unlink()
        got = fr.problems(self.path, git=FakeGit(), legacy=0, imports_from=0, hashes_from=0)
        self.assertEqual(len(got), 1)
        self.assertIn("no side file of text hashes", got[0])
        # a row before HASHES_FROM_ROW needs none
        self.assertEqual(fr.problems(self.path, git=FakeGit(), legacy=0, imports_from=0, hashes_from=2), [])
        side.write_text(kept)
        side.with_name(f"{FAM}-1.csv").write_text(kept)   # a side file no row names
        got = fr.problems(self.path, git=FakeGit(), legacy=0, imports_from=0, hashes_from=0)
        self.assertEqual(got, [f"family_reads/{FAM}-1.csv: no drawn row of family_reads.csv names this side file "
                               "(<family>-<seed>.csv)"])
        side.with_name(f"{FAM}-1.csv").unlink()
        side.write_text(kept.replace("0x7100000000", "0x71000000zz"))
        got = fr.problems(self.path, git=FakeGit(), legacy=0, imports_from=0, hashes_from=0)
        self.assertTrue(got and "is not 0x and lowercase hex" in got[0], got)
        side.write_text("\n".join(kept.splitlines()[:-1]) + "\n")   # one function short of the sample
        got = fr.problems(self.path, git=FakeGit(), legacy=0, imports_from=0, hashes_from=0)
        self.assertTrue(got and "19 functions for a sample of 20" in got[0], got)

    def test_record_holds_the_side_file_to_the_sample(self):
        row, _ = self.draw()
        side = self.side(row)
        kept = side.read_text()
        side.write_text(kept.replace("C3::refl_Equals", "C77::refl_Equals"))   # another function put in
        with self.assertRaisesRegex(SystemExit, "does not list the sample drawn again"):
            fr.record(FAM, self.path, 0, "r", "")
        side.unlink()
        with mock.patch.object(fr.read_hash, "HASHES_FROM_ROW", 1):
            with self.assertRaisesRegex(SystemExit, "no side file of text hashes for this draw"):
                fr.record(FAM, self.path, 0, "r", "")
        side.write_text(kept)
        self.assertEqual(fr.record(FAM, self.path, 0, "r", "")["verdict"], "pass")

    def test_a_changed_function_counts_as_unread(self):
        """Two clean reads of 20 pool to 40 sampled (bound 7.2%); with 12 functions of them changed since their draw,
        28 (bound 10.1%), and the family no longer passes (owner, 2026-12-11)."""
        rows = []
        for i in range(2):
            self.draw(git=FakeGit(base=f"{i}" * 40))
            fr.record(FAM, self.path, 0, "r", "")
        rows = progress.read_family_reads(self.path)
        sides = [fr.read_hash.read(self.side(r)) for r in rows]
        changed = {rows[0]["seed"]: [x["function"] for x in sides[0][:12]]}
        unread = lambda r: changed.get(r["seed"], [])  # noqa: E731
        whole = progress.family_states(rows, state=CURRENT, unread=lambda r: [])[FAM]
        self.assertEqual((whole["state"], whole["sampled"], round(100 * whole["bound"], 1)), ("passed", 40, 7.2))
        part = progress.family_states(rows, state=CURRENT, unread=unread)[FAM]
        self.assertEqual((part["state"], part["sampled"], round(100 * part["bound"], 1)), ("failed", 28, 10.1))
        self.assertEqual(part["unread"], [(rows[0]["date"], changed[rows[0]["seed"]])])
        self.assertIn("12 functions of the read of 2026-12-10 changed since and counted as unread",
                      progress.pool_text(part))
        # with no hook, the side files are looked for under the given root: none there, so nothing is unread
        self.assertEqual(progress.family_states(rows, root=Path(self.tmp.name), state=CURRENT)[FAM]["sampled"], 40)

    def test_a_failed_read_keeps_its_count(self):
        self.draw()
        fr.record(FAM, self.path, 1, "r", "", cause=["include/x.h"], git=FakeGit(),
                  failed_functions=["C0::refl_Equals"])
        rows = progress.read_family_reads(self.path)
        pool = progress.pooled(rows, unread=lambda r: ["C0::refl_Equals", "C1::refl_Equals"])
        self.assertEqual((pool["sampled"], pool["failed"], pool["unread"]), (20, 1, []))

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
        row = fr.record(FAM, self.path, 2, "independent subagent", "18 of 20 passed", ["include/x.h"], git=FakeGit(),
                        failed_functions=["C1::refl_Equals", "C2::refl_Equals"])
        self.assertEqual((row["verdict"], row["failed"], row["cause"], row["failed_functions"],
                          row["failed_addresses"]),
                         ("fail", "2", "include/x.h", "C1::refl_Equals | C2::refl_Equals", "0x7100000010 | 0x7100000020"))
        with self.assertRaisesRegex(SystemExit, "no re-read counts"):
            self.draw()
        # once the generator or its data changed, the old read is another release's, and a draw is allowed; its
        # failed functions are carried into the new release and re-judged first (coordinator, second review of #1219)
        row, _ = self.draw(git=FakeGit(head="d00d00000000", version=2),
                           state=lambda r: ("changed", "x") if r["seed"] == first["seed"] else ("current", ""))
        self.assertEqual(row["rejudge"], "C1::refl_Equals | C2::refl_Equals")
        self.assertEqual([e[1] for e in self.entries], ["found", "found"])

    # owner, 2026-12-12: a failed read clears when a file named as its cause changes by content

    def failed_read(self, cause=("include/x.h",), functions=("C1::refl_Equals",)) -> dict:
        """A drawn read of the release, recorded failed with `cause` on `functions`."""
        self.draw()
        return fr.record(FAM, self.path, len(functions), "independent subagent", "failed", list(cause), git=FakeGit(),
                         failed_functions=list(functions))

    def test_a_fail_with_no_cause_keeps_the_old_rule(self):
        # a failed row from before causes were recorded: only a release change clears it, whatever else changed
        self.path.write_text(HEADER + f"\n{FAM},{fr.SCOPE},c0ffee000000,2026-12-10,20,fail,r,n,1,7,{BASE}\n",
                             encoding="utf-8")
        with self.assertRaisesRegex(SystemExit, "no re-read counts until the generator or its data changes"):
            self.draw(git=FakeGit(changed=["include/x.h"]))

    def test_a_draw_after_the_cause_changed(self):
        first = self.failed_read()
        moved = FakeGit(changed=["include/x.h"])
        row, _ = self.draw(git=moved)
        # the seed takes in the cleared read's seed, so it is not the one the same position would give without it
        release = fr.release_id("c0ffee000000", progress.release_paths(row), moved)
        self.assertEqual(row["seed"], str(fr.derive_seed(FAM, release, BASE, 1, [first["seed"]])))
        self.assertNotEqual(row["seed"], str(fr.derive_seed(FAM, release, BASE, 1)))
        # deterministic: discarded and drawn again, the same seed; `check` derives it again from the file and history
        self.assertEqual(fr.problems(self.path, git=moved, legacy=0, imports_from=0), [])
        self.path.write_text("\n".join(fr.lines_of(self.path)[:-1]) + "\n", encoding="utf-8")
        self.assertEqual(self.draw(git=moved)[0]["seed"], row["seed"])
        # and a history in which the cause did not change does not give that seed
        self.assertIn("not the one derived", fr.problems(self.path, git=FakeGit(), legacy=0, imports_from=0)[0])

    def test_a_draw_while_the_cause_is_unchanged_or_changed_back(self):
        self.failed_read(["include/x.h", "include/y.h"])
        # unchanged, or changed and taken back (the fake git's diff is by content, as git's: nothing differs);
        # another file changing clears nothing either
        for git in (FakeGit(), FakeGit(changed=["include/z.h"])):
            with self.assertRaisesRegex(SystemExit, r"one of the files named as its cause changes by content since "
                                                    r"c0ffee000000 \(include/x.h, include/y.h"):
                self.draw(git=git)
        # one of the two is enough
        self.draw(git=FakeGit(changed=["include/y.h"]))

    def test_record_wants_a_cause_and_the_failed_functions_for_a_fail_only(self):
        self.draw()
        one = {"git": FakeGit(), "failed_functions": ["C1::refl_Equals"]}
        with self.assertRaisesRegex(SystemExit, "names its cause"):
            fr.record(FAM, self.path, 1, "r", "", **one)
        with self.assertRaisesRegex(SystemExit, "for a failed read only"):
            fr.record(FAM, self.path, 0, "r", "", ["include/x.h"], git=FakeGit())
        with self.assertRaisesRegex(SystemExit, "--failed 1 with 0 --failed-function"):
            fr.record(FAM, self.path, 1, "r", "", ["include/x.h"], git=FakeGit())
        with self.assertRaisesRegex(SystemExit, "--failed 0 with 1 --failed-function"):
            fr.record(FAM, self.path, 0, "r", "", **one)
        with self.assertRaisesRegex(SystemExit, "not a file tracked at c0ffee000000"):
            fr.record(FAM, self.path, 1, "r", "", ["include/missing.h"],
                      git=FakeGit(), failed_functions=["C1::refl_Equals"])
        with self.assertRaisesRegex(SystemExit, "generated file at c0ffee000000"):
            fr.record(FAM, self.path, 1, "r", "", ["src/reflection/A.cpp"],
                      git=FakeGit(generated=["src/reflection/A.cpp"]), failed_functions=["C1::refl_Equals"])
        # a file that changes on every read or sync would clear the read by itself: only include/, src/, tools/ and
        # data/, not the reads file or its folder
        for bad in ("data/family_reads.csv", "data/family_reads/r1.csv", "docs/JOURNAL.md", "docs/HANDOFF.md",
                    "CLAUDE.md"):
            with self.assertRaisesRegex(SystemExit, "is not allowed", msg=bad):
                fr.record(FAM, self.path, 1, "r", "", [bad], **one)
        # one spelling per file
        for bad in ("include\\x.h", "./include/x.h", "include//x.h", "include/./x.h", "include/../include/x.h",
                    "include/", "/include/x.h", "C:/x.h"):
            with self.assertRaisesRegex(SystemExit, "not a canonical repository path", msg=bad):
                fr.record(FAM, self.path, 1, "r", "", [bad], **one)
        # several paths, given apart or joined with |, recorded once each in order
        row = fr.record(FAM, self.path, 1, "r", "", ["include/x.h | include/y.h", "include/x.h"], **one)
        self.assertEqual((row["cause"], row["failed_functions"]), ("include/x.h | include/y.h", "C1::refl_Equals"))
        self.assertEqual(progress.cause_paths(progress.read_family_reads(self.path)[0]), ["include/x.h", "include/y.h"])

    # the coordinator's application (review of #1219): the read after a cleared one re-judges its failed functions
    # first, and passes only if they pass too

    def test_a_trivial_edit_clears_the_draw_but_the_failure_stands(self):
        first = self.failed_read()
        moved = FakeGit(changed=["include/x.h"])   # say, whitespace: the cause changed by content, nothing fixed
        row, _ = self.draw(git=moved)
        self.assertEqual(row["rejudge"], "C1::refl_Equals")
        self.assertIn("re-judge first the 1 failed function", row["notes"])
        # every re-judged function needs a verdict
        with self.assertRaisesRegex(SystemExit, "give --rejudged NAME=pass\\|fail for each of: C1::refl_Equals"):
            fr.record(FAM, self.path, 0, "r", "", git=moved)
        with self.assertRaisesRegex(SystemExit, "not in the row's rejudge list"):
            fr.record(FAM, self.path, 0, "r", "", git=moved, rejudged=["C9::refl_Hash=pass"])
        with self.assertRaisesRegex(SystemExit, "not NAME=pass, NAME=fail or NAME=gone"):
            fr.record(FAM, self.path, 0, "r", "", git=moved, rejudged=["C1::refl_Equals=maybe"])
        # its own sample passed, the re-judged function failed again: a failed read, with a cause of its own
        with self.assertRaisesRegex(SystemExit, "names its cause"):
            fr.record(FAM, self.path, 0, "r", "", git=moved, rejudged=["C1::refl_Equals=fail"])
        row = fr.record(FAM, self.path, 0, "r", "", ["include/x.h"], git=moved, rejudged=["C1::refl_Equals=fail"])
        self.assertEqual((row["verdict"], row["failed"], row["failed_functions"]), ("fail", "0", "C1::refl_Equals"))
        self.assertEqual(fr.problems(self.path, git=moved, legacy=0, imports_from=0), [])
        # the first read is cleared, the second (whose cause has not changed since) counts, and fails
        reads = progress.read_family_reads(self.path)
        st = progress.family_states(reads, state=CURRENT, cleared=lambda r: (
            ["include/x.h"] if r["seed"] == first["seed"] else []))[FAM]
        self.assertEqual((st["state"], st["still_failing"]), ("failed", ["C1::refl_Equals"]))
        self.assertIn("re-judged and failing again: C1::refl_Equals", progress.pool_text(st))
        self.assertTrue(progress.read_state(st).startswith("read and failed"))

    def test_a_fixed_cause_and_a_pass_count(self):
        self.failed_read()
        fixed = FakeGit(changed=["include/x.h"])
        self.draw(git=fixed)
        row = fr.record(FAM, self.path, 0, "r", "20 of 20 passed", git=fixed, rejudged=["C1::refl_Equals=pass"])
        self.assertEqual((row["verdict"], row["failed_functions"], row["cause"]), ("pass", "", ""))
        self.assertEqual(fr.problems(self.path, git=fixed, legacy=0, imports_from=0), [])
        # the next draw has nothing to re-judge: the read after the cleared one did it
        nxt, _ = self.draw(git=fixed)
        self.assertEqual(nxt["rejudge"], "")
        fr.record(FAM, self.path, 0, "r", "", git=fixed)
        reads = progress.read_family_reads(self.path)
        st = progress.family_states(reads, state=CURRENT, cleared=lambda r: progress.cause_changed(
            r, git=fixed, target="c0ffee000000"))[FAM]
        self.assertEqual((st["state"], st["sampled"], st["reads"]), ("passed", 40, 2))

    def test_two_causes_one_fixed_leaves_the_other_failure(self):
        # two functions failed on two headers; fixing one header allows the draw (any cause), and the read counts only
        # if every earlier failure now passes: the other function still fails, so the read fails
        self.failed_read(["include/x.h", "include/y.h"], ["C1::refl_Equals", "C2::refl_Equals"])
        half = FakeGit(changed=["include/x.h"])
        row, _ = self.draw(git=half)
        self.assertEqual(row["rejudge"], "C1::refl_Equals | C2::refl_Equals")
        row = fr.record(FAM, self.path, 0, "r", "", ["include/y.h"], git=half,
                        rejudged=["C1::refl_Equals=pass", "C2::refl_Equals=fail"])
        self.assertEqual((row["verdict"], row["failed_functions"], row["failed_addresses"]),
                         ("fail", "C2::refl_Equals", "0x7100000020"))
        self.assertIn("re-judged first: 1 pass, 1 fail", row["notes"])
        self.assertEqual(fr.problems(self.path, git=half, legacy=0, imports_from=0), [])
        # and with y.h unchanged since that read, no re-read counts
        with self.assertRaisesRegex(SystemExit, "no re-read counts"):
            self.draw(git=half)

    def test_check_derives_the_rejudge_list(self):
        self.failed_read()
        moved = FakeGit(changed=["include/x.h"])
        self.draw(git=moved)
        lines = fr.lines_of(self.path)
        self.path.write_text("\n".join(lines[:-1] + [lines[-1].replace("C1::refl_Equals", "")]) + "\n",
                             encoding="utf-8")
        got = fr.problems(self.path, git=moved, legacy=0, imports_from=0)
        self.assertEqual(len(got), 1)
        self.assertIn("rejudge (none) is not the failed functions of the failed read it follows (C1::refl_Equals)",
                      got[0])

    # the coordinator's second review of #1219: a failed function is a name of the read's own sample, and one that
    # cannot be found again stops the draw, unless the release changed and its address is gone from the family

    def test_record_refuses_a_failed_function_the_sample_does_not_have(self):
        self.draw()
        for bad in ("C99::refl_Invented", "refl_Equals", "C1::refl_Hash"):
            with self.assertRaisesRegex(SystemExit, "is not a function of this read's sample", msg=bad):
                fr.record(FAM, self.path, 1, "r", "", ["include/x.h"], git=FakeGit(), failed_functions=[bad])
        # a name without its namespace is refused, with the sample's name offered (another sampler than draw's: the
        # side file, which lists draw's sample, is taken away for this; an early row needs none)
        next(self.path.with_suffix("").glob("*.csv")).unlink()
        named = lambda *a: ([("src/reflection/GUI_CCreditsButton.cpp", 0x7100000040,  # noqa: E731
                              "GUI::CCreditsButton::refl_GetClass")] * 20, 500)
        with self.assertRaisesRegex(SystemExit, r"did you mean GUI::CCreditsButton::refl_GetClass\?"):
            fr.record(FAM, self.path, 1, "r", "", ["include/x.h"], git=FakeGit(), sampler=named,
                      failed_functions=["CCreditsButton::refl_GetClass"])
        row = fr.record(FAM, self.path, 1, "r", "", ["include/x.h"], git=FakeGit(), sampler=named,
                        failed_functions=["GUI::CCreditsButton::refl_GetClass"])
        self.assertEqual(row["failed_addresses"], "0x7100000040")

    def test_a_function_to_re_judge_absent_at_draw_time_stops_the_draw(self):
        self.failed_read()
        moved = FakeGit(changed=["include/x.h"])   # the same release: only the cause changed
        before = self.path.read_text(encoding="utf-8")
        # neither its name nor its address is in the family, and the release is the failed read's: the cache is stale
        # or the name was never right; nothing is drawn, and the coordinator is told
        with self.assertRaisesRegex(SystemExit, r"cannot be found to re-judge or resolved.*tell the coordinator.*"
                                                r"C1::refl_Equals \(0x7100000010\) is generated neither by name in "
                                                r"reflection-declared nor by address"):
            self.draw(git=moved, index=members_but(1))
        # the name at another address than the failed read recorded
        with self.assertRaisesRegex(SystemExit, r"C1::refl_Equals is in the family at 0x7100000020, not at "
                                                r"0x7100000010"):
            self.draw(git=moved, index=lambda v: [("F.cpp", address(2), "C1::refl_Equals", FAM)])
        self.assertEqual(self.path.read_text(encoding="utf-8"), before)
        # a row with no address for it (a file edited by hand) cannot be re-judged either
        self.path.write_text(before.replace(",0x7100000010", ","), encoding="utf-8")
        with self.assertRaisesRegex(SystemExit, "records no address for it"):
            self.draw(git=moved)

    def release_change(self) -> FakeGit:
        """The failed read of C1, then another release (the generator or its data changed) at HEAD d00d00000000."""
        first = self.failed_read()
        self.old = lambda r: ("changed", "x") if r["seed"] == first["seed"] else ("current", "")  # noqa: E731
        return FakeGit(head="d00d00000000", version=2)

    def test_a_release_change_carries_the_failure_into_the_re_judge(self):
        new = self.release_change()
        row, _ = self.draw(git=new, state=self.old)
        self.assertEqual(row["rejudge"], "C1::refl_Equals")
        with self.assertRaisesRegex(SystemExit, "give --rejudged NAME=pass\\|fail for each of: C1::refl_Equals"):
            fr.record(FAM, self.path, 0, "r", "", git=new)
        row = fr.record(FAM, self.path, 0, "r", "", ["include/x.h"], git=new, rejudged=["C1::refl_Equals=fail"])
        self.assertEqual((row["verdict"], row["failed_functions"], row["failed_addresses"]),
                         ("fail", "C1::refl_Equals", "0x7100000010"))
        self.assertEqual(fr.problems(self.path, git=new, legacy=0, imports_from=0), [])
        # `check` derives the carried list from the file alone: emptied by hand, it fails
        lines = fr.lines_of(self.path)
        self.path.write_text("\n".join(lines[:-1] + [lines[-1].replace(",C1::refl_Equals,0x", ",,0x")]) + "\n",
                             encoding="utf-8")
        self.assertTrue(any("rejudge (none) is not the failed functions" in p
                            for p in fr.problems(self.path, git=new, legacy=0, imports_from=0)))

    def test_gone_only_by_address_after_a_release_change(self):
        new = self.release_change()
        # neither its name nor its address is in the family after the release change: resolved, as gone
        row, _ = self.draw(git=new, state=self.old, index=members_but(1))
        self.assertEqual([e[:2] for e in self.entries], [("C1::refl_Equals", "gone")])
        with self.assertRaisesRegex(SystemExit, "it is gone .*give C1::refl_Equals=gone"):
            fr.record(FAM, self.path, 0, "r", "", git=new, index=members_but(1), rejudged=["C1::refl_Equals=pass"])
        # and `gone` is refused for a function that is still there
        with self.assertRaisesRegex(SystemExit, "it is in reflection-declared at 0x7100000010: judge it"):
            fr.record(FAM, self.path, 0, "r", "", git=new, rejudged=["C1::refl_Equals=gone"])
        row = fr.record(FAM, self.path, 0, "r", "", git=new, index=members_but(1), rejudged=["C1::refl_Equals=gone"])
        self.assertEqual((row["verdict"], row["failed_functions"]), ("pass", ""))
        self.assertIn("1 gone (no longer generated after a release change: C1::refl_Equals)", row["notes"])

    def test_moved_to_another_sub_family_is_not_gone(self):
        # the coordinator's review of #1219's follow-up: a release change that moves a failed function into another
        # sub-family has not fixed it; only an address no generated function has any more is gone
        new = self.release_change()
        before = self.path.read_text(encoding="utf-8")
        for index, now in ((members_but(moved=(1,)), ""),
                           (members_but(moved=(1,), renamed={1: "C1::refl_Renamed"}), " as C1::refl_Renamed")):
            with self.assertRaisesRegex(SystemExit, r"cannot be found to re-judge or resolved.*tell the coordinator.*"
                                                    r"C1::refl_Equals \(0x7100000010\) is now in the sub-family "
                                                    rf"reflection-other{now}, not in reflection-declared: moved by the "
                                                    r"generator, not fixed, so it is not gone"):
                self.draw(git=new, state=self.old, index=index)
        self.assertEqual(self.path.read_text(encoding="utf-8"), before)   # nothing drawn
        # the same check stops record: drawn while C1 was gone, then moved into another sub-family before the record
        self.draw(git=new, state=self.old, index=members_but(1))
        with self.assertRaisesRegex(SystemExit, "is now in the sub-family reflection-other"):
            fr.record(FAM, self.path, 0, "r", "", git=new, index=members_but(moved=(1,)),
                      rejudged=["C1::refl_Equals=gone"])
        # another sub-family's own functions resolve nothing for this one: dropped from every sub-family, it is gone
        self.assertEqual(fr.resolve_rejudge(["C1::refl_Equals"], ["0x7100000010"], FAM, members_but(1)("2.1.0"),
                                            True)[0][0][1], "gone")

    def test_a_renamed_function_is_re_judged_by_its_address(self):
        new = self.release_change()
        renamed = members_but(renamed={1: "C1::refl_Renamed"})
        self.draw(git=new, state=self.old, index=renamed)
        self.assertEqual(self.entries, [("C1::refl_Equals", "renamed", "src/reflection/F1.cpp", address(1),
                                         "C1::refl_Renamed")])
        # a name that no longer matches resolves nothing: it is judged, under its recorded name
        with self.assertRaisesRegex(SystemExit, "as C1::refl_Renamed: judge it"):
            fr.record(FAM, self.path, 0, "r", "", git=new, index=renamed, rejudged=["C1::refl_Equals=gone"])
        row = fr.record(FAM, self.path, 0, "r", "", ["include/x.h"], git=new, index=renamed,
                        rejudged=["C1::refl_Equals=fail"])
        self.assertEqual((row["verdict"], row["failed_functions"], row["failed_addresses"]),
                         ("fail", "C1::refl_Equals", "0x7100000010"))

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

    def test_the_cause_column(self):
        def check(*rows, legacy=0, cause_from=1, git=None):
            with tempfile.TemporaryDirectory() as d:
                p = Path(d) / "family_reads.csv"
                p.write_text(HEADER + "\n" + "".join(r + "\n" for r in rows), encoding="utf-8")
                return fr.problems(p, git=git or FakeGit(), legacy=legacy, imports_from=0, cause_from=cause_from)
        release = fr.release_id("c0ffee000000", progress.release_paths({"family": FAM, "scope": "s"}), FakeGit())
        fail = f"{FAM},s,c0ffee000000,2026-12-02,20,fail,r,n,1,{fr.derive_seed(FAM, release, BASE, 0)},{BASE}"
        def row(cause, named="C1::refl_Equals", addresses=None):
            if addresses is None:   # one address for each name
                addresses = " | ".join(f"{address(i):#x}" for i, _ in enumerate(progress.list_items(
                    {"n": named}, "n")))
            return f"{fail},{cause},{named},,{addresses}"
        self.assertEqual(check(row("include/x.h | include/y.h")), [])
        # an address for each failed function, in lowercase hex, and only on a failed row
        self.assertIn("0 failed addresses for 1 failed functions", check(row("include/x.h", addresses=""))[0])
        self.assertIn("2 failed addresses for 1 failed functions", check(row("include/x.h", addresses="0x1 | 0x2"))[0])
        self.assertIn("failed address '0x7100AFB940' is not 0x and lowercase hex",
                      check(row("include/x.h", addresses="0x7100AFB940"))[0])
        self.assertIn("failed addresses on a pass row", check(
            f"{FAM},s,abc,2026-12-01,20,pass,r,n,0,1,,,,,0x10", legacy=1)[-1])
        # a failed drawn row from cause_from on names its cause and failed functions; before it, it may not
        self.assertIn("a failed read with no cause", check(row(""))[0])
        self.assertIn("a failed read with no failed functions", check(row("include/x.h", ""))[0])
        self.assertEqual(check(fail, cause_from=2), [])
        # only on a failed row, and never on a hand-written one (its commit is the release's, not the read's)
        self.assertIn("only a failed read names one", check(f"{FAM},s,abc,2026-12-01,20,pass,r,n,0,1,,include/x.h",
                                                            legacy=1)[-1])
        self.assertIn("on a hand-written row", check(f"{FAM},s,abc,2026-12-01,20,fail,r,n,1,1,,include/x.h",
                                                     legacy=1)[0])
        self.assertIn("failed functions on a pass row", check(
            f"{FAM},s,abc,2026-12-01,20,pass,r,n,0,1,,,C1::refl_Equals", legacy=1)[-1])
        # one failed function for each counted failure, at least, and no more than the re-judged failing besides
        self.assertIn("2 failed functions for 1 failed", check(row("include/x.h", "C1::refl_Equals | C2::x"))[0])
        self.assertIn("names C1::refl_Equals twice", check(row("include/x.h", "C1::refl_Equals | C1::refl_Equals"))[0])
        # each path canonical, allowed, a file tracked at the row's commit, not generated at it, named once
        self.assertIn("include/missing.h is not a file tracked at c0ffee000000", check(row("include/missing.h"))[0])
        for bad in ("C:/x.h", "include/../x.h", "./include/x.h", "include//x.h"):
            self.assertIn("not a canonical repository path", check(row(bad))[0], bad)
        for bad in ("data/family_reads.csv", "data/family_reads/a.csv", "docs/JOURNAL.md", "README.md"):
            self.assertIn("is not allowed", check(row(bad))[0], bad)
        self.assertIn("is named twice", check(row("include/x.h | include/x.h"))[0])
        self.assertIn("generated file", check(row("include/reflected/A.h"),
                                              git=FakeGit(generated=["include/reflected/A.h"]))[0])

    def test_the_tracked_file_s_first_cause(self):
        # the read of 2026-12-12 (#1217), the first failed read after the owner's decision, names its cause
        rows = progress.read_family_reads()
        self.assertGreaterEqual(len(rows), fr.CAUSE_FROM_ROW)
        r = rows[fr.CAUSE_FROM_ROW - 1]
        self.assertEqual((r["generator_commit"], r["verdict"], progress.cause_paths(r),
                          progress.list_items(r, "failed_functions"), r.get("rejudge") or "",
                          progress.list_items(r, "failed_addresses")),
                         ("9ef7876a39d0", "fail", ["include/base/DeferredSet.h"],
                          ["GUI::CCreditsButton::refl_GetClass"], "", ["0x7100afb940"]))
        self.assertTrue(all(not progress.cause_paths(r) and not r["failed_functions"]
                            for r in rows[:fr.CAUSE_FROM_ROW - 1]))


class AgainstTheBase(unittest.TestCase):
    """`check --base` on a real repository: a read recorded at the merge base keeps its verdict, counts, cause and
    failed functions; a pending draw keeps its re-judge list and may be recorded."""

    def test_a_recorded_read_cannot_be_edited_later(self):
        def git(cwd: Path, *args: str) -> str:
            return subprocess.run(["git", *args], cwd=cwd, check=True, capture_output=True, text=True).stdout.strip()
        with tempfile.TemporaryDirectory() as d:
            root = Path(d)
            (root / "data").mkdir()
            p = root / "data" / "family_reads.csv"
            rows = [f"{FAM},s,c1,2026-12-12,20,fail,r,n,1,11,b,include/x.h,C1::refl_Equals,",
                    f"{FAM},s,c2,2026-12-13,20,pending,,n,,12,b,,,C1::refl_Equals"]
            p.write_text(HEADER + "\n" + "\n".join(rows) + "\n", encoding="utf-8")
            git(root, "init", "-q")
            git(root, "add", "data/family_reads.csv")
            git(root, "-c", "user.name=t", "-c", "user.email=t@t", "commit", "-q", "-m", "base")
            base = git(root, "rev-parse", "HEAD")
            g = lambda *a: progress._git(*a, root=root)  # noqa: E731

            def against(*lines: str) -> list[str]:
                p.write_text(HEADER + "\n" + "\n".join(lines) + "\n", encoding="utf-8")
                return fr.base_problems(p, base, git=g)
            self.assertEqual(against(*rows), [])
            # the pending draw recorded, a new row appended: fine
            recorded = rows[1].replace("pending,,n,,", "pass,r,n,0,")
            self.assertEqual(against(rows[0], recorded, f"{FAM},s,c3,2026-12-14,20,pending,,n,,13,b,,,"), [])
            # a cause, a failed function, a count or a verdict edited later; a read dropped; a re-judge list emptied
            for edited, col in ((rows[0].replace("include/x.h", "include/y.h"), "cause"),
                                (rows[0].replace("C1::refl_Equals", "C2::refl_Hash"), "failed_functions"),
                                (rows[0].replace(",fail,r,n,1,", ",pass,r,n,0,"), "verdict")):
                got = against(edited, rows[1])
                self.assertTrue(got and all("changed against the base" in x for x in got), col)
                self.assertIn(f"its {col} changed", got[0])
            self.assertIn("no longer in the file", against(rows[1])[0])
            self.assertIn("its rejudge changed", against(rows[0], rows[1].replace("C1::refl_Equals", ""))[0])
            # a base without the new columns compares only what it has (this pull request's own backfill)
            old_header = ",".join(c for c in progress.FAMILY_COLUMNS
                                  if c not in ("cause", "failed_functions", "rejudge", "failed_addresses"))
            p.write_text(old_header + f"\n{FAM},s,c1,2026-12-12,20,fail,r,n,1,11,b\n", encoding="utf-8")
            git(root, "-c", "user.name=t", "-c", "user.email=t@t", "commit", "-q", "-am", "old")
            base = git(root, "rev-parse", "HEAD")
            self.assertEqual(against(rows[0]), [])


class SideFilesAgainstTheBase(unittest.TestCase):
    """`check --base` on a real repository: a side file of text hashes at the merge base is kept as it is."""

    def test_a_side_file_cannot_be_edited_or_dropped_later(self):
        def git(cwd: Path, *args: str) -> str:
            return subprocess.run(["git", *args], cwd=cwd, check=True, capture_output=True, text=True).stdout.strip()
        with tempfile.TemporaryDirectory() as d:
            root = Path(d)
            (root / "data" / "family_reads").mkdir(parents=True)
            p = root / "data" / "family_reads.csv"
            p.write_text(HEADER + "\n", encoding="utf-8")
            side = root / "data" / "family_reads" / f"{FAM}-12.csv"
            text = (",".join(fr.read_hash.COLUMNS) + "\nC0::refl_Equals,0x7100000000,src/reflection/F0.cpp,"
                    + "a" * 64 + ",\n")
            side.write_text(text, encoding="utf-8")
            git(root, "init", "-q")
            git(root, "add", "data")
            git(root, "-c", "user.name=t", "-c", "user.email=t@t", "commit", "-q", "-m", "base")
            base = git(root, "rev-parse", "HEAD")
            g = lambda *a: progress._git(*a, root=root)  # noqa: E731
            self.assertEqual(fr.base_problems(p, base, git=g), [])
            side.write_text(text.replace("a" * 64, "b" * 64), encoding="utf-8")
            self.assertEqual(fr.base_problems(p, base, git=g),
                             [f"data/family_reads/{FAM}-12.csv: a side file of text hashes changed since the commit "
                              f"that first added it ({base[:12]}); draw writes it once",
                              f"data/family_reads/{FAM}-12.csv: a side file of text hashes changed against the base; "
                              "draw writes it once"])
            # added on the branch (after the base) and edited in a later commit of it: caught before the merge
            new = side.with_name(f"{FAM}-13.csv")
            new.write_text(text, encoding="utf-8")
            side.write_text(text, encoding="utf-8")
            git(root, "add", "data")
            git(root, "-c", "user.name=t", "-c", "user.email=t@t", "commit", "-q", "-m", "draw")
            added = git(root, "rev-parse", "HEAD")
            new.write_text(text.replace("a" * 64, "c" * 64), encoding="utf-8")
            git(root, "-c", "user.name=t", "-c", "user.email=t@t", "commit", "-q", "-am", "forged")
            self.assertEqual(fr.base_problems(p, base, git=g),
                             [f"data/family_reads/{FAM}-13.csv: a side file of text hashes changed since the commit "
                              f"that first added it ({added[:12]}); draw writes it once"])
            new.write_text(text, encoding="utf-8")
            git(root, "-c", "user.name=t", "-c", "user.email=t@t", "commit", "-q", "-am", "back")
            forged = text.replace("a" * 64, "d" * 64)
            want = [f"data/family_reads/{FAM}-13.csv: a side file of text hashes changed since the commit that first "
                    f"added it ({added[:12]}); draw writes it once"]
            # deleted and added again, edited: held to its first version, not to the later add
            new.unlink()
            git(root, "-c", "user.name=t", "-c", "user.email=t@t", "commit", "-q", "-am", "drop")
            new.write_text(forged, encoding="utf-8")
            git(root, "add", "data")
            git(root, "-c", "user.name=t", "-c", "user.email=t@t", "commit", "-q", "-m", "again")
            self.assertEqual(fr.base_problems(p, base, git=g), want)
            # moved away and back, edited on the way
            new.write_text(text, encoding="utf-8")
            git(root, "-c", "user.name=t", "-c", "user.email=t@t", "commit", "-q", "-am", "restore")
            away = new.with_name(f"{FAM}-14.csv")
            git(root, "mv", str(new), str(away))
            away.write_text(forged, encoding="utf-8")
            git(root, "-c", "user.name=t", "-c", "user.email=t@t", "commit", "-q", "-am", "away")
            git(root, "mv", str(away), str(new))
            git(root, "-c", "user.name=t", "-c", "user.email=t@t", "commit", "-q", "-am", "back again")
            self.assertEqual(fr.base_problems(p, base, git=g), want)
            new.write_text(text, encoding="utf-8")   # its first version again: fine, though not committed
            side.unlink()
            self.assertEqual(fr.base_problems(p, base, git=g),
                             [f"data/family_reads/{FAM}-12.csv: a side file of text hashes at the base is gone"])
            side.write_text(text.replace("\n", "\r\n"), encoding="utf-8")   # line ends alone: the same file
            self.assertEqual(fr.base_problems(p, base, git=g), [])


class CauseByContent(unittest.TestCase):
    """progress.cause_changed on a real repository: a cause file changed clears the read, the same file changed and
    taken back again does not (by content, not by commits)."""

    def test_a_change_taken_back_clears_nothing(self):
        def git(cwd: Path, *args: str) -> str:
            return subprocess.run(["git", *args], cwd=cwd, check=True, capture_output=True, text=True).stdout.strip()
        with tempfile.TemporaryDirectory() as d:
            root = Path(d)
            git(root, "init", "-q")
            (root / "include").mkdir()
            commits = []
            for text in ("owner is void*", "owner is DeferredSet*", "owner is void*"):
                (root / "include" / "x.h").write_text(text, encoding="utf-8")
                (root / "include" / "y.h").write_text("unrelated " + str(len(commits)), encoding="utf-8")
                (root / ".gitattributes").write_text("include/y.h linguist-generated=true\n" if commits else "",
                                                     encoding="utf-8")
                git(root, "add", "include/x.h", "include/y.h", ".gitattributes")
                git(root, "-c", "user.name=t", "-c", "user.email=t@t", "commit", "-q", "-m", str(len(commits)))
                commits.append(git(root, "rev-parse", "HEAD"))
            g = lambda *a: progress._git(*a, root=root)  # noqa: E731
            row = {"family": FAM, "verdict": "fail", "generator_commit": commits[0][:12], "cause": "include/x.h"}
            self.assertEqual(progress.cause_changed(row, git=g, target=commits[1]), ["include/x.h"])
            self.assertEqual(progress.cause_changed(row, git=g, target=commits[2]), [])   # taken back
            self.assertEqual(progress.cause_changed(row, git=g), [])                       # HEAD is commits[2]
            # no cause, or a pass: nothing to clear; a cause is a literal path, never a pattern
            self.assertEqual(progress.cause_changed({**row, "cause": ""}, git=g, target=commits[1]), [])
            self.assertEqual(progress.cause_changed({**row, "verdict": "pass"}, git=g, target=commits[1]), [])
            self.assertEqual(progress.cause_changed({**row, "cause": "include/*.h"}, git=g, target=commits[1]), [])
            # the cause is checked on the real repository too: tracked at the row's commit, not a directory, and
            # generated or not by the .gitattributes of the row's commit, not the working tree's
            self.assertEqual(fr.cause_problems(["include/x.h"], commits[0][:12], g), [])
            self.assertIn("not a file tracked", fr.cause_problems(["include/z.h"], commits[0][:12], g)[0])
            self.assertEqual(fr.cause_problems(["include/y.h"], commits[0][:12], g), [])
            self.assertIn("generated file", fr.cause_problems(["include/y.h"], commits[1][:12], g)[0])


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
