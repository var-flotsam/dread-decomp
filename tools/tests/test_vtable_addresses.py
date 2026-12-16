"""Vtable addresses by agreement (tools/dread/vtable_addresses.py, tools/gen_vtable_addresses.py) and check.py's use
of them: a class is recorded only when all its references agree, from enough files, on a table no other class
claims; once recorded, a reference that names the wrong class's table is a mismatch. No game data or compiler."""

import contextlib
import io
import struct
import tempfile
import unittest
from pathlib import Path
from unittest import mock

from tools.tests import _code, _path  # noqa: F401
from dread import loaded_code
from dread import vtable_addresses as va
import name_check

try:
    import asmdiff
    import check
except ImportError:  # pyelftools missing
    asmdiff = check = None

A, B = 0x7101a1b540, 0x7101a1b2e0


def refs(address, files, per_file=2):
    return [(address, f"src/f{i}.cpp", 0x7100000000 + 0x100 * i + j) for i in range(files) for j in range(per_file)]


def good_table(cls, address):
    return 4, "shape", None


class Derive(unittest.TestCase):
    def test_agreement_is_recorded(self):
        rows, rejected = va.derive({"CType": refs(A, 3)}, good_table)
        self.assertEqual(rejected, [])
        self.assertEqual(rows, [{"class": "CType", "address": "0x7101a1b540", "functions": 6, "files": 3,
                                 "references": 6, "slots": 4, "checked": "shape"}])

    def test_one_dissenting_reference_rejects_the_class(self):
        rs = refs(A, 5) + [(B, "src/odd.cpp", 0x7100009000)]
        rows, rejected = va.derive({"CType": rs}, good_table)
        self.assertEqual(rows, [])
        (cls, why, detail), = rejected
        self.assertEqual((cls, why, sorted(detail)), ("CType", "disagree", [B, A]))
        self.assertEqual(detail[B], [("src/odd.cpp", 0x7100009000)])

    def test_too_few_files(self):
        rows, rejected = va.derive({"CType": refs(A, 2, per_file=50)}, good_table)
        self.assertEqual((rows, [r[:2] for r in rejected]), ([], [("CType", "few")]))

    def test_two_classes_on_one_table(self):
        rows, rejected = va.derive({"CType": refs(A, 3), "UnkType": refs(A, 3)}, good_table)
        self.assertEqual(rows, [])
        self.assertEqual(sorted(r[:3] for r in rejected),
                         [("CType", "shared", ["UnkType"]), ("UnkType", "shared", ["CType"])])

    def test_table_problem(self):
        rows, rejected = va.derive({"CType": refs(A, 3)}, lambda c, a: (0, "", "no function slot"))
        self.assertEqual((rows, rejected), ([], [("CType", "table", "no function slot")]))

    def test_file_round_trip_and_lookup(self):
        rows, _ = va.derive({"base::reflection::CType": refs(A, 3)}, good_table)
        with tempfile.TemporaryDirectory() as d:
            p = Path(d) / "vt.csv"
            va.write(rows, p)
            self.assertEqual(va.read(p), {"base::reflection::CType": A})
        with mock.patch.object(va, "_cache", {"base::reflection::CType": A}):
            self.assertEqual(va.address("vtable for base::reflection::CType"), A)
            self.assertIsNone(va.address("vtable for CClass"))
            self.assertIsNone(va.address("base::reflection::CType"))


class FakeImage:
    """data_at/got_slot over a few words: {address: (word, relocation target or None, import name or None)}."""

    def __init__(self, words):
        self.words = words

    def data_at(self, address, size):
        return struct.pack("<Q", self.words.get(address, (0, None, None))[0])

    def got_slot(self, address):
        _w, target, name = self.words.get(address, (0, None, None))
        return (target, name) if target or name else (None, None)


