"""What a reference counted as checked proves (the second review, 2026-12-08: R2-14 and the matching half of R2-16).

R2-14: a tag (`<Tag>_fn_<addr>`) gives an address to one function only (check.tag_conflicts); a GOT reference is
read through a cell inside the original's GOT, and a plain address into the GOT is a mismatch
(asmdiff.Original.got_bounds, check_relocs); a string literal, constant or object our object defines lies in the
same kind of memory as the original's (asmdiff.REGIONS); tools/name_check.py --strict: one target, one GOT slot.
R2-16: a static's initial value is compared with the original's (asmdiff.compare_static, check.static_values).

No game data: every "original" is a few instruction words and bytes written here.
"""

import contextlib
import io
import struct
import types
import unittest
from collections import Counter
from pathlib import Path
from unittest import mock

from tools.tests import _path  # noqa: F401

try:
    import asmdiff
    import check
    import name_check
except ImportError:  # pyelftools missing
    asmdiff = None

FN = 0x7100001000
PAGE = 0x7101000000          # the page the function's adrp points at
GOT = (PAGE, PAGE + 0x100)   # the fake original's .got
TARGET = 0x7101500000        # an object of the original, in writable data
ADRP_X8 = 0x90000008 | (((PAGE >> 12) - (FN >> 12)) & 3) << 29 | (((PAGE >> 12) - (FN >> 12)) >> 2) << 5
LDR_X8_8 = 0xF9400508        # ldr x8, [x8, #8]
ADD_X8_8 = 0x91002108        # add x8, x8, #8
RET = 0xD65F03C0


class Original:
    """A function at FN; `cells` maps an address to what its relocated 8-byte cell holds; `memory` maps an
    address to bytes; `parts` lists (start, end, region)."""

    def __init__(self, words, cells=None, memory=None, parts=(), got=GOT):
        self.code = struct.pack(f"<{len(words)}I", *words)
        self.sizes = {FN: len(self.code)}
        self.cells, self.memory, self.parts, self.got = cells or {}, memory or {}, parts, got

    def function(self, address):
        return self.code

    def plt_import(self, address):
        return None

    def got_slot(self, slot):
        return self.cells.get(slot), None

    def in_got(self, address):
        return self.got[0] <= address < self.got[1]

    def got_cell(self, slot):
        return self.got_slot(slot) if self.in_got(slot) else (None, None)

    def region(self, address, size=1):
        return next((p for lo, hi, p in self.parts if lo <= address and address + size <= hi), None)

    def data_at(self, address, size):
        for at, data in self.memory.items():
            if at <= address and address + size <= at + len(data):
                return data[address - at:address - at + size]
        return None


def report(original, relocs):
    res = asmdiff.FunctionResult("fn_7100001000", FN, len(original.code), len(original.code), relocs=relocs)
    return asmdiff.check_relocs(res, original, asmdiff.default_resolve)


def kinds(rep):
    return [m.kind for m in rep.mismatches]


