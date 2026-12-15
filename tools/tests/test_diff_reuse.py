"""Which objects tools/check.py diffs again when one input changes, and which reuse their cached diff (friction audit
package 11: A35, B44, B45).

An object's cached diff is kept with diff_inputs (what every diff reads whole) and with each name it looked up in
data/functions/ and what it found (check.NameLookups). One input changes at a time:

- a name one object looked up (its own function's, a callee's, a global's that no row carries yet): that object is
  diffed again, and no other; a name no object looked up: none is;
- what every diff reads whole (diff_inputs; tools/tests/test_diff_cache_key.py shows each file and tool changes it):
  every object;
- what a verdict reads besides the diffs (a status in data/functions/, data/reloc_ceiling.csv, data/equivalence.csv):
  no object, and the verdict follows the change all the same (check.run, its cache warm).

Also: the last DIFF_SLOTS diffs of an object are kept, so going back to earlier inputs reuses a diff (and makes it the
newest, which tools/progress.py reads); the pool's diffs are the same as this process's (needs the project compiler);
a pool whose workers loaded other inputs leaves the work to this process.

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
from dread import check_orphans, inline_statics, reloc_ceiling, special_copies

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
        out, _ = check.diff_all(self.pairs, self.original, check.csv_by_name(table or rows()), inputs, False, cache)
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
        self.diff(inputs="c")                               # the oldest, taken back: it trades places with b
        self.assertEqual(self.diffed, [])
        self.assertEqual(self.slots(), ["c", "d", "b"])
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


class VerdictInputs(Fixture):
    """check.run with every diff cached: a status in data/functions/, a row of data/reloc_ceiling.csv and a row of
    data/equivalence.csv each change the verdict, and no object is diffed again."""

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
        return FakeOriginal(self.code), self.by_name, True, self.inputs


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
        out, reused = check.diff_all(self.pairs, self.original, {}, "inputs", True, cache, jobs, setup)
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