class TableTest(unittest.TestCase):
    FN1, FN2 = 0x7100100000, 0x7100100100
    SIZES = {FN1: 16, FN2: 16}

    def image(self, **over):
        words = {A + 16: (0, self.FN1, None), A + 24: (0, self.FN2, None), A + 32: (0, None, "__cxa_pure_virtual")}
        words.update(over.get("extra", {}))
        return FakeImage(words)

    def test_shape(self):
        test = va.table_test(self.image(), self.SIZES, {}, {})
        self.assertEqual(test("X", A), (3, "shape", None))

    def test_nonzero_header_or_no_slot(self):
        test = va.table_test(self.image(extra={A: (8, None, None)}), self.SIZES, {}, {})
        self.assertIn("offset-to-top", test("X", A)[2])
        self.assertIn("no function slot", va.table_test(FakeImage({}), self.SIZES, {}, {})("X", A)[2])

    def test_known_table_and_slot(self):
        img = self.image()
        self.assertIn("records", va.table_test(img, self.SIZES, {"X": B}, {})("X", A)[2])
        self.assertEqual(va.table_test(img, self.SIZES, {"X": A}, {"X": {1: self.FN2}})("X", A),
                         (3, "shape+class_methods vtable+slot 1", None))
        self.assertIn("slot 0", va.table_test(img, self.SIZES, {}, {"X": {0: self.FN2}})("X", A)[2])

    def test_class_knowledge(self):
        rows = [{"class": "X", "kind": "vtable", "declaration": "", "address": "0x7101a1b540"},
                {"class": "X", "kind": "virtual 3", "declaration": "virtual void Apply()", "address": ""},
                {"class": "Y", "kind": "virtual 4", "declaration": "virtual void Gone()", "address": ""}]
        known, slots = va.class_knowledge(rows, {"X::Apply": [self.FN1]})
        self.assertEqual((known, slots), ({"X": A}, {"X": {3: self.FN1}}))


@unittest.skipIf(asmdiff is None, "pyelftools not installed")
class Compared(unittest.TestCase):
    """Once CType's table is recorded, naming it is checked: the right table passes, CClass's table fails."""

    def report(self, demangled: str, original_target: int):
        fn = 0x7100001000
        imm = ((original_target >> 12) - (fn >> 12)) & 0x1FFFFF
        adrp = 0x90000000 | ((imm & 3) << 29) | ((imm >> 2) << 5)
        add = 0x91000000 | (((original_target + 16) & 0xFFF) << 10)

        class Original:
            code = struct.pack("<III", adrp, add, 0xD65F03C0)

            def function(self, address):
                return self.code

            def plt_import(self, address):
                return None
        relocs = {0: asmdiff.ObjReloc(275, "_ZTV5CType", 16), 4: asmdiff.ObjReloc(277, "_ZTV5CType", 16)}
        res = asmdiff.FunctionResult("fn_7100001000", fn, 12, 12, relocs=relocs)
        with mock.patch.object(va, "_cache", {"base::reflection::CType": A}):
            targets = check.target_resolver({}, {"_ZTV5CType": demangled}, {})
            return asmdiff.check_relocs(res, Original(), targets)

    def test_right_table(self):
        rep = self.report("vtable for base::reflection::CType", A)
        self.assertEqual((dict(rep.checked), rep.mismatches, dict(rep.unchecked)), ({"adrp+lo12": 1}, [], {}))

    def test_wrong_class_named(self):
        # The source names CType's table where the original loads CClass's.
        rep = self.report("vtable for base::reflection::CType", B)
        self.assertEqual([(m.kind, m.expected, m.actual) for m in rep.mismatches], [("adrp+lo12", A + 16, B + 16)])

    def test_unrecorded_class_stays_unchecked(self):
        rep = self.report("vtable for CAttack", B)
        self.assertEqual(dict(rep.unchecked), {"unresolved": 1})


class InlineStatics(unittest.TestCase):
    def test_file_local(self):
        self.assertTrue(name_check.file_local("_ZZL3foovE1s"))           # static function
        self.assertTrue(name_check.file_local("_ZGVZL3foovE1s"))
        self.assertTrue(name_check.file_local("_ZZN12_GLOBAL__N_13fooEvE1s"))  # anonymous namespace
        self.assertTrue(name_check.file_local(".L.str"))
        self.assertFalse(name_check.file_local("_ZZ3foovE1s"))           # inline, external: one object
        self.assertFalse(name_check.file_local("_ZGVZ3foovE1s"))
        self.assertFalse(name_check.file_local("_ZTV1B"))