@unittest.skipIf(asmdiff is None, "pyelftools not installed")
class GotReferences(unittest.TestCase):
    GOT_RELOCS = {0: asmdiff.ObjReloc(asmdiff.GOT_PAGE, "g_unk_7101500000", 0) if asmdiff else None,
                  4: asmdiff.ObjReloc(asmdiff.GOT_LO12, "g_unk_7101500000", 0) if asmdiff else None}

    def test_a_slot_inside_the_got_is_checked(self):
        rep = report(Original([ADRP_X8, LDR_X8_8, RET], cells={PAGE + 8: TARGET}), self.GOT_RELOCS)
        self.assertEqual((rep.checked["got"], rep.mismatches), (1, []))
        self.assertEqual(rep.got_slots, [(PAGE + 8, TARGET)])

    def test_a_pointer_variable_outside_the_got_is_a_mismatch(self):
        # the original reads the object through a pointer variable that holds its address: the same content as a
        # slot, another cell
        original = Original([ADRP_X8, LDR_X8_8, RET], cells={PAGE + 8: TARGET}, got=(PAGE + 0x1000, PAGE + 0x1100))
        rep = report(original, self.GOT_RELOCS)
        self.assertEqual(kinds(rep), ["got"])
        self.assertIn("not in its GOT", asmdiff.format_mismatch(rep.mismatches[0]))

    def test_a_plain_address_into_the_got_is_a_mismatch(self):
        # the mirror: a plain reference (adrp + add) whose target lies inside the GOT
        relocs = {0: asmdiff.ObjReloc(275, "g_unk_7101000008", 0), 4: asmdiff.ObjReloc(277, "g_unk_7101000008", 0)}
        rep = report(Original([ADRP_X8, ADD_X8_8, RET]), relocs)
        self.assertEqual(kinds(rep), ["got-direct"])
        # (the control: the same reference outside the GOT is checked)
        rep = report(Original([ADRP_X8, ADD_X8_8, RET], got=(PAGE + 0x1000, PAGE + 0x1100)), relocs)
        self.assertEqual((rep.checked["adrp+lo12"], rep.mismatches), (1, []))

    def test_an_unpaired_half_into_the_got_is_a_mismatch(self):
        # only the page (the low bits were folded into a later load), or only the low bits (the page was hoisted)
        for relocs in ({0: asmdiff.ObjReloc(275, "g_unk_7101000008", 0)},
                       {4: asmdiff.ObjReloc(277, "g_unk_7101000008", 0)}):
            self.assertEqual(kinds(report(Original([ADRP_X8, ADD_X8_8, RET]), relocs)), ["got-direct"])
        rep = report(Original([ADRP_X8, ADD_X8_8, RET], got=(PAGE + 0x1000, PAGE + 0x1100)),
                     {0: asmdiff.ObjReloc(275, "g_unk_7101000008", 0)})
        self.assertEqual((rep.checked["adrp"], rep.mismatches), (1, []))   # (the control, outside the GOT)

    def test_one_target_one_slot(self):
        self.assertEqual(name_check.slot_conflicts({TARGET: {PAGE + 8}, "import": {PAGE + 16}}), [])
        self.assertEqual(name_check.slot_conflicts({TARGET: {PAGE + 8, PAGE + 0x2000}}),
                         [(TARGET, [PAGE + 8, PAGE + 0x2000])])

    def test_an_unrecorded_second_slot_fails(self):
        # issue #1172: --strict fails a target read through two cells unless exactly those cells are recorded
        doubled = [(TARGET, [PAGE + 8, PAGE + 0x2000])]
        self.assertEqual(name_check.slot_failures(doubled, {}), doubled)
        self.assertEqual(name_check.slot_failures(doubled, {TARGET: (frozenset({PAGE + 8, PAGE + 0x2000}), "x")}), [])
        self.assertEqual(name_check.slot_failures(doubled, {TARGET: (frozenset({PAGE + 8, PAGE + 0x10}), "x")}), doubled)
        # the five the original has (recorded 2026-12-14) pass as recorded
        known = [(t, sorted(cells)) for t, (cells, _why) in name_check.KNOWN_GOT_SLOTS.items()]
        self.assertEqual(len(known), 5)
        self.assertEqual(name_check.slot_failures(known), [])

    def test_strict_fails_on_an_unrecorded_slot(self):
        def collect(version, only=None, slots=None, regions=None, vtables=None, diffing=None, objects=None):
            slots[TARGET] = {PAGE + 8, PAGE + 0x2000}
            return {}, {}, lambda a: None
        out = io.StringIO()
        written = mock.Mock()   # (the vtable references main leaves for gen_vtable_addresses: none here)
        with mock.patch.object(name_check, "collect", collect), \
                mock.patch.object(check, "load_csv", lambda: ({}, [])), \
                mock.patch.object(check, "load_diffing", lambda version, rows, no_reloc: "diffing"), \
                mock.patch.object(name_check, "collection_key", lambda version, diffing, rows, objects=None: "key"), \
                mock.patch.object(name_check, "write_vtables", written), \
                mock.patch("sys.argv", ["name_check.py", "--version", "9.9.9", "--strict"]), \
                contextlib.redirect_stdout(out):
            self.assertEqual(name_check.main(), 1)
        self.assertIn(f"GOT-SLOTS  {TARGET:#x}", out.getvalue())
        written.assert_called_once_with("9.9.9", "key", {})


