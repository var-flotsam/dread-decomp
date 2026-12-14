"""tools/trymatch.py runs check.py's tag and static-value checks on one object (issue #1172), through check.py's
own code (check.diff_entries, check.object_tag_findings), so that a match check.py would refuse is not graded a
match by trymatch.py or tools/batch/lean/try.py. And check.py's own results do not change: the code it shares
gives the same entries and the same findings as before.

No game data and no toolchain: the compiler, the function list and the original binary are stand-ins, and each
"original" is a few instruction words and bytes written here (tools/tests/test_checked_proves.py's Original).
"""

import contextlib
import importlib.util
import io
import json
import struct
import subprocess
import tempfile
import time
import unittest
from pathlib import Path
from unittest import mock

from tools.tests import _path  # noqa: F401

try:
    import asmdiff
    import check
    import trymatch
    from tools.tests.test_checked_proves import Original
except ImportError:  # pyelftools missing
    asmdiff = None

FN = 0x7100001000            # the function trymatch builds
OTHER = 0x7100002000         # a function of another source
AT = 0x7101500000            # the original's static, in writable data
RET = 0xD65F03C0
ADD_X8_0 = 0x91000108        # add x8, x8, #0 (AT is page-aligned)
VAR = "_ZZ6Helperv1s"        # a function-local static of an inline function (weak: every unit that inlines it)
ADRP, ADD_LO12 = 275, 277    # R_AARCH64_ADR_PREL_PG_HI21, R_AARCH64_ADD_ABS_LO12_NC
# A made-up recorded share (check.KNOWN_TAG_SHARES; none is recorded today): one function under a tag and its name.
SHARE = {0x7100005000: (frozenset({"C::C<UnkRefl_fn_7100005000>(UnkRefl_fn_7100005000*)",
                                   "C::C<D::refl_Description>(D::refl_Description*)"}), "made up")}


def adrp_x8(pc, target):
    pages = (target >> 12) - (pc >> 12)
    return 0x90000008 | (pages & 3) << 29 | ((pages >> 2) & 0x7FFFF) << 5


def load_try():
    """tools/batch/lean/try.py as a module (its file name is a keyword)."""
    path = Path(__file__).resolve().parents[1] / "batch" / "lean" / "try.py"
    spec = importlib.util.spec_from_file_location("lean_try", path)
    mod = importlib.util.module_from_spec(spec)
    spec.loader.exec_module(mod)
    return mod


