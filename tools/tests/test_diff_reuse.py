"""Which objects tools/check.py diffs again when one input changes, and which reuse their cached diff (friction audit
package 11: A35, B44, B45).

An object's cached diff is kept with diff_inputs (what every diff reads whole) and with each name it looked up in
data/functions/ and what it found (check.NameLookups). One input changes at a time:

- a name one object looked up (its own function's, a callee's, a global's that no row carries yet): that object is
  diffed again, and no other; a name no object looked up: none is;
- what every diff reads whole (diff_inputs; tools/tests/test_diff_cache_key.py shows each file and tool changes it):
  every object;
- what a verdict reads besides the diffs (a status in data/functions/, data/reloc_ceiling.csv, data/equivalence.csv):
  no object, and the verdict follows the change all the same (check.run, its cache warm);
- a label in the object's own generated source, which no digest of diff_inputs holds: that object.

Also: the last DIFF_SLOTS diffs of an object are kept, in the order of use, so going back to earlier inputs reuses a
diff (and makes it the newest, which tools/progress.py reads); run() hands load_diffing's result to diff_all as it is
(the code in between is outside the key); a worker of the pool takes the run's key or refuses; the pool is no larger
than Windows allows; the pool's diffs are the same as this process's (needs the project compiler); a pool whose
workers loaded other inputs leaves the work to this process; a verdict that starts while the diffs are made, or a module
imported since the key with other bytes, stops the run before another diff is kept.

Hand-made objects and a made-up original; no game data.
"""

import argparse
import contextlib
import io
import os
import shutil
import struct
import subprocess
import tempfile
import unittest
from pathlib import Path
from unittest import mock

from tools.tests import _path  # noqa: F401
import buildcfg
import fetch_toolchains
from dread import check_orphans, inline_statics, loaded_code, reloc_ceiling, special_copies

try:
    import asmdiff
    import check
except ImportError:  # pyelftools missing
    asmdiff = check = None

CALLER, CALLEE, OTHER, MINOR, ELSEWHERE = 0x7100000100, 0x7100000200, 0x7100000300, 0x7100000400, 0x7100000900
RET, NOP, MOVZ = 0xD65F03C0, 0xD503201F, 0xD2800000
ELSEWHERE_ROW = f"{ELSEWHERE:#x}"
# Names no table of data/ carries (data/global_names.csv, data/vtable_addresses.csv), so only the made-up rows resolve
CALLER_SYM, CALLEE_SYM, MISSING_SYM = "_ZN4test15DiffReuseCallerEv", "_ZN4test15DiffReuseCalleeEv", \
    "_ZN4test16DiffReuseMissingEv"
OTHER_SYM, MINOR_SYM = "_ZN4test14DiffReuseOtherEv", "_ZN4test14DiffReuseMinorEv"
FULL = {CALLER_SYM: "test::DiffReuseCaller()", CALLEE_SYM: "test::DiffReuseCallee()",
        MISSING_SYM: "test::DiffReuseMissing()", OTHER_SYM: "test::DiffReuseOther()",
        MINOR_SYM: "test::DiffReuseMinor()"}