@unittest.skipIf(asmdiff is None, "pyelftools not installed")
class Bounds(unittest.TestCase):
    def original(self, recorded):
        img = types.SimpleNamespace(mod=types.SimpleNamespace(dyn={2: 24, 3: 0x1000}),
                                    relocs={0x1020: 0, 0x1028: 0, 0x1030: 0})   # .got: 0x1020 (3 + 1 cells on)
        o = types.SimpleNamespace(img=img, version="9.9.9", module="main")
        with mock.patch.object(asmdiff, "read_got_bounds", return_value=recorded):
            return asmdiff.Original.got_bounds(o)

    def test_the_record_agrees_with_the_dynamic_section(self):
        b = asmdiff.BASE
        self.assertEqual(self.original({("9.9.9", "main"): (b + 0x1020, b + 0x1030, b + 0x1038)}),
                         (b + 0x1020, b + 0x1030))

    def test_a_record_that_disagrees_or_none_stops(self):
        b = asmdiff.BASE
        for recorded in ({}, {("9.9.9", "main"): (b + 0x1028, b + 0x1030, b + 0x1038)},
                         {("9.9.9", "main"): (b + 0x1020, b + 0x1040, b + 0x1038)}):
            with self.assertRaises(SystemExit):
                self.original(recorded)


@unittest.skipIf(asmdiff is None, "pyelftools not installed")
class Regions(unittest.TestCase):
    STRING = {0: asmdiff.ObjReloc(275, ".rodata.str1.1", 0, section=True, data=b"hi\0") if asmdiff else None,
              4: asmdiff.ObjReloc(277, ".rodata.str1.1", 0, section=True, data=b"hi\0") if asmdiff else None}

    def test_a_literal_for_a_writable_array_is_a_mismatch(self):
        rep = report(Original([ADRP_X8, ADD_X8_8, RET], memory={PAGE + 8: b"hi\0"},
                              parts=[(PAGE, PAGE + 0x100, "data")], got=(0, 0)), self.STRING)
        self.assertEqual(kinds(rep), ["string"])
        self.assertIn("the original's is in data", asmdiff.format_mismatch(rep.mismatches[0]))
        rep = report(Original([ADRP_X8, ADD_X8_8, RET], memory={PAGE + 8: b"hi\0"},
                              parts=[(PAGE, PAGE + 0x100, "rodata")], got=(0, 0)), self.STRING)
        self.assertEqual((rep.checked["string"], rep.mismatches), (1, []))

    def test_an_object_we_define_lies_in_the_same_kind_of_memory(self):
        def relocs(home):
            return {0: asmdiff.ObjReloc(275, "g_unk_7101000008", 0, home=home),
                    4: asmdiff.ObjReloc(277, "g_unk_7101000008", 0, home=home)}
        original = Original([ADRP_X8, ADD_X8_8, RET], parts=[(PAGE, PAGE + 0x100, "bss")], got=(0, 0))
        self.assertEqual(kinds(report(original, relocs("data"))), ["adrp+lo12"])
        self.assertEqual(report(original, relocs("bss")).checked["adrp+lo12"], 1)
        self.assertEqual(report(original, relocs("")).checked["adrp+lo12"], 1)   # (one we only refer to)

    def test_a_relocated_read_only_table_lies_in_the_writable_segment(self):
        # .data.rel.ro is relocated; the original's read-only segment holds no relocation at all
        def relocs(home):
            return {0: asmdiff.ObjReloc(275, "g_unk_7101000008", 0, home=home),
                    4: asmdiff.ObjReloc(277, "g_unk_7101000008", 0, home=home)}
        for part, ok in (("data", True), ("rodata", False)):
            original = Original([ADRP_X8, ADD_X8_8, RET], parts=[(PAGE, PAGE + 0x100, part)], got=(0, 0))
            self.assertEqual(kinds(report(original, relocs("relro"))), [] if ok else ["adrp+lo12"])