@unittest.skipIf(asmdiff is None, "pyelftools not installed")
class Trymatch(unittest.TestCase):
    """trymatch.main() with only the build, the object reader, the function list and the original replaced:
    check.diff_entries and the tag rule run as they do in check.py."""

    def setUp(self):
        self.tmp = tempfile.TemporaryDirectory()
        self.addCleanup(self.tmp.cleanup)
        self.root = Path(self.tmp.name).resolve()  # trymatch resolves the source; Windows temp names are short (RUNNER~1)
        (self.root / "src").mkdir()
        self.src = self.root / "src" / "a.cpp"
        self.src.write_text("// made up\n")
        self.functions = []   # (symbol, address, relocs)
        self.full_names = {}
        self.statics = {}
        self.index = {"complete": True, "rows": []}
        self.original = Original([RET])
        self.ceiling = {}        # data/reloc_ceiling.csv's rows, (scope, kind) -> count
        self.recorded = {}       # data/inline_statics.csv's

        def diff_with_targets(funcs, original, by_name, source=None):
            results = [asmdiff.FunctionResult(sym, address, len(self.original.code), len(self.original.code),
                                              relocs=relocs) for sym, address, relocs in self.functions]
            names = {sym: asmdiff.strip_params(self.full_names.get(sym, sym)) for sym, _a, _r in self.functions}
            return results, names, dict(self.full_names), lambda symbol: None

        def read_object(obj, statics=None):
            if statics is not None:
                statics.update(self.statics)
            return [asmdiff.ObjFunction(sym, self.original.code, relocs) for sym, _a, relocs in self.functions]

        for p in (mock.patch.object(trymatch, "ROOT", self.root),
                  mock.patch.object(check, "ROOT", self.root),
                  mock.patch.object(trymatch.buildcfg, "cxx_command", lambda src, obj, extra: ["clang"]),
                  mock.patch.object(trymatch.limited, "run_or_reason",
                                    lambda *a, **k: (subprocess.CompletedProcess([], 0, "", ""), None)),
                  mock.patch.object(check, "load_csv", lambda: ({}, {})),
                  mock.patch.object(asmdiff, "read_object", read_object),
                  mock.patch.object(asmdiff, "Original", lambda version: self.original),
                  mock.patch.object(check, "diff_with_targets", diff_with_targets),
                  mock.patch.object(check, "read_tag_index", lambda version: self.index),
                  mock.patch.object(check.reloc_ceiling, "read", lambda: self.ceiling),
                  mock.patch.object(check.inline_statics, "read", lambda: self.recorded),
                  mock.patch.object(check.inline_statics, "named_addresses", lambda: set())):
            p.start()
            self.addCleanup(p.stop)

    def run_main(self):
        out = io.StringIO()
        argv = ["trymatch.py", "--version", "9.9.9", "--no-alias-probe", str(self.src)]
        with mock.patch("sys.argv", argv), contextlib.redirect_stdout(out):
            rc = trymatch.main()
        return rc, out.getvalue()

    def other_source(self, name, *rows):
        """A source of the rest of the tree, on disk, with its rows in the tag index (what tree_verdicts reads, when
        a row leaves it out: a matching function with no references to check)."""
        (self.root / "src" / name).write_text("// made up\n")
        self.index["rows"] += [[f"src/{name}", *row, *[None, 1, 0, [], [], [], []][len(row) - 4:]] for row in rows]

    # --- the static-value comparison (R2-16) ---

    def static_case(self, ours):
        """fn_7100001000 takes the address of an inline function's static; the original's holds 5."""
        self.original = Original([adrp_x8(FN, AT), ADD_X8_0, RET], memory={AT: struct.pack("<IIQ", 5, 0, 0)},
                                 parts=[(AT, AT + 0x100, "data")])
        relocs = {0: asmdiff.ObjReloc(ADRP, VAR, 0, bind="weak"), 4: asmdiff.ObjReloc(ADD_LO12, VAR, 0, bind="weak")}
        self.functions = [("fn_7100001000", FN, relocs)]
        self.statics = {VAR: asmdiff.ObjStatic("data", struct.pack("<I", ours), {})}
        # a second function of the tree names the static at the same address, so its references verify
        self.recorded = {VAR: AT}
        self.other_source("b.cpp", [OTHER, None, "g()", [], "_Z1gv", 1, 0, [], [], [[VAR, "address", AT, "Helper()::s"]],
                                    []])
        return self.run_main()

    def test_a_wrong_static_value_is_not_a_match(self):
        rc, out = self.static_case(7)
        self.assertEqual(rc, 1)
        self.assertIn("MATCH  0x7100001000", out)   # the bytes match ...
        self.assertRegex(out, r"  RELOC  .*initial bytes differ.*static-value")   # ... the static's value does not
        self.assertIn("0/1 functions match; 1 with a wrong relocation target", out)
        lean = load_try()
        self.assertEqual(lean.grade_of(out.splitlines(), "7100001000", rc), (100.0, "", False))

    def test_the_original_static_value_matches(self):
        rc, out = self.static_case(5)
        self.assertEqual(rc, 0)
        self.assertNotIn("RELOC", out)
        self.assertIn("1/1 functions match", out)
        lean = load_try()
        self.assertEqual(lean.grade_of(out.splitlines(), "7100001000", rc), (100.0, "", True))

    # --- one tag, one function (R2-14) ---

    def test_a_tag_on_an_address_the_tree_defines_by_its_own_name_is_not_a_match(self):
        member = "_ZN17Unk_fn_71000010003fooEv"   # Unk_fn_7100001000::foo(): a tag gives it FN's address
        self.functions = [(member, FN, {})]
        self.full_names = {member: "Unk_fn_7100001000::foo()"}
        self.other_source("b.cpp", [FN, None, "fn_7100001000(char*)", []])
        rc, out = self.run_main()
        self.assertEqual(rc, 1)
        self.assertIn("  TAG    0x7100001000  Unk_fn_7100001000::foo() (src/a.cpp)  fn_7100001000(char*) (src/b.cpp)",
                      out)
        self.assertIn("0/1 functions match; 1 sharing a tag's address with another function (TAG)", out)
        lean = load_try()
        self.assertFalse(lean.grade_of(out.splitlines(), "7100001000", rc)[2])
        shown = lean.shown(out.splitlines(), rc)
        self.assertIn("  TAG    0x7100001000", shown)

    def test_a_call_through_a_tag_the_tree_names_otherwise_is_not_a_match(self):
        callee = "_ZN17Unk_fn_71000010003fooEv"
        self.functions = [("fn_7100002000", OTHER, {0: asmdiff.ObjReloc(asmdiff.CALL26, callee, 0)})]
        self.original = Original([0x94000000 | (((FN - OTHER) >> 2) & 0x3FFFFFF), RET])   # bl FN, at OTHER
        self.full_names = {"fn_7100002000": "fn_7100002000()", callee: "Unk_fn_7100001000::foo()"}
        self.other_source("b.cpp", [FN, None, "fn_7100001000(char*)", []])
        rc, out = self.run_main()
        self.assertEqual(rc, 1)
        self.assertIn("  TAG    0x7100001000", out)
        self.assertIn("0/1 functions match", out)

    def test_defining_by_its_own_name_what_the_tree_reaches_through_a_tag_is_not_a_match(self):
        self.functions = [("fn_7100001000", FN, {})]
        self.full_names = {"fn_7100001000": "fn_7100001000(char*)"}
        self.other_source("b.cpp", [OTHER, None, "fn_7100002000()", [["Unk_fn_7100001000::foo()", FN]]])
        rc, out = self.run_main()
        self.assertEqual(rc, 1)
        self.assertIn("  TAG    0x7100001000", out)

    def test_the_same_tag_as_the_tree_passes(self):
        member = "_ZN17Unk_fn_71000010003fooEv"
        self.functions = [(member, FN, {})]
        self.full_names = {member: "Unk_fn_7100001000::foo()"}
        self.other_source("b.cpp", [OTHER, None, "fn_7100002000()", [["Unk_fn_7100001000::foo()", FN]]])
        rc, out = self.run_main()
        self.assertEqual(rc, 0)
        self.assertNotIn("TAG", out)

    def test_the_sources_own_old_rows_and_gone_sources_do_not_count(self):
        self.functions = [("fn_7100001000", FN, {})]
        self.full_names = {"fn_7100001000": "fn_7100001000(char*)"}
        # the last check.py run saw this source tag FN, and a source this checkout no longer has
        self.index["rows"] += [["src/a.cpp", FN, "Unk_fn_7100001000::foo()", "Unk_fn_7100001000::foo()", []],
                               ["src/gone.cpp", OTHER, None, "fn_7100002000()", [["Unk_fn_7100001000::foo()", FN]]]]
        rc, out = self.run_main()
        self.assertEqual(rc, 0)
        self.assertNotIn("TAG", out)

    def test_a_conflict_elsewhere_in_the_tree_is_not_this_objects(self):
        self.functions = [("fn_7100001000", FN, {})]
        self.full_names = {"fn_7100001000": "fn_7100001000(char*)"}
        self.other_source("b.cpp", [OTHER, "Unk_fn_7100002000::foo()", "Unk_fn_7100002000::foo()", []])
        self.other_source("c.cpp", [OTHER, None, "fn_7100002000()", []])
        rc, out = self.run_main()
        self.assertEqual(rc, 0)
        self.assertNotIn("TAG", out)

    @mock.patch.dict(check.KNOWN_TAG_SHARES if asmdiff else {}, SHARE)
    def test_a_recorded_share_is_reported_and_passes(self):
        (address, (names, _why)), = SHARE.items()
        tagged, plain = sorted(names, key=lambda n: "UnkRefl_fn" not in n)
        self.functions = [("fn_7100002000", OTHER, {})]
        self.full_names = {"fn_7100002000": "fn_7100002000()"}
        self.index["rows"] = []
        self.other_source("descriptors.cpp", [address, None, plain, []])
        # this object reaches the recorded address through the recorded tag
        with mock.patch.object(check, "tag_names", lambda res, full: (None, [[tagged, address]])):
            rc, out = self.run_main()
        self.assertEqual(rc, 0)
        self.assertIn(f"  TAG-KNOWN  {address:#x}", out)
        lean = load_try()
        self.assertTrue(lean.grade_of(out.splitlines(), "7100002000", rc)[2])

    def test_without_an_index_this_object_is_still_compared_with_itself(self):
        ctor, member = "_ZN17Unk_fn_7100001000C2Ev", "_ZN17Unk_fn_71000010003fooEv"
        self.functions = [(ctor, FN, {}), (member, FN, {})]
        self.full_names = {ctor: "Unk_fn_7100001000::Unk_fn_7100001000()", member: "Unk_fn_7100001000::foo()"}
        self.index = None
        rc, out = self.run_main()
        self.assertEqual(rc, 1)
        self.assertEqual(out.count("  TAG    0x7100001000"), 2)
        self.assertIn("TAGS  compared within this object only: no tag_index.json", out)

    def test_an_incomplete_index_is_said_so_never_passed_silently(self):
        self.functions = [("fn_7100001000", FN, {})]
        self.full_names = {"fn_7100001000": "fn_7100001000(char*)"}
        self.index = {"complete": False, "source": "dread-wt-other", "written": 0, "rows": []}
        rc, out = self.run_main()
        self.assertEqual(rc, 0)
        self.assertRegex(out, r"TAGS  the tag index is incomplete \(index from dread-wt-other, \d+ d old\)")
        self.index["complete"] = True
        _rc, out = self.run_main()
        self.assertNotIn("TAGS", out)

    def test_a_tag_line_says_where_the_index_came_from_and_how_old(self):
        member = "_ZN17Unk_fn_71000010003fooEv"
        self.functions = [(member, FN, {})]
        self.full_names = {member: "Unk_fn_7100001000::foo()"}
        self.other_source("b.cpp", [FN, None, "fn_7100001000(char*)", []])
        self.index.update(source="dread-wt-other", written=0)
        _rc, out = self.run_main()
        self.assertRegex(out, r"  TAG    0x7100001000 .*\[index from dread-wt-other, \d+ d old\]")
        lean = load_try()
        self.assertFalse(lean.grade_of(out.splitlines(), "7100001000", 1)[2])

    def test_the_origin_of_an_index(self):
        self.assertEqual(check.tag_index_origin({"source": "w", "written": 1000}, now=1030), "index from w, 30 s old")
        self.assertEqual(check.tag_index_origin({"source": "w", "written": 0}, now=3 * 3600), "index from w, 3 h old")
        self.assertEqual(check.tag_index_origin({"rows": []}), "index from an unknown checkout, age unknown")