ROW = {"class": "A", "address": "0x7101a1b540", "functions": 4, "files": 3, "references": 6, "slots": 10,
       "checked": "shape"}


B_ROW = dict(ROW, **{"class": "B", "address": "0x7101a1b2e0", "checked": "shape+class_methods vtable+slot 2"})


class Form(unittest.TestCase):
    """The form part of --check (form_problems): the file is what the tool writes, in its form."""
    def good(self):
        return va.text([ROW, B_ROW])

    def test_the_tools_own_output_passes(self):
        self.assertEqual(va.form_problems(self.good()), [])
        self.assertEqual(va.form_problems(va.PATH.read_text(encoding="utf-8")), [], "the committed file")

    def test_a_hand_edit_fails(self):
        lines = self.good().splitlines(keepends=True)
        unsorted = lines[0] + lines[2] + lines[1]
        self.assertIn("regenerate it", " ".join(va.form_problems(unsorted)))
        self.assertTrue(va.form_problems(self.good().replace("0x7101a1b2e0", "0x7101A1B2E0")))
        self.assertTrue(va.form_problems(self.good().replace("0x7101a1b2e0", "0x7101a1b540")))  # one address, two classes
        self.assertTrue(va.form_problems(self.good() + self.good().splitlines(keepends=True)[1]))  # a class twice
        self.assertTrue(va.form_problems(va.text([dict(ROW, files=2)])))  # fewer files than MIN_FILES
        self.assertTrue(va.form_problems(va.text([dict(ROW, checked="by hand")])))
        self.assertTrue(va.form_problems(va.text([dict(ROW, references=2)])))
        self.assertTrue(va.form_problems(va.text([dict(ROW, slots="ten")])))
        self.assertTrue(va.form_problems("class,address\nA,0x7101a1b540\n"))
        self.assertTrue(va.form_problems(""))

    def test_check_fails_on_the_form_with_the_same_rows(self):
        lines = self.good().splitlines(keepends=True)
        problems, moved = va.check_problems(lines[0] + lines[2] + lines[1], [ROW, B_ROW])
        self.assertEqual(moved, [])
        self.assertEqual(len(problems), 1)
        self.assertTrue(problems[0].startswith("FORM"), problems)
        self.assertIn("regenerate it", problems[0])
        # A count edited by hand so that the counts no longer fit together, or fewer files than MIN_FILES.
        for change in ({"references": 2}, {"files": 2}):
            problems, _ = va.check_problems(va.text([dict(ROW, **change)]), [ROW])
            self.assertTrue(any(p.startswith("FORM") for p in problems), change)


class Stale(unittest.TestCase):
    """--check (the self-hosted check job, the gate): a regeneration that differs in a KEY column (class, address,
    slots, checked) fails; one that differs in the counts alone is listed and passes (friction audit A40: check.py
    reads the class and the address only)."""
    def committed(self):
        return list(__import__("csv").DictReader(va.text([ROW]).splitlines()))

    def test_same_rows_pass(self):
        self.assertEqual(va.stale(self.committed(), [ROW]), ([], []))

    def test_counts_alone_are_named_apart(self):
        fail, drift = va.stale(self.committed(), [dict(ROW, functions=5, files=4, references=9)])
        self.assertEqual(fail, [])
        self.assertEqual(len(drift), 1)
        for column in ("functions", "files", "references"):
            self.assertNotEqual(va.stale(self.committed(), [dict(ROW, **{column: 99})]), ([], []), column)

    def test_check_fails_on_the_key_and_the_form_only(self):
        text = va.text([ROW])
        self.assertEqual(va.check_problems(text, [ROW]), ([], []))
        for change in ({"functions": 5}, {"files": 4}, {"references": 9}, {"functions": 5, "files": 4}):
            problems, moved = va.check_problems(text, [dict(ROW, **change)])
            self.assertEqual(problems, [], change)          # counts that moved alone pass,
            self.assertEqual(len(moved), 1, change)         # and are listed
        for change in ({"address": "0x7101a1b600"}, {"slots": 9}, {"checked": "shape+slot 1"},
                       {"class": "C"}):
            self.assertTrue(va.check_problems(text, [dict(ROW, **change)])[0], change)
        self.assertTrue(va.check_problems(text.replace("\n", "\r\n"), [ROW])[0])   # the text itself
        self.assertTrue(va.check_problems("", [ROW])[0])                              # no file
        self.assertTrue(va.check_problems(text, [])[0])                               # a class no longer derived

    def test_added_removed_or_changed_fails(self):
        b = dict(ROW, **{"class": "B", "address": "0x7101a1b2e0"})
        self.assertIn("ADDED", va.stale(self.committed(), [ROW, b])[0][0])
        self.assertIn("REMOVED", va.stale(self.committed(), [])[0][0])
        for change in ({"address": "0x7101a1b600"}, {"slots": 9}, {"checked": "shape+slot 1"}):
            fail, _ = va.stale(self.committed(), [dict(ROW, **change)])
            self.assertEqual(len(fail), 1, change)
            self.assertIn("CHANGED", fail[0])