def bl(pc: int, target: int) -> int:
    return 0x94000000 | ((target - pc) // 4) & 0x3FFFFFF


class Original:
    """CALLER: `bl CALLEE; bl ELSEWHERE; ret`; CALLEE, OTHER: `ret`; MINOR: `nop; ret`."""

    def __init__(self):
        self.code = {CALLER: struct.pack("<3I", bl(CALLER, CALLEE), bl(CALLER + 4, ELSEWHERE), RET),
                     CALLEE: struct.pack("<I", RET), OTHER: struct.pack("<I", RET),
                     MINOR: struct.pack("<2I", NOP, RET), ELSEWHERE: struct.pack("<I", RET)}
        self.sizes = {a: len(c) for a, c in self.code.items()}

    def function(self, address: int) -> bytes:
        return self.code[address]

    def plt_import(self, address: int):
        return None

    def region(self, address: int):
        return None


class NoLabels:
    def lookup(self, symbol, demangled, source):
        return None, "no declaration names its address"

    def digest(self) -> str:
        return "no labels"

    def take_outside(self) -> dict:
        return {}

    def holds(self, taken: dict) -> bool:
        return True


def objects() -> dict[str, list]:
    """caller.o: test::DiffReuseCaller, which calls test::DiffReuseCallee (a name data/functions/ gives CALLEE) and
    test::DiffReuseMissing (a name no row carries; at ELSEWHERE in the original); other.o: test::DiffReuseOther, which
    refers to nothing, and test::DiffReuseMinor, which differs from the original's (NON_MATCHING(minor) in its
    source)."""
    call = asmdiff.CALL26
    return {
        "caller.o": [asmdiff.ObjFunction(CALLER_SYM, struct.pack("<3I", 0x94000000, 0x94000000, RET),
                                         {0: asmdiff.ObjReloc(call, CALLEE_SYM, 0, bind="undefined"),
                                          4: asmdiff.ObjReloc(call, MISSING_SYM, 0, bind="undefined")})],
        "other.o": [asmdiff.ObjFunction(OTHER_SYM, struct.pack("<I", RET), {}),
                    asmdiff.ObjFunction(MINOR_SYM, struct.pack("<2I", MOVZ, RET), {})],
    }


def rows(**names) -> dict[str, dict]:
    """data/functions/ as check.load_csv gives it: CALLER, CALLEE, OTHER and MINOR under their test names, or the
    names given (address -> name), with their statuses."""
    out = {f"{CALLER:#x}": ("test::DiffReuseCaller", "O"), f"{CALLEE:#x}": ("test::DiffReuseCallee", "U"),
           f"{OTHER:#x}": ("test::DiffReuseOther", "O"), f"{MINOR:#x}": ("test::DiffReuseMinor", "m"),
           "0x7100000800": ("test::DiffReuseUnrelated", "U")}
    for address, name in names.items():
        out[address] = (name, out.get(address, (None, "U"))[1])
    return {a: {"address": a, "name": n, "status": s, "size": "4"} for a, (n, s) in out.items()}


@unittest.skipIf(check is None, "pyelftools not installed")
class Fixture(unittest.TestCase):
    """A cache folder with two made-up objects, read through a patched asmdiff.read_object and demangled from FULL;
    no labels and no recorded special copies."""

    def setUp(self):
        self.tmp = Path(tempfile.mkdtemp())
        self.addCleanup(shutil.rmtree, self.tmp, True)
        self.cache = self.tmp / "cache" / "2.1.0" / "test"
        self.cache.mkdir(parents=True)
        self.src = self.tmp / "src" / "test"
        self.src.mkdir(parents=True)
        self.pairs = []
        for name, text in (("caller", ""), ("other", "// NON_MATCHING(minor): a made-up difference\n"
                                                     "void DiffReuseMinor() {}\n")):
            (self.src / f"{name}.cpp").write_text(text, encoding="utf-8")
            (self.cache / f"{name}.o").write_bytes(name.encode())   # its digest stands for its bytes
            self.pairs.append((self.src / f"{name}.cpp", self.cache / f"{name}.o"))
        self.diffed: list[str] = []
        made = objects()

        def read_object(path, statics=None):
            self.diffed.append(Path(path).name)
            return made[Path(path).name]
        for p in (mock.patch.object(check.asmdiff, "read_object", read_object),
                  mock.patch.object(check, "demangle", lambda names, strip=True: {n: FULL.get(n, n) for n in names}),
                  mock.patch.object(check, "labels", lambda: NoLabels()),
                  mock.patch.object(special_copies, "rows", lambda: {})):
            p.start()
            self.addCleanup(p.stop)
        self.original = Original()

    def diff(self, table: dict[str, dict] | None = None, inputs: str = "inputs", cache: bool = True) -> dict:
        """One run's diff of both objects; self.diffed says which were diffed (not reused)."""
        self.diffed = []
        diffing = check.Diffing(self.original, check.csv_by_name(table or rows()), False, inputs)
        out, _ = check.diff_all(self.pairs, diffing, cache)
        return {src.stem: entries for src, entries in out.items()}


class Names(Fixture):
    """The names part of an object's key is the names its own diff looked up."""

    def test_what_each_object_looked_up(self):
        self.diff()
        caller = check.read_slot(check.diff_path(self.pairs[0][1]))
        other = check.read_slot(check.diff_path(self.pairs[1][1]))
        self.assertEqual(caller["names"]["test::DiffReuseCaller"], [CALLER])
        self.assertEqual(caller["names"]["test::DiffReuseCallee"], [CALLEE])
        self.assertIsNone(caller["names"]["test::DiffReuseMissing"])   # a lookup that found nothing is kept too
        self.assertNotIn("test::DiffReuseCaller", other["names"])
        self.assertNotIn("test::DiffReuseUnrelated", caller["names"] | other["names"])

    def test_a_callee_renamed_rediffs_its_caller_only(self):
        first = self.diff()
        entry = next(e for e in first["caller"] if e["address"] == CALLER)
        self.assertTrue(entry["matching"])
        self.assertEqual(entry["checked"].get("call26"), 1)
        again = self.diff(rows(**{f"{CALLEE:#x}": "test::DiffReuseCallee2"}))
        self.assertEqual(self.diffed, ["caller.o"])
        entry = next(e for e in again["caller"] if e["address"] == CALLER)
        self.assertIsNone(entry["checked"].get("call26"))   # the callee's old name finds nothing now
        self.assertEqual(again["other"], first["other"])

    def test_a_rename_no_object_looked_up_rediffs_nothing(self):
        first = self.diff()
        again = self.diff(rows(**{"0x7100000800": "test::DiffReuseRenamed"}))
        self.assertEqual(self.diffed, [])
        self.assertEqual(again, first)

    def test_its_own_function_renamed_rediffs_the_object(self):
        self.diff()
        again = self.diff(rows(**{f"{OTHER:#x}": "test::DiffReuseOther2"}))
        self.assertEqual(self.diffed, ["other.o"])
        self.assertNotIn(OTHER, [e["address"] for e in again["other"]])   # it maps to no address now

    def test_a_name_that_found_nothing_given_a_row_rediffs_the_object(self):
        first = self.diff()
        entry = next(e for e in first["caller"] if e["address"] == CALLER)
        self.assertEqual(entry["unchecked"], {"unresolved": 1})
        again = self.diff(rows(**{ELSEWHERE_ROW: "test::DiffReuseMissing"}))   # the callee that had no row
        self.assertEqual(self.diffed, ["caller.o"])
        entry = next(e for e in again["caller"] if e["address"] == CALLER)
        self.assertEqual((entry["checked"].get("call26"), entry["unchecked"]), (2, {}))

    def test_a_second_row_with_a_looked_up_name_rediffs_the_object(self):
        # a name unique until now resolves no more (resolver: unique names only)
        self.diff()
        self.diff(rows(**{"0x7100000800": "test::DiffReuseCallee"}))
        self.assertEqual(self.diffed, ["caller.o"])

    def test_the_lookups_refuse_reading_the_whole_table(self):
        names = check.NameLookups({"a": [1], "b": [2, 3]})
        self.assertEqual(names.get("a"), [1])
        self.assertEqual(names.get("zz", []), [])
        self.assertIn("b", names)
        self.assertEqual(names["b"], [2, 3])
        with self.assertRaises(KeyError):
            names["c"]
        self.assertEqual(names.seen, {"a": [1], "zz": None, "b": [2, 3], "c": None})
        for whole in (lambda: list(names), lambda: len(names), lambda: bool(names), names.keys, names.items,
                      names.values):
            with self.assertRaises(TypeError):
                whole()

    def test_lookups_hold(self):
        seen = {"a": [1], "gone": None}
        self.assertTrue(check.lookups_hold(seen, {"a": [1], "b": [9]}))
        self.assertFalse(check.lookups_hold(seen, {"a": [1, 2]}))
        self.assertFalse(check.lookups_hold(seen, {"a": [1], "gone": [5]}))
        self.assertFalse(check.lookups_hold(seen, {}))


class GlobalInputs(Fixture):
    def test_other_inputs_rediff_every_object(self):
        self.diff()
        self.diff(inputs="other inputs")
        self.assertEqual(sorted(self.diffed), ["caller.o", "other.o"])

    def test_other_bytes_rediff_that_object(self):
        self.diff()
        self.pairs[1][1].write_bytes(b"other, rebuilt")
        self.diff()
        self.assertEqual(self.diffed, ["other.o"])

    def test_no_cache_rediffs_and_drops_the_older_diffs(self):
        self.diff(inputs="a")
        self.diff(inputs="b")
        obj = self.pairs[0][1]
        self.assertTrue(check.slot_paths(obj)[1].is_file())
        self.diff(inputs="b", cache=False)
        self.assertEqual(sorted(self.diffed), ["caller.o", "other.o"])
        self.assertEqual([p.is_file() for p in check.slot_paths(obj)], [True] + [False] * (check.DIFF_SLOTS - 1))


class Slots(Fixture):
    def slots(self) -> list[str | None]:
        """The inputs of caller.o's cached diffs, newest first."""
        return [(s or {}).get("inputs") for s in map(check.read_slot, check.slot_paths(self.pairs[0][1]))]

    def test_going_back_reuses_an_older_diff_and_makes_it_the_newest(self):
        self.assertEqual(check.DIFF_SLOTS, 3)
        a = self.diff(inputs="a")
        self.diff(inputs="b")
        self.assertEqual(self.slots(), ["b", "a", None])
        again = self.diff(inputs="a")
        self.assertEqual(self.diffed, [])
        self.assertEqual(again, a)
        self.assertEqual(self.slots(), ["a", "b", None])   # <obj>.diff.json is the diff this run used
        self.diff(inputs="c")
        self.diff(inputs="d")
        self.assertEqual(self.slots(), ["d", "c", "a"])     # b, the least recent, is gone
        self.diff(inputs="b")
        self.assertEqual(sorted(self.diffed), ["caller.o", "other.o"])
        self.assertEqual(self.slots(), ["b", "d", "c"])
        self.diff(inputs="c")                               # the oldest, taken back: the newer two move back a slot
        self.assertEqual(self.diffed, [])
        self.assertEqual(self.slots(), ["c", "b", "d"])     # in the order of use (review of #1278: b was last)
        self.diff(inputs="a")                               # so d, the least recent, is the one dropped
        self.assertEqual(self.slots(), ["a", "c", "b"])
        self.diff(inputs="b")
        self.assertEqual(self.diffed, [])
        self.assertEqual(self.slots(), ["b", "a", "c"])
        self.assertFalse(check.swap_path(self.pairs[0][1]).exists())

    def test_an_older_check_py_file_is_not_a_slot(self):
        obj = self.pairs[0][1]
        check.diff_path(obj).write_text('{"object": "x", "inputs": "inputs", "entries": []}', encoding="utf-8")
        self.diff()
        self.assertIn("caller.o", self.diffed)
        check.slot_paths(obj)[1].write_text("{cut short", encoding="utf-8")
        self.assertIsNone(check.read_slot(check.slot_paths(obj)[1]))

    def test_the_older_diffs_are_pruned_with_their_object(self):
        suffixes = {p.name[len("caller"):] for p in check.slot_paths(self.pairs[0][1])}
        suffixes.add(check.swap_path(self.pairs[0][1]).name[len("caller"):])
        self.assertLessEqual(suffixes, set(check_orphans.SIBLINGS))
        self.assertEqual(check_orphans.DIFF, check.diff_path(self.pairs[0][1]).name[len("caller"):])
        self.assertEqual(set(check_orphans.OLDER_DIFFS), suffixes - {check_orphans.DIFF})


class RunFixture(Fixture):
    """check.run over the two made-up objects, the compiler and the slow loads left out."""

    def setUp(self):
        super().setUp()
        self.table, self.ceiling, self.equivalence = rows(), {}, {}
        for p in (mock.patch.object(check, "ROOT", self.tmp),
                  mock.patch.dict(os.environ, {check.CACHE_ENV: str(self.tmp / "cache")}),
                  mock.patch.object(check, "load_csv", lambda: (self.table, {"main_00.csv": list(self.table.values())})),
                  mock.patch.object(check, "sources", lambda: [src for src, _ in self.pairs]),
                  mock.patch.object(check, "compile_all", lambda version, srcs, jobs, cache:
                                    ([obj for _, obj in self.pairs], 0)),
                  mock.patch.object(check.asmdiff, "Original", lambda version: self.original),
                  mock.patch.object(check, "preload", lambda original: None),
                  mock.patch.object(check, "diff_inputs", lambda version, table, no_reloc: "inputs"),
                  mock.patch.object(check, "write_tag_index", lambda *a, **k: None),
                  mock.patch.object(check, "wrong_references", lambda *a, **k: []),
                  mock.patch.object(check, "prune_orphans", lambda version: 0),
                  mock.patch.object(inline_statics, "read", lambda: {}),
                  mock.patch.object(inline_statics, "named_addresses", lambda *a, **k: set()),
                  mock.patch.object(reloc_ceiling, "read_rows", lambda: self.ceiling),
                  mock.patch.object(reloc_ceiling, "read_classes", lambda: {}),
                  mock.patch.object(check.equiv_test, "read_table", lambda: self.equivalence)):
            p.start()
            self.addCleanup(p.stop)

    def run_check(self) -> tuple[int, str]:
        args = argparse.Namespace(version="2.1.0", update=False, jobs=1, all=False, no_reloc=False,
                                  compile_only=False, no_cache=False, wait=0, raise_reloc_ceiling=None,
                                  reloc_class=None, raise_why=None, raised_by=None, own_table_compared=None)
        self.diffed = []
        out = io.StringIO()
        with contextlib.redirect_stdout(out):
            code = check.run(args)
        return code, out.getvalue()


class VerdictInputs(RunFixture):
    """check.run with every diff cached: a status in data/functions/, a row of data/reloc_ceiling.csv and a row of
    data/equivalence.csv each change the verdict, and no object is diffed again."""

    def test_a_status_in_data_functions(self):
        code, text = self.run_check()
        self.assertEqual(sorted(self.diffed), ["caller.o", "other.o"])
        self.assertNotIn("REGRESSION", text)
        self.table[f"{MINOR:#x}"]["status"] = "O"   # the function was matched, says the list
        code2, text2 = self.run_check()
        self.assertEqual(self.diffed, [])
        self.assertIn("REGRESSION", text2)
        self.assertEqual(code2, 1)

    def test_a_row_of_the_reloc_ceiling(self):
        code, text = self.run_check()   # caller's call to test::DiffReuseMissing is unchecked, above no row
        self.assertIn(f"UNCHECKED  {CALLER:#x}", text)
        self.assertEqual(code, 1)
        self.ceiling[(f"{CALLER:#x}", "unresolved")] = (1, "")
        code2, text2 = self.run_check()
        self.assertEqual(self.diffed, [])
        self.assertNotIn("UNCHECKED  ", text2)
        self.assertEqual(code2, 0, text2)

    def test_a_row_of_data_equivalence(self):
        self.ceiling[(f"{CALLER:#x}", "unresolved")] = (1, "")
        code, text = self.run_check()
        self.assertIn(f"EQUIV-UNJUDGED  {MINOR:#x}", text)
        self.assertEqual(code, 0, text)
        self.equivalence[MINOR] = {"verdict": "pass"}   # a retired verdict: fails the run
        code2, text2 = self.run_check()
        self.assertEqual(self.diffed, [])
        self.assertNotIn("EQUIV-UNJUDGED", text2)
        self.assertIn(f"EQUIV  {MINOR:#x}", text2)
        self.assertEqual(code2, 1)


class RunPlumbing(RunFixture):
    """run() passes load_diffing's result on to diff_all as it is (review of #1278: an edit of what reached diff_chunk
    let a later run reuse the edited code's diffs). The key holds what run() does before diff_all since (check.SPLIT:
    tools/tests/test_diff_cache_key.py), so an edit there re-diffs; this holds the hand-over itself."""

    def test_run_hands_load_diffing_s_result_to_diff_all_as_it_is(self):
        made, given = [], []
        real_load, real_all = check.load_diffing, check.diff_all

        def load_diffing(version, table, no_reloc):
            made.append(real_load(version, table, no_reloc))
            return made[-1]

        def diff_all(pairs, diffing, *args, **kwargs):
            given.append(diffing)
            return real_all(pairs, diffing, *args, **kwargs)
        with mock.patch.object(check, "load_diffing", load_diffing), mock.patch.object(check, "diff_all", diff_all):
            self.run_check()
        self.assertEqual(len(made), 1)
        self.assertEqual(len(given), 1)
        self.assertIs(given[0], made[0])
        self.assertIs(made[0].original, self.original)
        self.assertEqual((made[0].no_reloc, made[0].inputs), (False, "inputs"))

    def test_code_the_key_leaves_out_that_starts_before_the_diffs_are_kept_stops_the_run(self):
        # Review of #1278 (finding 2): a verdict reached by no name (a registry a decorator fills, a frame's globals, a
        # string) on the way to a diff; the key leaves its body out, so its edit would change the diff and not the key.
        # The run stops before the diff is kept, whatever reached it.
        made = objects()

        def read_object(path, statics=None):
            check.stale_notes   # (no call: a name is not a start)
            if Path(path).name == "other.o":
                getattr(check, "summary" + "_counts")({}, {})   # (reached by a string)
            return made[Path(path).name]
        with mock.patch.object(check.asmdiff, "read_object", read_object):
            with self.assertRaises(loaded_code.LeftOutRan):
                self.run_check()
        self.assertIsNone(check.read_slot(check.diff_path(self.pairs[1][1])))   # other's: not kept
        self.assertIsNone(check.read_slot(check.diff_path(self.pairs[0][1])))   # (nor caller's, of the same chunk)
        self.assertEqual(self.run_check()[0], 1)   # (as before, with the verdict not reached by the diff)
        self.assertEqual(sorted(self.diffed), ["caller.o", "other.o"])

    def test_code_imported_since_the_key_with_other_bytes_keeps_no_more_diffs(self):
        # Review of #1278 (finding 1): the key is of the code imported (dread/loaded_code); a module a diff imports at
        # its first call, read by the key from its file and imported after a change of it, is other code: the run
        # stops, its diffs since not kept, and says to run it again (main).
        calls = []

        def verify():
            calls.append(1)
            if len(calls) > 2:   # (load_diffing's call, caller's store; then other's)
                raise loaded_code.Changed("this process imported x.py with other bytes than its key read")
        with mock.patch.object(loaded_code, "verify", verify):
            with self.assertRaises(check.CodeChanged):
                self.run_check()
        self.assertIsNotNone(check.read_slot(check.diff_path(self.pairs[0][1])))
        self.assertIsNone(check.read_slot(check.diff_path(self.pairs[1][1])))
        out = io.StringIO()
        with mock.patch.object(check, "run", side_effect=check.CodeChanged("x.py changed")), \
                mock.patch.object(check.runlock, "contain_children", lambda: None), \
                mock.patch("sys.argv", ["check.py", "--version", "2.1.0"]), contextlib.redirect_stdout(out):
            self.assertEqual(check.main(), 1)
        self.assertIn("run it again", out.getvalue())

    def test_a_handoff_file_a_killed_run_left_is_deleted(self):
        folder = check.cache_dir("2.1.0")
        stale = folder / check.HANDOFF.replace("*", "99999")
        stale.write_bytes(b"left by a killed run")
        other = folder / "diff-handoff-notes.txt"   # (not a handoff file)
        other.write_text("kept", encoding="utf-8")
        self.run_check()
        self.assertFalse(stale.exists())
        self.assertTrue(other.exists())


class GeneratedLabels(Fixture):
    """A generated source's declarations are not in the labels' digest (asm_labels.Labels.digest scans the
    hand-written files), so the diff of an object whose lookups read its own generated source keeps that source's
    labels, and a change to them re-diffs that object (review of #1278: the cached diff had outlived the label)."""

    CTOR = "_ZN4test16DiffReuseLabeledC2Ev"
    ELSE = MINOR + 0x100   # a function of the original the label may name instead, which the object does not match

    def setUp(self):
        super().setUp()
        self.root = self.tmp.resolve()
        gen = self.root / "src" / "reflection" / "test"
        gen.mkdir(parents=True)
        self.source = gen / "labeled.cpp"
        self.label(CALLEE)
        (self.cache / "labeled.o").write_bytes(b"labeled")
        self.pairs = [(self.source, self.cache / "labeled.o"), self.pairs[1]]
        made = objects()
        made["labeled.o"] = [asmdiff.ObjFunction(self.CTOR, struct.pack("<I", RET), {})]

        def read_object(path, statics=None):
            self.diffed.append(Path(path).name)
            return made[Path(path).name]
        full = {**FULL, self.CTOR: "test::DiffReuseLabeled::DiffReuseLabeled()"}
        for p in (mock.patch.object(check, "ROOT", self.root),
                  mock.patch.object(check.asmdiff, "read_object", read_object),
                  mock.patch.object(check, "demangle", lambda names, strip=True: {n: full.get(n, n) for n in names}),
                  mock.patch.object(check, "labels", lambda: self.labels)):
            p.start()
            self.addCleanup(p.stop)
        self.original.code[self.ELSE] = struct.pack("<I", NOP)
        self.original.sizes[self.ELSE] = 4

    def diff(self, *args, **kwargs) -> dict:
        self.labels = check.asm_labels.Labels(self.root, files=[])   # each run reads the declarations afresh
        return super().diff(*args, **kwargs)

    def label(self, address: int) -> None:
        self.source.write_text("struct DiffReuseLabeled {\n"
                               f"    DiffReuseLabeled();  // fn_{address:x}\n"
                               "};\n", encoding="utf-8")

    def entry(self, out: dict) -> dict:
        return next(e for e in out["labeled"] if e["symbol"] == self.CTOR)

    def test_a_changed_label_in_its_generated_source_rediffs_the_object(self):
        first = self.diff()
        self.assertEqual((self.entry(first)["address"], self.entry(first)["matching"]), (CALLEE, True))
        slot = check.read_slot(check.diff_path(self.pairs[0][1]))
        self.assertEqual(list(slot["labels"]), ["src/reflection/test/labeled.cpp"])
        self.assertEqual(check.read_slot(check.diff_path(self.pairs[1][1]))["labels"], {})
        self.diff()
        self.assertEqual(self.diffed, [])
        self.label(self.ELSE)      # the label names another function; the object's bytes are the same
        again = self.diff()
        self.assertEqual(self.diffed, ["labeled.o"])
        self.assertEqual((self.entry(again)["address"], self.entry(again)["matching"]), (self.ELSE, False))
        self.diff()
        self.assertEqual(self.diffed, [])


class SetupInAWorker(Fixture):
    """DiffSetup.prepare, as a worker of the pool runs it (here in this process): it loads what the run loaded
    (load_diffing) and is taken only when that gives the run's key and names."""

    def setup_for(self, inputs: str, names: str) -> "check.DiffSetup":
        handoff = self.tmp / "handoff.pickle"
        import pickle
        handoff.write_bytes(pickle.dumps(NoLabels()))
        return check.DiffSetup("2.1.0", False, inputs, names, str(handoff))

    def prepare(self, setup) -> object:
        table = rows()
        with mock.patch.object(check, "load_csv", lambda: (table, {})), \
                mock.patch.object(check.asmdiff, "Original", lambda version: self.original), \
                mock.patch.object(check, "preload", lambda original: None), \
                mock.patch.object(check, "diff_inputs", lambda version, t, no_reloc: f"inputs {version} {no_reloc}"), \
                mock.patch.object(check, "_labels", None), mock.patch.object(check, "_pool_state", None):
            check._pool_init(setup)
            return check._pool_state

    def test_the_run_s_key_is_taken(self):
        names = check.names_digest(rows())
        state = self.prepare(self.setup_for("inputs 2.1.0 False", names))
        self.assertIsInstance(state, check.Diffing)
        self.assertEqual((state.original, state.by_name, state.no_reloc, state.inputs),
                         (self.original, check.csv_by_name(rows()), False, "inputs 2.1.0 False"))

    def test_another_key_or_other_names_are_refused(self):
        names = check.names_digest(rows())
        self.assertIsInstance(self.prepare(self.setup_for("inputs 2.1.0 True", names)), check.InputsChanged)
        self.assertIsInstance(self.prepare(self.setup_for("inputs 2.1.0 False", "other names")), check.InputsChanged)


FIXTURE = """
extern "C" int fn_7100000{n}00(int x) {{ return x * {n} + 1; }}
extern "C" int fn_7100000{n}40(int x) {{ return x ^ {n}; }}
"""


class FakeOriginal:
    def __init__(self, code: dict[int, bytes]):
        self.code = code
        self.sizes = {a: len(c) for a, c in code.items()}

    def function(self, address: int) -> bytes:
        return self.code[address]


class FixedSetup:
    """A DiffSetup for the pool test (picklable): its workers diff against `code` with `by_name`, or, with `fail`,
    refuse as a worker does whose inputs are not the run's."""

    def __init__(self, code: dict[int, bytes], by_name: dict, inputs: str, fail: bool = False):
        self.code, self.by_name, self.inputs, self.fail, self.handoff = code, by_name, inputs, fail, None

    def prepare(self):
        if self.fail:
            raise check.InputsChanged("a file changed")
        return check.Diffing(FakeOriginal(self.code), self.by_name, True, self.inputs)


class PoolSize(Fixture):
    """At most one process per processor, and on Windows at most the 61 ProcessPoolExecutor takes there (review of
    #1278: -j 64 on a 64-processor Windows runner had stopped check.py before any diff)."""

    def test_pool_size(self):
        setup = FixedSetup({}, {}, "inputs")
        with mock.patch.object(check.os, "cpu_count", lambda: 64):
            with mock.patch.object(check.sys, "platform", "win32"):
                self.assertEqual(check.pool_size(64, 1000, setup), check.WINDOWS_POOL_MAX)
                self.assertEqual(check.pool_size(8, 1000, setup), 8)
            with mock.patch.object(check.sys, "platform", "linux"):
                self.assertEqual(check.pool_size(64, 1000, setup), 64)
                self.assertEqual(check.pool_size(99, 1000, setup), 64)
            self.assertEqual(check.pool_size(64, check.POOL_MIN - 1, setup), 1)
            self.assertEqual(check.pool_size(64, 1000, None), 1)

    def test_a_windows_pool_starts_with_more_processors_than_it_takes(self):
        class Executor:
            """ProcessPoolExecutor as on Windows (more than 61 processes refused), the work done here."""
            started: list[int] = []

            def __init__(self, max_workers, initializer, initargs):
                if max_workers > 61:
                    raise ValueError("max_workers must be <= 61")
                Executor.started.append(max_workers)
                initializer(*initargs)

            def __enter__(self):
                return self

            def __exit__(self, *exc):
                return False

            def map(self, fn, items):
                return [fn(i) for i in items]
        other = objects()["other.o"]
        pairs = []
        for i in range(200):   # (one chunk each: more chunks than processes)
            obj = self.cache / f"o{i}.o"
            obj.write_bytes(obj.name.encode())
            pairs.append((self.src / "other.cpp", obj))
        diffing = check.Diffing(self.original, check.csv_by_name(rows()), True, "inputs")
        with mock.patch.object(check.os, "cpu_count", lambda: 64), mock.patch.object(check.sys, "platform", "win32"), \
                mock.patch("concurrent.futures.ProcessPoolExecutor", Executor), mock.patch.object(check, "POOL_MIN", 2), \
                mock.patch.object(check, "_pool_state", None), \
                mock.patch.object(check.asmdiff, "read_object", lambda path, statics=None: other):
            out, _ = check.diff_all(pairs, diffing, False, 64, FixedSetup(self.original.code, diffing.by_name,
                                                                           "inputs"))
        self.assertEqual(Executor.started, [check.WINDOWS_POOL_MAX])
        self.assertEqual(len(out), 1)   # (one source: all 200 objects are other.cpp's)


@unittest.skipUnless(check and fetch_toolchains.clang_path(buildcfg.COMPILER).is_file(),
                     "needs the project compiler and pyelftools")
class Pool(unittest.TestCase):
    """The pool's workers diff and cache what this process would."""

    def setUp(self):
        self.dir = Path(tempfile.mkdtemp())
        self.addCleanup(shutil.rmtree, self.dir, True)
        self.pairs = []
        for n in range(1, 5):
            src, obj = self.dir / f"f{n}.cpp", self.dir / "out" / f"f{n}.o"
            obj.parent.mkdir(exist_ok=True)
            src.write_text(FIXTURE.format(n=n), encoding="utf-8")
            subprocess.run(buildcfg.cxx_command(src, obj), check=True, capture_output=True)
            self.pairs.append((src, obj))
        fns = [f for _, obj in self.pairs for f in asmdiff.read_object(obj)]
        self.code = {int(f.symbol[3:], 16): f.code for f in fns}
        self.code[0x7100000100] = bytes([self.code[0x7100000100][0] ^ 1]) + self.code[0x7100000100][1:]
        self.original = FakeOriginal(self.code)
        p = mock.patch.object(check, "POOL_MIN", 2)
        p.start()
        self.addCleanup(p.stop)

    def run_diff(self, jobs: int, setup=None, cache: bool = False) -> dict:
        out, reused = check.diff_all(self.pairs, check.Diffing(self.original, {}, True, "inputs"), cache, jobs, setup)
        return out, reused

    def test_the_pool_diffs_as_this_process_does(self):
        serial, _ = self.run_diff(1)
        self.assertFalse(next(e for e in serial[self.pairs[0][0]] if e["address"] == 0x7100000100)["matching"])
        pooled, _ = self.run_diff(2, FixedSetup(self.code, {}, "inputs"))
        self.assertEqual(pooled, serial)
        again, reused = self.run_diff(1, cache=True)   # what the workers cached is this process's
        self.assertEqual((again, reused), (serial, len(self.pairs)))

    def test_workers_with_other_inputs_leave_the_work_to_this_process(self):
        serial, _ = self.run_diff(1)
        err = io.StringIO()
        with contextlib.redirect_stderr(err):
            pooled, _ = self.run_diff(2, FixedSetup(self.code, {}, "inputs", fail=True))
        self.assertEqual(pooled, serial)
        self.assertIn("a file changed", err.getvalue())

    def test_shares_put_the_largest_first(self):
        pending = [(src, obj, None) for src, obj in self.pairs]
        self.pairs[2][1].write_bytes(self.pairs[2][1].read_bytes() * 50)
        chunks = check.shares(pending, 2)
        self.assertEqual(chunks[0][0][1], self.pairs[2][1])
        self.assertEqual(sorted(i[1] for c in chunks for i in c), sorted(obj for _, obj in self.pairs))


if __name__ == "__main__":
    unittest.main()