@unittest.skipIf(asmdiff is None, "pyelftools not installed")
class StaticValues(unittest.TestCase):
    """The review's pair: the original's `static u32 s = 5`, ours `= 7`."""
    AT = TARGET

    def original(self, value=5, part="data"):
        return Original([RET], cells={self.AT + 8: 0x7101600000}, memory={self.AT: struct.pack("<IIQ", value, 0, 0)},
                        parts=[(self.AT, self.AT + 0x100, part)])

    def test_five_against_seven(self):
        ours = asmdiff.ObjStatic("data", struct.pack("<I", 7), {})
        self.assertIn("initial bytes differ", asmdiff.compare_static(ours, self.original(), self.AT, lambda s: None))
        ours = asmdiff.ObjStatic("data", struct.pack("<I", 5), {})
        self.assertIsNone(asmdiff.compare_static(ours, self.original(), self.AT, lambda s: None))

    def test_zero_filled_needs_the_original_zero_filled(self):
        ours = asmdiff.ObjStatic("bss", bytes(4), {})
        self.assertIsNone(asmdiff.compare_static(ours, self.original(part="bss"), self.AT, lambda s: None))
        self.assertIn("the original's in data", asmdiff.compare_static(ours, self.original(), self.AT, lambda s: None))

    def test_relocated_fields_are_compared_by_target(self):
        field = asmdiff.ObjReloc(257, "g_unk_7101600000", 0)
        ours = asmdiff.ObjStatic("data", bytes(16), {8: field})
        resolve = asmdiff.default_resolve
        self.assertIsNone(asmdiff.compare_static(ours, self.original(value=0), self.AT, resolve))
        other = asmdiff.ObjStatic("data", bytes(16), {8: asmdiff.ObjReloc(257, "g_unk_7101700000", 0)})
        self.assertIn("names 0x7101700000", asmdiff.compare_static(other, self.original(value=0), self.AT, resolve))
        unknown = asmdiff.ObjStatic("data", bytes(16), {8: asmdiff.ObjReloc(257, "somewhere", 0)})
        self.assertIn("nothing gives", asmdiff.compare_static(unknown, self.original(value=0), self.AT, resolve))

    def test_a_differing_value_demotes_the_function(self):
        var = "_ZZ6Helperv1s"
        relocs = {0: asmdiff.ObjReloc(275, var, 0, bind="local"), 4: asmdiff.ObjReloc(277, var, 0, bind="local")}
        diffs = [asmdiff.FunctionResult("_Z6Helperv", FN, 12, 12, relocs=relocs)]

        def reports():
            return {0: asmdiff.RelocReport(checked=Counter(), unchecked=Counter(unresolved=1),
                                           unresolved=[(var, "address")], owned=[(0, var, "address", self.AT)])}
        bad = reports()
        counts = check.static_values(diffs, bad, {var: asmdiff.ObjStatic("data", struct.pack("<I", 7), {})},
                                     self.original(), lambda s: None, {})
        self.assertEqual(counts, {0: [1, 1]})   # (one compared, one differed: check.py's summary line)
        self.assertEqual([m.kind for m in bad[0].mismatches], ["static-value"])
        self.assertEqual((bad[0].unresolved, bad[0].unchecked["unresolved"]), ([], 0))
        good = reports()
        counts = check.static_values(diffs, good, {var: asmdiff.ObjStatic("data", struct.pack("<I", 5), {})},
                                     self.original(), lambda s: None, {})
        self.assertEqual(counts, {0: [1, 0]})
        self.assertEqual(good[0].mismatches, [])


