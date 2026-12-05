"""check.py's resolution of an inline constructor's or destructor's out-of-line copy (tools/dread/special_copies.py,
check.verified_copies): a reference resolves to the recorded function only when that function is matched under the
recorded name and the object's own copy matches it, relocations included; every reference is then compared with the
original's target. Hand-assembled objects and a made-up original; no game data."""

import struct
import tempfile
import unittest
from pathlib import Path
from unittest import mock

from tools.tests import _path  # noqa: F401
from dread import special_copies

try:
    import asmdiff
    import check
except ImportError:  # pyelftools missing
    asmdiff = check = None

DTOR = "_ZN4test4CFooD2Ev"           # test::CFoo::~CFoo(), base-object destructor
OTHER = "_ZN4test4CBarD2Ev"          # test::CBar::~CBar(), not recorded
USER, COPY, CALLEE = 0x7100000100, 0x7100000500, 0x7100000900
SLOT = 0x7101000008
FULL = {DTOR: "test::CFoo::~CFoo()", OTHER: "test::CBar::~CBar()", "fn_7100000100": "fn_7100000100",
        "fn_7100000900": "fn_7100000900", "Unknown_Callee": "Unknown_Callee"}
RECORDED = {DTOR: (COPY, "CFoo_Destroy")}
BY_NAME = {"CFoo_Destroy": [COPY], "fn_7100000100": [USER]}


def got_user(symbol: str) -> "asmdiff.ObjFunction":
    """fn_7100000100: adrp x8 / ldr x8, [x8, #got_lo12] of `symbol`, then ret."""
    relocs = {0: asmdiff.ObjReloc(asmdiff.GOT_PAGE, symbol, 0, bind="weak"),
              4: asmdiff.ObjReloc(asmdiff.GOT_LO12, symbol, 0, bind="weak")}
    return asmdiff.ObjFunction("fn_7100000100", struct.pack("<3I", 0x90000008, 0xF9400108, 0xD65F03C0), relocs)


def copy(symbol: str = DTOR, callee: str = "fn_7100000900", tail: int = 0xD65F03C0) -> "asmdiff.ObjFunction":
    """The object's weak copy: bl `callee`, then `tail` (ret)."""
    return asmdiff.ObjFunction(symbol, struct.pack("<2I", 0x94000000, tail),
                               {0: asmdiff.ObjReloc(asmdiff.CALL26, callee, 0, bind="undefined")})