@unittest.skipIf(asmdiff is None, "pyelftools not installed")
class SharedCollection(unittest.TestCase):
    """name_check collects the vtable references in its own pass and leaves them for gen_vtable_addresses, which takes
    them only when they were collected from the same objects and inputs (friction audit B45)."""
    FN = 0x7100001000

    def fake_tree(self, d: Path, loads: int):
        """One source, one matching function storing CType's table where the original loads the table at `loads`."""
        imm = ((loads >> 12) - (self.FN >> 12)) & 0x1FFFFF
        adrp = 0x90000000 | ((imm & 3) << 29) | ((imm >> 2) << 5)
        add = 0x91000000 | (((loads + 16) & 0xFFF) << 10)

        class Original:
            code = struct.pack("<III", adrp, add, 0xD65F03C0)
            sizes: dict = {}

            def __init__(self, version):
                pass

            def function(self, address):
                return self.code

            def plt_import(self, address):
                return None

            def region(self, address):
                return None
        relocs = {0: asmdiff.ObjReloc(275, "_ZTV5CType", 16), 4: asmdiff.ObjReloc(277, "_ZTV5CType", 16)}
        res = asmdiff.FunctionResult("fn_7100001000", self.FN, 12, 12, relocs=relocs)
        obj = d / "x.o"
        obj.write_bytes(b"object")
        src = name_check.ROOT / "src" / "fake" / "x.cpp"
        return [mock.patch.object(asmdiff, "Original", Original),
                mock.patch.object(asmdiff, "read_object", lambda path: {}),
                mock.patch.object(asmdiff, "demangle",
                                  lambda syms, strip=True: {s: "vtable for CType" for s in syms if s == "_ZTV5CType"}),
                mock.patch.object(check, "sources", lambda: [src]),
                mock.patch.object(check, "object_path", lambda version, s: obj),
                mock.patch.object(check, "object_symbols", lambda functions: {"_ZTV5CType"}),
                mock.patch.object(check, "load_csv", lambda: ({}, None)),
                mock.patch.object(check, "diff_with_targets", lambda *a: ([res], 0, 0, lambda symbol: None))]

    def run_patched(self, patches, fn):
        for p in patches:
            p.start()
        try:
            return fn()
        finally:
            for p in reversed(patches):
                p.stop()

    def test_the_shared_pass_collects_what_the_vtable_pass_does(self):
        with tempfile.TemporaryDirectory() as d:
            patches = self.fake_tree(Path(d), A)

            def both():
                alone, names, _ = name_check.collect("2.1.0", only=name_check.is_vtable)
                shared: dict = {}
                everything, _n, _c = name_check.collect("2.1.0", slots={}, regions={}, vtables=shared)
                return alone, names, shared, everything
            alone, names, shared, everything = self.run_patched(patches, both)
        self.assertEqual(dict(alone), shared)
        self.assertEqual(va.refs_from(shared, names), {"CType": [(A, "src/fake/x.cpp", self.FN)]})
        self.assertEqual(dict(everything), shared)   # (unresolved by check.py as well: no table recorded here)

    def test_written_collection_is_read_only_under_the_same_key(self):
        refs = {"CType": [(A, "src/f0.cpp", 0x7100000000)]}
        with tempfile.TemporaryDirectory() as d:
            path = Path(d) / "name_check_vtables.json"
            with mock.patch.object(name_check, "vtables_path", lambda version: path), \
                    mock.patch.object(name_check, "collection_key", lambda version, left=None: "key 1"):
                self.assertIsNone(name_check.read_vtables("2.1.0"))          # none written
                name_check.write_vtables("2.1.0", "key 1", refs)
                self.assertEqual(name_check.read_vtables("2.1.0"), refs)
            with mock.patch.object(name_check, "vtables_path", lambda version: path), \
                    mock.patch.object(name_check, "collection_key", lambda version, left=None: "key 2"):
                self.assertIsNone(name_check.read_vtables("2.1.0"))          # other objects or inputs
                path.write_text("{", encoding="utf-8")
                self.assertIsNone(name_check.read_vtables("2.1.0"))

    def test_the_key_follows_every_input(self):
        with tempfile.TemporaryDirectory() as d:
            obj = Path(d) / "x.o"
            obj.write_bytes(b"object")
            src = name_check.ROOT / "src" / "fake" / "x.cpp"
            state = {"sources": [src], "inputs": "inputs", "names": "names"}

            def key():
                with mock.patch.object(check, "sources", lambda: state["sources"]), \
                        mock.patch.object(check, "object_path", lambda version, s: obj), \
                        mock.patch.object(check, "load_csv", lambda: ({}, None)), \
                        mock.patch.object(check, "diff_inputs", lambda version, rows, no_reloc: state["inputs"]), \
                        mock.patch.object(check, "names_digest", lambda rows: state["names"]):
                    return name_check.collection_key("2.1.0")
            before = key()
            self.assertEqual(key(), before)
            changes = []
            obj.write_bytes(b"other object")
            changes.append(key())
            state["sources"] = [src, src.with_name("y.cpp")]
            changes.append(key())
            state["inputs"] = "other inputs"
            changes.append(key())
            state["names"] = "a renamed function"
            changes.append(key())
            obj.unlink()
            changes.append(key())
        self.assertEqual(len({before, *changes}), 1 + len(changes))

    def key(self, edit: tuple[str, str] | None = None, of: str = "check.py", left: dict | None = None) -> str:
        """collection_key with the diff's inputs fixed and the code of tools/`of`, as this process imported it (where
        the key reads it: dread/loaded_code), edited."""
        edited = (name_check.ROOT / "tools" / of).resolve()
        with mock.patch.object(check, "sources", lambda: []), \
                mock.patch.object(check, "load_csv", lambda: ({}, None)), \
                mock.patch.object(check, "diff_inputs", lambda version, rows, no_reloc: "inputs"), \
                mock.patch.object(check, "names_digest", lambda rows: "names"), \
                mock.patch.object(check, "_diff_source", None), \
                _code.edited({edited: edit} if edit is not None else {}):
            return name_check.collection_key("2.1.0", left) if left is not None else name_check.collection_key("2.1.0")

    def test_the_key_follows_the_code_of_check_py_collect_runs(self):
        # (review of #1278: the key had covered check.py through diff_inputs only, which left out what collect runs
        # besides the diff: load_csv, csv_by_name, sources, object_path)
        base = self.key()
        self.assertEqual(base, self.key())
        for old, new in (('for name in [r["name"], *asmdiff.name_aliases(r["name"])]:', 'for name in [r["name"]]:'),
                         ('rows = {r["address"]: r for frows in files.values() for r in frows}',
                          'rows = {r["address"]: r for frows in list(files.values())[:1] for r in frows}'),
                         ('return sorted((ROOT / "src").rglob("*.cpp"))', 'return sorted((ROOT / "src").rglob("*.c*"))'),
                         ('src.relative_to(ROOT / "src").with_suffix(".o")', 'src.relative_to(ROOT).with_suffix(".o")'),
                         # (review of #1278: a top-level statement that binds no name, which a key of the functions
                         # collect calls left out)
                         ("ROOT = Path(__file__).resolve().parent.parent\n",
                          'ROOT = Path(__file__).resolve().parent.parent\nasmdiff.MASKS.update({"x": 1})\n')):
            self.assertNotEqual(base, self.key((old, new)), new)
        self.assertEqual(base, self.key(('print("statuses written to data/functions/")', 'print("statuses written")')))

    def test_the_key_follows_name_check_s_own_code_but_its_report(self):
        base = self.key()
        for old, new in (("target = through_thunks(target, original.sizes.get, word_at)",       # collect's
                          "target = through_thunks(target + 4, original.sizes.get, word_at)"),
                         ("SENTINEL = ", "SENTINEL = 1 + "),
                         ("        write_vtables(args.version, key, vtable_addresses.refs_from(vtables, names))",
                          "        write_vtables(args.version, key, {})")):                    # main before writing
            self.assertNotEqual(base, self.key((old, new), "name_check.py"), new)
        for old, new in (("    doubled = slot_conflicts(slots)", "    doubled = slot_conflicts(dict(slots))"),
                         ("return [(a, syms) for a, syms in found if any(", "return [(a, syms) for a, syms in found if all(")):
            self.assertEqual(base, self.key((old, new), "name_check.py"), new)        # the report, after writing

    def test_the_report_name_check_leaves_out_runs_after_the_collection(self):
        _sha, files, problems, taken, mine = name_check.own_key()
        self.assertEqual(problems, [])
        self.assertFalse(check._reach(taken, check._binds(check._parse(
            Path(check.__file__).read_text(encoding="utf-8")).body)) & (check.POST_DIFF | {"run"}))
        here = Path(name_check.__file__).resolve()
        self.assertEqual(mine, {here: (name_check.REPORT, frozenset({"main"}))})
        # what main watches while it collects: the report, check.py's verdicts, and no module this key holds whole (a
        # module check.py's key only imports, equiv_test, is one here: changed_since reaches it)
        left: dict = {}
        self.key(left=left)
        self.assertEqual(left[here], (name_check.REPORT, frozenset({"main"})))
        self.assertEqual(left[Path(check.__file__).resolve()][0], check.POST_DIFF)
        self.assertFalse(set(left) & set(files))
        self.assertIn((name_check.ROOT / "tools" / "equiv_test.py").resolve(), files)

    def test_the_key_follows_what_another_module_held_reaches_by_no_name(self):
        # Review of #1278 (finding 2), applied here: a module this key holds that reaches code through a namespace or
        # by a string makes it leave nothing out of name_check, unless the statement is the one reviewed (REVIEWED)
        report = ("    doubled = slot_conflicts(slots)", "    doubled = slot_conflicts(dict(slots))")
        base = self.key()
        self.assertEqual(base, self.key(report, "name_check.py"))
        for of, old, new in (
                ("equiv_audit.py", "def installed_packages() -> str:\n",               # a reviewed statement edited
                 "def installed_packages() -> str:\n    import importlib\n    importlib.import_module('name_check')\n"),
                ("equiv_audit.py", "def file_sha256(path: Path) -> str:\n",              # a use elsewhere
                 "def file_sha256(path: Path) -> str:\n    import sys as system\n    system.modules.get('x')\n"),
                ("dread/vtable_addresses.py", "\nimport ",                               # a frame's globals
                 "\nimport inspect\nX = inspect.currentframe().f_back\nimport ")):
            with _code.edited({(name_check.ROOT / "tools" / of).resolve(): (old, new)}):
                problems = name_check.own_key()[2]
            self.assertTrue(any(p.startswith(f"{of}: ") and p.endswith("so nothing is left out of name_check")
                                for p in problems), (of, problems))
        # (and the report's edit, with one of them, changes the key)
        edit = ("def file_sha256(path: Path) -> str:\n",
                "def file_sha256(path: Path) -> str:\n    import builtins\n    builtins.globals()\n")
        audit, here = (name_check.ROOT / "tools" / "equiv_audit.py").resolve(), Path(name_check.__file__).resolve()

        def key_with(*edits) -> str:
            with mock.patch.object(check, "sources", lambda: []), \
                    mock.patch.object(check, "load_csv", lambda: ({}, None)), \
                    mock.patch.object(check, "diff_inputs", lambda version, rows, no_reloc: "inputs"), \
                    mock.patch.object(check, "names_digest", lambda rows: "names"), \
                    mock.patch.object(check, "_diff_source", None), _code.edited(dict(edits)):
                return name_check.collection_key("2.1.0")
        self.assertNotEqual(key_with((audit, edit)), key_with((audit, edit), (here, report)))
        # a reviewed statement as reviewed leaves the report out
        self.assertEqual(name_check.own_key()[2], [])

    def test_gen_takes_the_collection_or_collects(self):
        import gen_vtable_addresses as gen
        refs = {"A": [(A, f"src/f{i}.cpp", 0x7100000000 + i) for i in range(3)]}
        row = {"class": "A", "address": "0x7101a1b540", "functions": 3, "files": 3, "references": 3, "slots": 4,
               "checked": "shape"}

        class Original:
            sizes: dict = {}

            def __init__(self, version):
                pass
        with tempfile.TemporaryDirectory() as d:
            path = Path(d) / "vtable_addresses.csv"
            (Path(d) / "class_methods.csv").write_text("class,kind,declaration,address\n", encoding="utf-8")
            collected = mock.Mock(return_value=({("", "_ZTV1A"): refs["A"]}, {"_ZTV1A": "vtable for A"}, None))
            with contextlib.redirect_stdout(io.StringIO()), \
                    mock.patch.object(va, "PATH", path), mock.patch.object(gen, "DATA", Path(d)), \
                    mock.patch.object(asmdiff, "Original", Original), \
                    mock.patch.object(check, "load_csv", lambda: ({}, None)), \
                    mock.patch.object(va, "table_test", lambda *a: good_table), \
                    mock.patch.object(name_check, "collect", collected):
                with mock.patch.object(name_check, "read_vtables", lambda version: refs):
                    path.write_text(va.text([row]), encoding="utf-8")
                    self.assertEqual(gen.main(["--version", "2.1.0", "--check"]), 0)
                    path.write_text(va.text([dict(row, references=4)]), encoding="utf-8")
                    self.assertEqual(gen.main(["--version", "2.1.0", "--check"]), 0)   # a count alone
                    path.write_text(va.text([dict(row, address="0x7101a1b2e0")]), encoding="utf-8")
                    self.assertEqual(gen.main(["--version", "2.1.0", "--check"]), 1)
                    collected.assert_not_called()
                with mock.patch.object(name_check, "read_vtables", lambda version: None):
                    path.write_text(va.text([row]), encoding="utf-8")
                    self.assertEqual(gen.main(["--version", "2.1.0", "--check"]), 0)
                    self.assertIs(collected.call_args.kwargs["only"], name_check.is_vtable)


