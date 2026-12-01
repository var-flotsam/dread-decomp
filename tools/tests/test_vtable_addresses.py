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


if __name__ == "__main__":
    unittest.main()