class Original:
    """fn_7100000100 loading the GOT slot at SLOT, whose RELATIVE target is `slot_target`; the function at COPY calls
    CALLEE and returns."""

    def __init__(self, slot_target: int | None = COPY, slot_import: str | None = None, call_target: int | None = None):
        delta = (SLOT >> 12) - (USER >> 12)
        adrp = 0x90000008 | (delta & 3) << 29 | (delta >> 2) << 5
        user = (struct.pack("<3I", adrp, 0xF9400508, 0xD65F03C0) if call_target is None else
                struct.pack("<2I", 0x94000000 | ((call_target - USER) // 4) & 0x3FFFFFF, 0xD65F03C0))
        self.code = {USER: user, COPY: struct.pack("<2I", 0x94000000 | (CALLEE - COPY) // 4, 0xD65F03C0)}
        self.sizes = {a: len(c) for a, c in self.code.items()}
        self.slot = (slot_target, slot_import)

    def function(self, address: int) -> bytes:
        return self.code[address]

    def got_slot(self, slot: int):
        return self.slot if slot == SLOT else (None, None)

    def plt_import(self, address: int):
        return None


class NoLabels:
    def lookup(self, symbol, demangled, source):
        return None, "no declaration names its address"


@unittest.skipIf(asmdiff is None, "pyelftools not installed")
class Resolution(unittest.TestCase):
    def run_check(self, functions, original=None, recorded=RECORDED, status="O", by_name=BY_NAME,
                  defined=("fn_7100000100",)):
        """The user function's relocation report, as check.py makes it (diff_with_targets, check_relocs)."""
        original = original or Original()
        with mock.patch.object(special_copies, "rows", return_value=recorded), \
                mock.patch.object(special_copies, "status", side_effect=lambda a: status), \
                mock.patch.object(check, "labels", return_value=NoLabels()):
            diffs, _names, _full, targets = check.diff_with_targets(functions, original, by_name, dict(FULL))
        self.assertEqual([d.symbol for d in diffs], list(defined))   # the copy is never a definition
        res = diffs[0]
        self.assertTrue(res.bytes_match)
        return asmdiff.check_relocs(res, original, targets)

    def test_reference_verifies_when_the_slot_holds_the_function(self):
        rep = self.run_check([got_user(DTOR), copy()])
        self.assertEqual((rep.checked["got"], rep.unchecked["unresolved"], rep.mismatches), (1, 0, []))

    def test_another_address_in_the_slot_fails(self):
        rep = self.run_check([got_user(DTOR), copy()], Original(slot_target=0x7100000600))
        self.assertEqual([(m.kind, m.expected, m.actual) for m in rep.mismatches], [("got", COPY, 0x7100000600)])
        self.assertEqual(rep.checked["got"], 0)

    def test_an_import_or_an_unknown_slot_fails(self):
        for slot in ((None, "_ZN4test4CFooD2Ev"), (None, None)):
            rep = self.run_check([got_user(DTOR), copy()], Original(*slot))
            self.assertEqual([(m.kind, m.expected, m.actual) for m in rep.mismatches], [("got", COPY, None)], slot)
            self.assertEqual(rep.checked["got"], 0)

    def test_a_call_is_compared_with_the_originals_branch_target(self):
        user = asmdiff.ObjFunction("fn_7100000100", struct.pack("<2I", 0x94000000, 0xD65F03C0),
                                   {0: asmdiff.ObjReloc(asmdiff.CALL26, DTOR, 0, bind="weak")})
        rep = self.run_check([user, copy()], Original(call_target=COPY))
        self.assertEqual((rep.checked["call26"], rep.unchecked["unresolved"], rep.mismatches), (1, 0, []))
        rep = self.run_check([user, copy()], Original(call_target=0x7100000600))
        self.assertEqual([(m.kind, m.expected, m.actual) for m in rep.mismatches], [("call26", COPY, 0x7100000600)])

    def test_an_object_defining_the_function_and_the_copy_maps_the_function_only(self):
        source = copy("fn_7100000500")   # the recorded function's own source, in the same object
        rep = self.run_check([got_user(DTOR), source, copy()], defined=("fn_7100000100", "fn_7100000500"))
        self.assertEqual((rep.checked["got"], rep.unchecked["unresolved"], rep.mismatches), (1, 0, []))

    def test_an_unknown_destructor_stays_unchecked(self):
        rep = self.run_check([got_user(OTHER), copy(OTHER)])
        self.assertEqual((rep.checked["got"], rep.unchecked["unresolved"], rep.mismatches), (0, 1, []))
        self.assertEqual(rep.unresolved, [(OTHER, "got")])

    def test_a_function_not_matched_stays_unchecked(self):
        for status in ("W", "m", None):
            rep = self.run_check([got_user(DTOR), copy()], status=status)
            self.assertEqual((rep.unchecked["unresolved"], rep.mismatches), (1, []), status)

    def test_a_name_data_functions_does_not_give_that_address_stays_unchecked(self):
        for by_name in ({"CFoo_Destroy": [0x7100000600], "fn_7100000100": [USER]},
                        {"CFoo_Destroy": [COPY, 0x7100000600], "fn_7100000100": [USER]},
                        {"fn_7100000100": [USER]}):
            rep = self.run_check([got_user(DTOR), copy()], by_name=by_name)
            self.assertEqual((rep.unchecked["unresolved"], rep.mismatches), (1, []), by_name)

    def test_without_the_objects_own_copy_it_stays_unchecked(self):
        rep = self.run_check([got_user(DTOR)])
        self.assertEqual((rep.unchecked["unresolved"], rep.mismatches), (1, []))

    def test_a_copy_that_differs_from_the_function_stays_unchecked(self):
        rep = self.run_check([got_user(DTOR), copy(tail=0xD503201F)])   # nop where the function returns
        self.assertEqual((rep.unchecked["unresolved"], rep.mismatches), (1, []))

    def test_a_copy_with_an_unchecked_or_wrong_relocation_stays_unchecked(self):
        for callee in ("Unknown_Callee", "fn_7100000904"):
            rep = self.run_check([got_user(DTOR), copy(callee=callee)])
            self.assertEqual((rep.unchecked["unresolved"], rep.mismatches), (1, []), callee)

    def test_verified_copies_directly(self):
        original = Original()
        targets = lambda sym: {"fn_7100000900": CALLEE}.get(sym)  # noqa: E731
        self.assertEqual(check.verified_copies([copy()], original, {DTOR: COPY}, targets), {DTOR: COPY})
        self.assertEqual(check.verified_copies([copy()], original, {DTOR: COPY}, targets, {DTOR}), {})
        self.assertEqual(check.verified_copies([copy()], original, {DTOR: 0x7100000600}, targets), {})
        self.assertEqual(check.verified_copies([copy()], original, {}, targets), {})


class Table(unittest.TestCase):
    def write(self, text: str) -> Path:
        path = Path(tempfile.mkdtemp()) / "special_copies.csv"
        path.write_text(text, encoding="utf-8")
        return path

    def test_reads_rows(self):
        path = self.write(f"symbol,address,name\n{DTOR},0x7100000500,CFoo_Destroy\n")
        self.assertEqual(special_copies.read(path), {DTOR: (COPY, "CFoo_Destroy")})
        self.assertEqual(special_copies.read(path.with_name("missing.csv")), {})

    def test_rejects_a_row_that_is_not_a_constructor_or_destructor(self):
        for sym in ("_ZN4test4CFooD0Ev", "_ZN4test4CFooC3Ev", "_ZN4test4CFoo5ResetEv", "fn_7100000500"):
            with self.assertRaises(ValueError, msg=sym):
                special_copies.read(self.write(f"symbol,address,name\n{sym},0x7100000500,CFoo_Destroy\n"))

    def test_rejects_a_malformed_address_or_name_and_a_repeated_symbol(self):
        for body in (f"{DTOR},500,CFoo_Destroy\n", f"{DTOR},0x7100000500,\n",
                     f"{DTOR},0x7100000500,A\n{DTOR},0x7100000600,B\n"):
            with self.assertRaises(ValueError, msg=body):
                special_copies.read(self.write("symbol,address,name\n" + body))

    def test_two_symbols_at_one_address_only_as_one_members_pair(self):
        head = "symbol,address,name\n"
        for sym in ("_ZN4test4CFooD1Ev",):   # the complete-object variant of the same destructor
            rows = special_copies.read(self.write(f"{head}{DTOR},0x7100000500,A\n{sym},0x7100000500,A\n"))
            self.assertEqual(set(rows), {DTOR, sym})
        for sym in (OTHER, "_ZN4test4CBarD1Ev", "_ZN4test4CFooC2Ev", "_ZN4test4CFooC1Ev"):
            with self.assertRaises(ValueError, msg=sym) as cm:
                special_copies.read(self.write(f"{head}{DTOR},0x7100000500,A\n{sym},0x7100000500,A\n"))
            self.assertIn("line 3", str(cm.exception))
        self.assertTrue(special_copies.pair("_ZN4test4CFooC1Ei", "_ZN4test4CFooC2Ei"))
        self.assertFalse(special_copies.pair("_ZN4test4CFooC1Ei", "_ZN4test4CFooC2Ej"))   # other parameters
        self.assertFalse(special_copies.pair(DTOR, DTOR))

    def test_wrong_header_or_short_row_names_the_line(self):
        cases = (("symbol,address\n", "line 1"), ("address,symbol,name\n", "line 1"), ("", "line 1"),
                 (f"symbol,address,name\n{DTOR},0x7100000500\n", "line 2"),
                 (f"symbol,address,name\n{DTOR},0x7100000500,A,extra\n", "line 2"))
        for text, line in cases:
            with self.assertRaises(ValueError, msg=text) as cm:
                special_copies.read(self.write(text))
            self.assertIn(f"special_copies.csv {line}", str(cm.exception))

    def test_a_row_whose_name_is_not_the_functions_fails_with_what_to_fix(self):
        special_copies.check_names(RECORDED, {COPY: ("CFoo_Destroy", "O")})
        with self.assertRaises(ValueError) as cm:
            special_copies.check_names(RECORDED, {COPY: ("CFoo_Release", "O")})   # renamed by tools/rename.py
        self.assertIn("names it CFoo_Release; write that name in the row", str(cm.exception))
        with self.assertRaises(ValueError) as cm:
            special_copies.check_names(RECORDED, {})
        self.assertIn("has no row for it", str(cm.exception))

    def test_rows_checks_names_against_the_function_list(self):
        path = self.write(f"symbol,address,name\n{DTOR},0x7100000500,CFoo_Destroy\n")
        listing = [{"address": "0x7100000500", "name": "CFoo_Release", "status": "O"}]
        with mock.patch.object(special_copies, "PATH", path), mock.patch.object(special_copies, "_rows", None), \
                mock.patch.object(special_copies, "_listed", None), \
                mock.patch.object(special_copies.functions, "rows", return_value=listing):
            with self.assertRaises(ValueError):
                special_copies.rows()
            listing[0]["name"] = "CFoo_Destroy"
            special_copies._listed = None
            self.assertEqual(special_copies.rows(), {DTOR: (COPY, "CFoo_Destroy")})
            self.assertEqual(special_copies.status(COPY), "O")

    def test_the_tracked_file_agrees_with_the_function_list(self):
        from dread import functions
        recorded = special_copies.read()
        listed = {int(r["address"], 16): (r["name"], r["status"]) for r in functions.rows()
                  if int(r["address"], 16) in {a for a, _ in recorded.values()}}
        special_copies.check_names(recorded, listed)

    def test_eligible_needs_the_name_at_that_address_alone_and_status_o(self):
        status = {COPY: "O"}.get
        self.assertEqual(special_copies.eligible(BY_NAME, RECORDED, status), {DTOR: COPY})
        self.assertEqual(special_copies.eligible(BY_NAME, RECORDED, {COPY: "m"}.get), {})
        self.assertEqual(special_copies.eligible({"CFoo_Destroy": [COPY, 0x7100000600]}, RECORDED, status), {})

    def test_digest_rows_carry_the_status(self):
        self.assertEqual(special_copies.digest_rows(RECORDED, {COPY: "O"}.get),
                         [[DTOR, "0x7100000500", "CFoo_Destroy", "O"]])
        self.assertNotEqual(special_copies.digest_rows(RECORDED, {COPY: "O"}.get),
                            special_copies.digest_rows(RECORDED, {COPY: "W"}.get))

    def test_the_tracked_file_reads(self):
        rows = special_copies.read()
        self.assertIn("_ZN4base6global6CStrIdD2Ev", rows)
        self.assertEqual(rows["_ZN4base6global6CStrIdD2Ev"], (0x710000051C, "CStrId_Destroy"))


if __name__ == "__main__":
    unittest.main()