class Wiring(unittest.TestCase):
    """The regeneration runs in the self-hosted check job on every run, after the build check whose objects it reads
    and after name_check, whose collection it reads, and a change to the tool runs that job (DECOMP_PATHS); the form
    is part of it (no separate step in the policy job); the classes' check runs on the nightly and manual runs."""
    def test_the_checks_run_in_ci(self):
        import re
        from tools.tests import test_decomp_paths as dp
        from tools.tests import test_workflow_triggers as wt
        wf = Path(__file__).resolve().parents[2] / ".github" / "workflows"
        policy = (wf / "policy.yml").read_text(encoding="utf-8")
        self.assertNotIn("--check-form", policy)
        local = (wf / "check-local.yml").read_text(encoding="utf-8")
        build = local.index("tools/check.py --version 2.1.0 --update")
        names = local.index("tools/name_check.py --version 2.1.0 --strict")
        regen = local.index("tools/gen_vtable_addresses.py --version 2.1.0 --check")
        self.assertLess(build, names)
        self.assertLess(names, regen)
        self.assertTrue(re.search(dp.decomp_paths(local), "tools/gen_vtable_addresses.py"))
        conds = wt.step_conditions(local)
        self.assertEqual(conds["Vtable classes (tools/gen_vtable_classes.py --check)"],
                         "github.event_name == 'schedule' || github.event_name == 'workflow_dispatch'")
        self.assertEqual(conds["Vtable addresses (tools/gen_vtable_addresses.py --check)"], "")


if __name__ == "__main__":
    unittest.main()
