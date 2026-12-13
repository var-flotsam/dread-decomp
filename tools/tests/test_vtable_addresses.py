"""Vtable addresses by agreement (tools/dread/vtable_addresses.py, tools/gen_vtable_addresses.py) and check.py's use
of them: a class is recorded only when all its references agree, from enough files, on a table no other class
claims; once recorded, a reference that names the wrong class's table is a mismatch. No game data or compiler."""

import struct
import tempfile
import unittest
from pathlib import Path
from unittest import mock

from tools.tests import _path  # noqa: F401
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


class Form(unittest.TestCase):
    """--check-form (the policy job, no dump): the file is what the tool writes, in its form."""
    def good(self):
        return va.text([ROW, dict(ROW, **{"class": "B", "address": "0x7101a1b2e0", "checked": "shape+class_methods vtable+slot 2"})])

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

    def test_main_check_form(self):
        import gen_vtable_addresses as gen
        with tempfile.TemporaryDirectory() as d:
            path = Path(d) / "vtable_addresses.csv"
            path.write_text(self.good(), encoding="utf-8")
            with mock.patch.object(va, "PATH", path), mock.patch.object(gen, "DATA", Path(d)):
                self.assertEqual(gen.main(["--check-form"]), 0)
                path.write_text(self.good().replace("shape+", "Shape+"), encoding="utf-8")
                self.assertEqual(gen.main(["--check-form"]), 1)


class Stale(unittest.TestCase):
    """--check (the self-hosted check job, the gate): a regeneration that differs in any column fails; stale() names
    a difference in the counts alone apart (the review of #1240: a count-only hand edit must fail)."""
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

    def test_check_fails_on_any_difference(self):
        text = va.text([ROW])
        self.assertEqual(va.check_problems(text, [ROW]), [])
        for change in ({"functions": 5}, {"files": 4}, {"references": 9}, {"address": "0x7101a1b600"}):
            self.assertTrue(va.check_problems(text, [dict(ROW, **change)]), change)
        self.assertTrue(va.check_problems(text.replace("\n", "\r\n"), [ROW]))   # the text itself
        self.assertTrue(va.check_problems("", [ROW]))                              # no file
        self.assertTrue(va.check_problems(text, []))

    def test_added_removed_or_changed_fails(self):
        b = dict(ROW, **{"class": "B", "address": "0x7101a1b2e0"})
        self.assertIn("ADDED", va.stale(self.committed(), [ROW, b])[0][0])
        self.assertIn("REMOVED", va.stale(self.committed(), [])[0][0])
        for change in ({"address": "0x7101a1b600"}, {"slots": 9}, {"checked": "shape+slot 1"}):
            fail, _ = va.stale(self.committed(), [dict(ROW, **change)])
            self.assertEqual(len(fail), 1, change)
            self.assertIn("CHANGED", fail[0])


class Wiring(unittest.TestCase):
    """The form check runs in the policy job; the regeneration in the self-hosted check job, after the build check whose
    objects it reads, and a change to the tool runs that job (DECOMP_PATHS)."""
    def test_both_checks_run_in_ci(self):
        import re
        from tools.tests import test_decomp_paths as dp
        wf = Path(__file__).resolve().parents[2] / ".github" / "workflows"
        policy = (wf / "policy.yml").read_text(encoding="utf-8")
        self.assertIn("run: python tools/gen_vtable_addresses.py --check-form", policy)
        local = (wf / "check-local.yml").read_text(encoding="utf-8")
        build = local.index("tools/check.py --version 2.1.0 --update")
        regen = local.index("tools/gen_vtable_addresses.py --version 2.1.0 --check")
        self.assertLess(build, regen)
        self.assertTrue(re.search(dp.decomp_paths(local), "tools/gen_vtable_addresses.py"))


if __name__ == "__main__":
    unittest.main()