@unittest.skipIf(asmdiff is None, "pyelftools not installed")
class Tags(unittest.TestCase):
    ROOT = check.ROOT if asmdiff else Path(".")

    def entries(self, *rows):
        return [(self.ROOT / "src" / f, e) for f, e in rows]

    def test_symbol_match_says_whether_a_tag_gave_the_address(self):
        self.assertEqual(asmdiff.symbol_match("_Z13fn_7100001000v"), (FN, False))
        self.assertEqual(asmdiff.symbol_match("_ZN17Unk_fn_7100001000C1Ev"), (FN, True))
        self.assertEqual(asmdiff.symbol_match("_ZN17Unk_fn_71000010003fooEv"), (FN, True))

    def test_an_exact_fn_name_that_is_not_the_own_last_name_is_a_tag(self):
        # a scope fn_X::foo(), a lambda inside fn_X: the identifier is exactly fn_<addr>, the function is another
        self.assertEqual(asmdiff.tagged_by_name("_ZN13fn_71000010003fooEv", "fn_7100001000::foo()"), (FN, True))
        self.assertEqual(asmdiff.tagged_by_name(
            "_ZZ13fn_7100001000vENK3$_0clEv", "fn_7100001000()::$_0::operator()() const"), (FN, True))
        self.assertEqual(asmdiff.tagged_by_name("_Z13fn_7100001000Pc", "fn_7100001000(char*)"), (FN, False))
        self.assertEqual(asmdiff.tagged_by_name("_ZN6callee13fn_7100001000Ev", "callee::fn_7100001000()"),
                         (FN, False))
        self.assertEqual(asmdiff.tagged_by_name("fn_7100001000", "fn_7100001000"), (FN, False))
        # a pointer to fn_X as a template argument: symbol_match takes no fn_<addr> inside template arguments, so
        # neither a definition nor a reference of it reaches X (review of #1213)
        tmpl = "Iter<&fn_7100001000(void*)>::Advance()"
        self.assertIsNone(asmdiff.tagged_by_name("_ZN4IterIXadL_Z13fn_7100001000PvEEE7AdvanceEv", tmpl))
        self.assertIsNone(asmdiff.tagged_by_name("_ZN4IterIXadL_Z13fn_7100001000PvEEE7AdvanceEv", tmpl,
                                                 reference=True))
        self.assertIsNone(asmdiff.target_resolver({"s": tmpl}, {})("s"))
        res = asmdiff.FunctionResult("_ZN13fn_71000010003fooEv", FN, 4, 4)
        self.assertEqual(check.tag_names(res, {"_ZN13fn_71000010003fooEv": "fn_7100001000::foo()"}),
                         ("fn_7100001000::foo()", []))

    def test_a_second_member_of_a_class_named_for_its_constructor_fails(self):
        ctor = {"address": FN, "name": "Unk_fn_7100001000::Unk_fn_7100001000", "tag": "Unk_fn_7100001000::Unk_fn_7100001000()"}
        member = {"address": FN, "name": "Unk_fn_7100001000::foo", "tag": "Unk_fn_7100001000::foo()"}
        found = check.tag_conflicts(self.entries(("a.cpp", ctor), ("a.cpp", member)), [])
        self.assertEqual(list(found), [FN])
        # a reference counts too, and so does a definition by its own name at that address
        ref = {"address": 0x7100002000, "name": "g", "tag": None,
               "tag_refs": [["Unk_fn_7100001000::foo()", FN]]}
        self.assertEqual(list(check.tag_conflicts(self.entries(("a.cpp", ctor), ("b.cpp", ref)), [])), [FN])
        own = {"address": FN, "name": "fn_7100001000", "full": "fn_7100001000(char*)", "tag": None}
        self.assertEqual(list(check.tag_conflicts(self.entries(("a.cpp", ctor), ("b.cpp", own)), [])), [FN])

    def test_one_function_under_one_tag_passes(self):
        # the constructor's two variants are one name; a reference to it from elsewhere is the same function
        ctor = {"address": FN, "name": "X", "tag": "Unk_fn_7100001000::Unk_fn_7100001000()"}
        ref = {"address": 0x7100002000, "name": "g", "tag": None,
               "tag_refs": [["Unk_fn_7100001000::Unk_fn_7100001000()", FN]]}
        self.assertEqual(check.tag_conflicts(self.entries(("a.cpp", ctor), ("a.cpp", dict(ctor)), ("b.cpp", ref)),
                                             []), {})

    def test_a_recorded_share_passes_only_as_recorded(self):
        address = 0x7100005000   # a made-up share: none is recorded today
        names = frozenset({"C::C<UnkRefl_fn_7100005000>(UnkRefl_fn_7100005000*)", "C::C<D::refl_Description>(D*)"})
        with mock.patch.dict(check.KNOWN_TAG_SHARES, {address: (names, "made up")}):
            uses = [(n, "x.cpp") for n in sorted(names)]
            self.assertIsNotNone(check.known_tag_share(address, uses))
            self.assertIsNone(check.known_tag_share(address, uses + [("another()", "y.cpp")]))
            self.assertIsNone(check.known_tag_share(FN, uses))

    def test_the_identification_samples_are_left_out(self):
        ctor = {"address": FN, "name": "X", "tag": "Unk_fn_7100001000::Unk_fn_7100001000()"}
        own = {"address": FN, "name": "fn_7100001000", "tag": None}
        samples = [self.ROOT / "src" / "flag_id"]
        self.assertEqual(check.tag_conflicts(self.entries(("flag_id/a.cpp", ctor), ("b.cpp", own)), samples), {})


if __name__ == "__main__":
    unittest.main()