@unittest.skipIf(asmdiff is None, "pyelftools not installed")
class CheckUnchanged(unittest.TestCase):
    """What check.py itself reports does not change with the code it now shares."""

    def test_diff_entries_with_a_diff_given_are_the_same(self):
        original = Original([adrp_x8(FN, AT), ADD_X8_0, RET], memory={AT: struct.pack("<IIQ", 7, 0, 0)},
                            parts=[(AT, AT + 0x100, "data")])
        relocs = {0: asmdiff.ObjReloc(ADRP, VAR, 0, bind="weak"), 4: asmdiff.ObjReloc(ADD_LO12, VAR, 0, bind="weak")}
        fns = [asmdiff.ObjFunction("fn_7100001000", original.code, relocs)]
        statics = {VAR: asmdiff.ObjStatic("data", struct.pack("<I", 5), {})}

        def diffed():
            return ([asmdiff.FunctionResult("fn_7100001000", FN, 12, 12, relocs=relocs)],
                    {"fn_7100001000": "fn_7100001000"}, {"fn_7100001000": "fn_7100001000()"}, lambda s: None)
        with mock.patch.object(check, "diff_with_targets", lambda *a, **k: diffed()):
            before = check.diff_entries(check.ROOT / "src" / "a.cpp", fns, {}, original, {}, False, statics)
        after = check.diff_entries(check.ROOT / "src" / "a.cpp", fns, {}, original, {}, False, statics, diffed())
        self.assertEqual(json.dumps(before), json.dumps(after))
        self.assertEqual([m["kind"] for m in after[0]["mismatches"]], ["static-value"])
        self.assertEqual(after[0]["static_values"], [1, 1])

    def test_the_index_holds_what_the_rule_reads(self):
        root = check.ROOT / "src"
        entries = [(root / "a.cpp", {"address": FN, "name": "X", "full": "Unk_fn_7100001000::Unk_fn_7100001000()",
                                     "tag": "Unk_fn_7100001000::Unk_fn_7100001000()", "tag_refs": []}),
                   (root / "a.cpp", {"address": FN, "name": "Unk_fn_7100001000::foo",
                                     "full": "Unk_fn_7100001000::foo()", "tag": "Unk_fn_7100001000::foo()",
                                     "tag_refs": []}),
                   (root / "b.cpp", {"address": OTHER, "name": "g", "full": "g()", "tag": None,
                                     "tag_refs": [["Unk_fn_7100003000::bar()", 0x7100003000]]}),
                   (root / "c.cpp", {"address": 0x7100003000, "name": "fn_7100003000", "full": "fn_7100003000()",
                                     "tag": None, "tag_refs": []}),
                   (root / "flag_id" / "d.cpp", {"address": OTHER, "name": "h", "full": "h()", "tag": "h()",
                                                 "tag_refs": []})]
        rows = check.tag_index_rows(entries)
        again = [(check.ROOT / row[0], check.index_entry(row)) for row in json.loads(json.dumps(rows))]
        self.assertEqual(check.tag_conflicts(again, check.sample_dirs()),
                         check.tag_conflicts(entries, check.sample_dirs()))
        self.assertEqual(sorted(check.tag_conflicts(entries, check.sample_dirs())), [FN, 0x7100003000])

    @mock.patch.dict(check.KNOWN_TAG_SHARES if asmdiff else {}, SHARE)
    def test_tag_findings_split_as_run_reported_them(self):
        (address, (names, why)), = SHARE.items()
        root = check.ROOT / "src"
        entries = [(root / f"k{i}.cpp", {"address": address, "name": n, "full": n, "tag": n if "UnkRefl" in n else None,
                                         "tag_refs": []}) for i, n in enumerate(sorted(names))]
        entries.append((root / "a.cpp", {"address": FN, "name": "X", "tag": "Unk_fn_7100001000::foo()",
                                         "tag_refs": []}))
        entries.append((root / "b.cpp", {"address": FN, "name": "fn_7100001000", "full": "fn_7100001000()",
                                         "tag": None, "tag_refs": []}))
        conflicts = check.tag_conflicts(entries, [])
        failing, known = check.tag_findings(entries, [])
        self.assertEqual(known, {address: why})
        self.assertEqual(failing, {a: u for a, u in conflicts.items() if a != address})
        self.assertEqual(sorted(failing), [FN])

    def test_the_index_is_written_and_read_back(self):
        with tempfile.TemporaryDirectory() as tmp, mock.patch.object(check, "ROOT", Path(tmp)):
            self.assertIsNone(check.read_tag_index("9.9.9"))
            entries = [(Path(tmp) / "src" / "a.cpp", {"address": FN, "name": "f", "full": "f()", "tag": None,
                                                      "tag_refs": []})]
            check.write_tag_index("9.9.9", entries, complete=False)
            index = check.read_tag_index("9.9.9")
            self.assertEqual(index.pop("source"), Path(tmp).name)
            self.assertLess(abs(index.pop("written") - time.time()), 60)
            self.assertEqual(index, {"complete": False,
                                     "rows": [["src/a.cpp", FN, None, "f()", [], None, 0, 0, [], [], [], []]]})
            # on disk the rows keep the five columns an older trymatch.py unpacks (the build/ folder is shared)
            path = Path(tmp) / "build" / "check" / "9.9.9" / check.TAG_INDEX
            on_disk = json.loads(path.read_text(encoding="utf-8"))
            self.assertEqual(on_disk["rows"], [["src/a.cpp", FN, None, "f()", []]])
            self.assertEqual(on_disk["checks"], [[None, 0, 0, [], [], [], []]])
            # an index an older check.py wrote has no `checks`: its rows stay five columns
            del on_disk["checks"]
            path.write_text(json.dumps(on_disk), encoding="utf-8")
            self.assertEqual(check.read_tag_index("9.9.9")["rows"], [["src/a.cpp", FN, None, "f()", []]])
            path.write_text("{not json")
            self.assertIsNone(check.read_tag_index("9.9.9"))

    def test_a_path_outside_the_repository_is_named_as_given(self):
        self.assertEqual(check.repo_rel(check.ROOT / "src" / "a.cpp"), "src/a.cpp")
        self.assertEqual(check.repo_rel(Path("/elsewhere/scratch.cpp")), "/elsewhere/scratch.cpp")


@unittest.skipIf(asmdiff is None, "pyelftools not installed")
class LeanGrade(unittest.TestCase):
    """tools/batch/lean/try.py grades a MATCH with a TAG line under it as no match, and shows the line."""

    def test_tag_lines(self):
        lean = load_try()
        lines = ["MATCH  0x7100001000  fn_7100001000  orig 4 B, ours 4 B, 0 differing insns",
                 "  TAG    0x7100001000  a() (src/a.cpp)  b() (src/b.cpp)"]
        self.assertEqual(lean.grade_of(lines, "7100001000", 1), (100.0, "", False))
        known = [lines[0], "  TAG-KNOWN  0x7100001000  recorded"]
        self.assertEqual(lean.grade_of(known, "7100001000", 0), (100.0, "", True))
        self.assertEqual(lean.shown(lines + known[1:], 1).splitlines(), lines + known[1:])


if __name__ == "__main__":
    unittest.main()
