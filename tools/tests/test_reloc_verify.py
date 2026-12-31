"""The two kinds of relocation check.py verifies without a name for the target (docs/reference.md, "Decisions made",
2026-12-04): a function's own switch jump table (asmdiff.jump_table, asmdiff.compare_jump_table) and the guard
variables and statics of inline functions (asmdiff.inline_static, tools/dread/inline_statics.py), and the statics
of a matched function of the same object (asmdiff.local_static, inline_statics.owned, check.owned_statics).

The jump-table cases compile a small switch with the project compiler and use the object's own code and table as
the "original", placed at made-up addresses, so no game data is involved; they are skipped without the compiler.
The rest is hand-assembled."""

import argparse
import contextlib
import io
import struct
import subprocess
import tempfile
import unittest
from collections import Counter
from pathlib import Path
from unittest import mock

from tools.tests import _path  # noqa: F401
import buildcfg
import fetch_toolchains
from dread import inline_statics

try:
    import asmdiff
    import check
except ImportError:  # pyelftools missing
    asmdiff = check = None

SWITCH = """
extern "C" void fn_7100000200(int);
extern "C" int fn_7100000300(int);
extern "C" int fn_7100000100(int x) {
    switch (x) {
    case 0: fn_7100000200(10); break;
    case 1: fn_7100000200(3); return 2;
    case 2: fn_7100000200(7); break;
    case 3: return fn_7100000300(x);
    case 4: fn_7100000200(1); return 9;
    case 6: fn_7100000200(4); break;
    }
    return 0;
}
"""
ADDRESS = 0x7100000100
TABLE = 0x7101000204   # where the "original" keeps its table: read-only data, an odd page offset


class TableOriginal:
    """The compiled function as the original, its adrp + add pointing at `memory`'s table, in `part` of the module."""

    def __init__(self, code: bytes, page_off: int, lo_off: int, memory: bytes, part: str = "rodata"):
        code = bytearray(code)
        adrp, add = (struct.unpack_from("<I", code, o)[0] for o in (page_off, lo_off))
        delta = (TABLE >> 12) - ((ADDRESS + page_off) >> 12)
        adrp = adrp & 0x9F00001F | (delta & 3) << 29 | (delta >> 2 & 0x7FFFF) << 5
        add = add & ~(0xFFF << 10) & 0xFFFFFFFF | (TABLE & 0xFFF) << 10
        struct.pack_into("<I", code, page_off, adrp)
        struct.pack_into("<I", code, lo_off, add)
        self.code, self.memory, self.part = bytes(code), memory, part
        self.sizes = {ADDRESS: len(code)}

    def function(self, address: int) -> bytes:
        return self.code

    def data_at(self, address: int, size: int):
        if TABLE <= address and address + size <= TABLE + len(self.memory):
            return self.memory[address - TABLE:address - TABLE + size]
        return None

    def region(self, address: int, size: int = 1):
        return self.part if self.data_at(address, size) is not None else None

    def plt_import(self, address: int):
        return None


@unittest.skipUnless(asmdiff and fetch_toolchains.clang_path(buildcfg.COMPILER).is_file(),
                     "needs the project compiler and pyelftools")
class JumpTables(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        d = Path(tempfile.mkdtemp())
        src, obj = d / "switch.cpp", d / "switch.o"
        src.write_text(SWITCH, encoding="utf-8")
        subprocess.run(buildcfg.cxx_command(src, obj), check=True)
        cls.fn = next(f for f in asmdiff.read_object(obj) if f.symbol == "fn_7100000100")
        cls.page_off, cls.page = next((o, r) for o, r in sorted(cls.fn.relocs.items())
                                      if r.section and r.type == 275)
        cls.lo_off = next(o for o, r in sorted(cls.fn.relocs.items()) if o > cls.page_off and r.type == 277
                          and r.symbol == cls.page.symbol)
        cls.table = next(d.data for d in cls.fn.rodata if d.via == (cls.page_off,))

    def report(self, memory: bytes, part: str = "rodata", fn=None):
        fn = fn or self.fn
        original = TableOriginal(fn.code, self.page_off, self.lo_off, memory, part)
        res, = asmdiff.diff_functions([fn], original)
        self.assertTrue(res.bytes_match)
        return asmdiff.check_relocs(res, original, lambda sym: None)

    def test_the_fixture_has_its_own_table(self):
        self.assertEqual(self.fn.section, ".text.fn_7100000100")
        self.assertEqual(self.page.symbol, ".rodata.fn_7100000100")
        res = asmdiff.FunctionResult("fn_7100000100", ADDRESS, len(self.fn.code), len(self.fn.code),
                                     relocs=self.fn.relocs, rodata=self.fn.rodata, section=self.fn.section)
        table = asmdiff.jump_table(res, self.fn.code, self.page_off, self.lo_off)
        self.assertIsNotNone(table)
        self.assertEqual((table.width, table.bound), (1, 7))   # cases 0 to 6, the compare's bound
        self.assertEqual(len(table.entries()), 7)
        self.assertTrue(all(0 <= table.target(e) < len(self.fn.code) for e in table.entries()))

    def test_agreeing_table_is_checked(self):
        rep = self.report(self.table)
        self.assertEqual((rep.checked["jumptable"], rep.unchecked["section"], rep.mismatches), (1, 0, []))

    def test_disagreeing_table_fails(self):
        swapped = bytearray(self.table)
        swapped[1], swapped[2] = swapped[2], swapped[1]   # cases 1 and 2 lead to each other's code
        self.assertNotEqual(bytes(swapped), self.table)
        rep = self.report(bytes(swapped))
        self.assertEqual(rep.checked["jumptable"], 0)
        self.assertEqual([(m.kind, m.actual) for m in rep.mismatches], [("jumptable", TABLE)])
        self.assertIn("the original's entry 1 differs", asmdiff.format_mismatch(rep.mismatches[0]))

    def test_shorter_original_table_fails(self):
        rep = self.report(self.table[:-1])
        self.assertEqual([m.kind for m in rep.mismatches], ["jumptable"])

    def test_table_outside_read_only_data_fails(self):
        rep = self.report(self.table, part="data")
        self.assertIn("not in the module's read-only data", asmdiff.format_mismatch(rep.mismatches[0]))

    def test_entry_outside_the_function_fails(self):
        far = bytes([0xFF]) + self.table[1:]   # entry 0 now leads 1020 bytes past the anchor, past the end
        data = tuple(asmdiff.ObjData(d.via, far if d.via == (self.page_off,) else d.data, d.relocs)
                     for d in self.fn.rodata)
        fn = asmdiff.ObjFunction(self.fn.symbol, self.fn.code, self.fn.relocs, data, self.fn.section)
        rep = self.report(far, fn=fn)
        self.assertIn("entry 0 leads outside the function", asmdiff.format_mismatch(rep.mismatches[0]))

    def test_another_functions_section_stays_unchecked(self):
        relocs = dict(self.fn.relocs)
        for o in (self.page_off, self.lo_off):
            r = relocs[o]
            relocs[o] = asmdiff.ObjReloc(r.type, ".rodata.fn_7100000999", r.addend, section=True)
        fn = asmdiff.ObjFunction(self.fn.symbol, self.fn.code, relocs, self.fn.rodata, self.fn.section)
        rep = self.report(self.table, fn=fn)
        self.assertEqual((rep.checked["jumptable"], rep.unchecked["section"]), (0, 1))

    def test_own_section_that_is_not_a_jump_table_stays_unchecked(self):
        # The same reference into the function's own read-only section, but its address no longer feeds an
        # indirect branch (the br becomes a nop): data read from the section, not a dispatch, so nothing to check.
        code = bytearray(self.fn.code)
        br = next(o for o in range(self.lo_off, len(code), 4)
                  if struct.unpack_from("<I", code, o)[0] & 0xFFFFFC1F == 0xD61F0000)
        struct.pack_into("<I", code, br, 0xD503201F)
        fn = asmdiff.ObjFunction(self.fn.symbol, bytes(code), self.fn.relocs, self.fn.rodata, self.fn.section)
        rep = self.report(self.table, fn=fn)
        self.assertEqual((rep.checked["jumptable"], rep.unchecked["section"], rep.mismatches), (0, 1, []))


@unittest.skipIf(asmdiff is None, "pyelftools not installed")
class TableEntries(unittest.TestCase):
    def test_extend_options(self):
        t = asmdiff.JumpTable(b"\x01\xff", 1, 0x40, 3, None)          # UXTX (lsl #2 of a zero-extended load)
        self.assertEqual([t.target(e) for e in t.entries()], [0x44, 0x40 + 0xFF * 4])
        t = asmdiff.JumpTable(b"\xff", 1, 0x40, 4, None)              # SXTB
        self.assertEqual(t.target(t.entries()[0]), 0x3C)
        t = asmdiff.JumpTable(b"\x02\x00\x00\x80", 2, 0x40, 1, 2)     # UXTH, halfword entries
        self.assertEqual([t.target(e) for e in t.entries()], [0x48, 0x40 + 0x8000 * 4])


GUARD = "_ZGVZ6Helperv1s"
VAR = "_ZZ6Helperv1s"
BSS, DATA = 0x7172000000, 0x7101d00000


def region(address: int, size: int = 1):
    return "bss" if address >= BSS else "data" if address >= DATA else "rodata"


class GotOriginal:
    """A function that loads two GOT slots (adrp x8 / ldr x8, [x8, #lo12]) whose RELATIVE targets are `targets`."""

    SLOTS = (0x7101000008, 0x7101000010)

    def __init__(self, targets):
        self.targets = dict(zip(self.SLOTS, targets))
        delta = (0x7101000000 >> 12) - (0x7100001000 >> 12)
        adrp = 0x90000008 | (delta & 3) << 29 | (delta >> 2) << 5
        self.code = struct.pack("<5I", adrp, 0xF9400508, adrp, 0xF9400908, 0xD65F03C0)

    def function(self, address: int) -> bytes:
        return self.code

    def got_slot(self, slot: int):
        return self.targets.get(slot), None

    def plt_import(self, address: int):
        return None


@unittest.skipIf(asmdiff is None, "pyelftools not installed")
class StaticReferences(unittest.TestCase):
    def report(self, bind: str, targets=(BSS + 0x10, BSS + 0x18)):
        relocs = {0: asmdiff.ObjReloc(asmdiff.GOT_PAGE, VAR, 0, bind=bind),
                  4: asmdiff.ObjReloc(asmdiff.GOT_LO12, VAR, 0, bind=bind),
                  8: asmdiff.ObjReloc(asmdiff.GOT_PAGE, GUARD, 0, bind=bind),
                  12: asmdiff.ObjReloc(asmdiff.GOT_LO12, GUARD, 0, bind=bind)}
        res = asmdiff.FunctionResult("fn_7100001000", 0x7100001000, 20, 20, relocs=relocs)
        return asmdiff.check_relocs(res, GotOriginal(targets), lambda sym: None)

    def test_weak_statics_are_collected_and_stay_unresolved(self):
        rep = self.report("weak")
        self.assertEqual(rep.unchecked["unresolved"], 2)
        self.assertEqual(rep.statics, [(VAR, "got", BSS + 0x10), (GUARD, "got", BSS + 0x18)])

    def test_local_statics_are_not(self):
        self.assertEqual(self.report("local").statics, [])
        self.assertEqual(self.report("").statics, [])


def uses(*rows):
    return [inline_statics.Use(fn, sym, "got", addr) for fn, sym, addr in rows]


F1, F2 = "0x7100001000", "0x7100002000"
OTHER = "_ZGVZ5Otherv1s"
PAIR = (F1, VAR, BSS), (F2, VAR, BSS), (F1, GUARD, BSS + 8), (F2, GUARD, BSS + 8)


def reasons(problems) -> list[tuple[str, str]]:
    return sorted((p.symbol, p.reason) for p in problems)


class InlineStatics(unittest.TestCase):
    def verify(self, rows, recorded=None, named=frozenset(), update=None):
        recorded = {} if recorded is None else recorded
        if update is None:   # a run without --update needs the rows; by default the test records them all
            update = True
        return inline_statics.verify(uses(*rows), recorded, region, named, update)

    def test_agreeing_uses_of_two_functions_are_verified(self):
        ok, recordable, problems = self.verify(PAIR)
        self.assertEqual((ok, recordable, problems), ({VAR: BSS, GUARD: BSS + 8}, {VAR: BSS, GUARD: BSS + 8}, []))

    def test_two_functions_disagreeing_on_a_guard_fail(self):
        ok, recordable, problems = self.verify([(F1, GUARD, BSS + 8), (F2, GUARD, BSS + 0x28)])
        self.assertEqual((ok, recordable), ({}, {}))
        self.assertEqual([(p.symbol, p.reason, p.fails) for p in problems], [(GUARD, inline_statics.DISAGREE, True)])
        self.assertIn("0x7172000008 in 0x7100001000; 0x7172000028 in 0x7100002000", problems[0].why)

    def test_disagreeing_with_the_record_fails(self):
        ok, _, problems = self.verify(PAIR, recorded={VAR: BSS, GUARD: BSS + 0x28})
        self.assertEqual(ok, {VAR: BSS})
        self.assertEqual([(p.symbol, p.fails) for p in problems], [(GUARD, True)])

    def test_two_symbols_at_one_address_are_unverified(self):
        # Two inline helpers' guards at one original guard: our link has two objects where the original has one.
        ok, recordable, problems = self.verify([*PAIR, (F1, OTHER, BSS + 8), (F2, OTHER, BSS + 8)])
        self.assertEqual(ok, {VAR: BSS})
        self.assertEqual(reasons(problems), [(OTHER, inline_statics.SHARED), (GUARD, inline_statics.SHARED)])
        self.assertFalse(any(p.fails for p in problems))
        self.assertEqual(recordable, {VAR: BSS, GUARD: BSS + 8, OTHER: BSS + 8})

    def test_a_static_at_a_named_globals_address_is_unverified(self):
        # A guard also acquired by hand through g_unk_<its address> elsewhere in the tree.
        ok, _, problems = self.verify(PAIR, named={BSS + 8})
        self.assertEqual(ok, {VAR: BSS})
        self.assertEqual(reasons(problems), [(GUARD, inline_statics.GLOBAL)])
        self.assertEqual(inline_statics.ADDRESS_NAME.findall("acquire(&g_unk_7172000008); unk_7172000010 fn_7100000100"),
                         ["7172000008", "7172000010", "7100000100"])

    def test_named_addresses_reads_sources_and_tables(self):
        with tempfile.TemporaryDirectory() as d:
            root = Path(d)
            (root / "a.cpp").write_text('extern char g_unk_7172000008[];  // fn_7100000100\n', encoding="utf-8")
            (root / "names.csv").write_text("address,name\n0x7172000020,g_thing\n", encoding="utf-8")
            self.assertEqual(inline_statics.named_addresses((root,), (root / "names.csv",)),
                             {0x7172000008, 0x7100000100, 0x7172000020})

    def test_a_source_deleted_after_it_was_listed_names_nothing(self):
        # (several lean workers add and delete files under src/ in one worktree: trymatch's tree-wide checks list
        # the tree, then read each file; one deleted in between must not crash the run)
        with tempfile.TemporaryDirectory() as d:
            root = Path(d)
            (root / "a.cpp").write_text("// fn_7100000100\n", encoding="utf-8")
            (root / "b.cpp").write_text("// fn_7100000200\n", encoding="utf-8")
            real = Path.read_text

            def read(p, *a, **kw):
                if p.name == "b.cpp":
                    p.unlink()   # (gone between the listing and the read)
                return real(p, *a, **kw)
            with mock.patch.object(Path, "read_text", read):
                got = inline_statics.named_addresses((root,), ())
            self.assertEqual(got, {0x7100000100})

    def test_a_single_user_is_unverified_but_recorded(self):
        ok, recordable, problems = self.verify([(F1, VAR, BSS), (F1, VAR, BSS), (F1, GUARD, BSS + 8)])
        self.assertEqual(ok, {})
        self.assertEqual(reasons(problems), [(GUARD, inline_statics.SINGLE), (VAR, inline_statics.SINGLE)])
        self.assertEqual(recordable, {VAR: BSS, GUARD: BSS + 8})
        # The second user is checked against the recorded address.
        _, _, problems = self.verify([(F2, GUARD, BSS + 0x28)], recorded={GUARD: BSS + 8})
        self.assertEqual([(p.reason, p.fails) for p in problems], [(inline_statics.DISAGREE, True)])

    def test_outside_writable_data_is_left_unverified(self):
        ok, recordable, problems = self.verify([(F1, GUARD, DATA), (F2, GUARD, DATA), (F1, VAR, 0x7101000000),
                                                (F2, VAR, 0x7101000000)])
        self.assertEqual((ok, recordable), ({}, {}))   # a guard must be in .bss, a static in .data or .bss
        self.assertEqual(reasons(problems), [(GUARD, inline_statics.REGION), (VAR, inline_statics.REGION)])
        ok, _, _ = self.verify([(F1, VAR, DATA), (F2, VAR, DATA)])
        self.assertEqual(ok, {VAR: DATA})

    def test_a_guard_before_its_variable_is_left_unverified(self):
        ok, _, problems = self.verify([(F1, GUARD, BSS), (F2, GUARD, BSS), (F1, VAR, BSS + 8), (F2, VAR, BSS + 8)])
        self.assertEqual(ok, {})
        self.assertEqual(reasons(problems), [(GUARD, inline_statics.ORDER), (VAR, inline_statics.ORDER)])

    def test_without_update_an_unrecorded_address_fails(self):
        ok, _, problems = self.verify(PAIR, recorded={VAR: BSS}, update=False)
        self.assertEqual(ok, {VAR: BSS})
        self.assertEqual([(p.symbol, p.reason, p.fails) for p in problems], [(GUARD, inline_statics.UNRECORDED, True)])
        # A single user's address must be recorded too, so that its second user is checked against it.
        _, _, problems = self.verify([(F1, OTHER, BSS + 0x40)], update=False)
        self.assertEqual(reasons(problems), [(OTHER, inline_statics.UNRECORDED), (OTHER, inline_statics.SINGLE)])

    def test_update_never_changes_or_drops_a_named_row(self):
        recorded = {GUARD: BSS + 0x28, VAR: BSS, "_ZZ4Gonev1s": BSS + 64}
        ok, recordable, problems = self.verify(PAIR, recorded=recorded)   # every use now says BSS + 8 for GUARD
        self.assertEqual([(p.symbol, p.fails) for p in problems], [(GUARD, True)])
        after = inline_statics.recorded_after(recordable, {VAR, GUARD, OTHER}, recorded)
        self.assertEqual(after, {GUARD: BSS + 0x28, VAR: BSS})   # the contradicted row stays; the unnamed one goes
        after = inline_statics.recorded_after({OTHER: BSS + 0x40}, {OTHER}, {})
        self.assertEqual(after, {OTHER: BSS + 0x40})   # a new row is added

    def test_file_round_trip(self):
        self.assertEqual(inline_statics.guarded(GUARD), VAR)
        rows = {VAR: BSS, GUARD: BSS + 8}
        with tempfile.TemporaryDirectory() as d:
            p = Path(d) / "inline_statics.csv"
            self.assertEqual(inline_statics.read(p), {})
            inline_statics.write(rows, p)
            self.assertEqual(inline_statics.read(p), rows)
            self.assertEqual(p.read_text(encoding="utf-8").splitlines(),
                             ["symbol,address", f"{GUARD},0x7172000008", f"{VAR},0x7172000000"])


@unittest.skipIf(check is None, "pyelftools not installed")
class CheckCounts(unittest.TestCase):
    ENTRY = {"address": 0x7100001000, "matching": True, "checked": {"got": 1}, "unchecked": {"unresolved": 3},
             "unresolved": [["got", "Helper()::s"], ["got", "guard variable for Helper()::s"], ["call", "Other"]],
             "statics": [[VAR, "got", BSS, "Helper()::s"], [GUARD, "got", BSS + 8, "guard variable for Helper()::s"]]}

    def test_verified_references_count_as_checked(self):
        checked, unchecked, unresolved = check.with_statics(self.ENTRY, {VAR: BSS, GUARD: BSS + 8})
        self.assertEqual((checked, unchecked, unresolved),
                         (Counter({"got": 1, "static": 2}), Counter({"unresolved": 1}), [["call", "Other"]]))
        checked, unchecked, _ = check.with_statics(self.ENTRY, {})
        self.assertEqual((checked, unchecked), (Counter({"got": 1}), Counter({"unresolved": 3})))

    def run_report(self, entries, recorded, update):
        found = check.static_uses(entries)
        ok, recordable, problems = inline_statics.verify(found, recorded, region, frozenset(), update)
        out = io.StringIO()
        with tempfile.TemporaryDirectory() as d:
            path = Path(d) / "inline_statics.csv"
            inline_statics.write(recorded, path)
            with mock.patch.object(inline_statics, "PATH", path), contextlib.redirect_stdout(out):
                failures = check.report_statics(problems, ok, recordable, found, recorded, entries,
                                                argparse.Namespace(update=update), failed=False)
            return failures, out.getvalue(), inline_statics.read(path)

    def test_disagreement_fails_and_is_not_recorded(self):
        other = dict(self.ENTRY, address=0x7100002000,
                     statics=[[VAR, "got", BSS, "Helper()::s"], [GUARD, "got", BSS + 0x28, "guard variable for Helper()::s"]])
        failures, out, written = self.run_report([self.ENTRY, other], {}, update=True)
        self.assertEqual(failures, 1)
        self.assertIn("STATIC  guard variable for Helper()::s  disagrees: the functions that name it disagree", out)
        self.assertEqual(written, {VAR: BSS})   # the disagreeing guard is not recorded

    def test_unrecorded_fails_without_update_and_is_written_with_it(self):
        other = dict(self.ENTRY, address=0x7100002000)
        failures, out, written = self.run_report([self.ENTRY, other], {}, update=False)
        self.assertEqual((failures, written), (2, {}))
        self.assertIn("STATIC  Helper()::s  not recorded", out)
        failures, out, written = self.run_report([self.ENTRY, other], {}, update=True)
        self.assertEqual((failures, written), (0, {VAR: BSS, GUARD: BSS + 8}))
        self.assertIn("4 references to 2 objects verified", out)
        failures, out, _ = self.run_report([self.ENTRY, other], written, update=False)
        self.assertEqual(failures, 0)

    def test_unverified_reasons_are_counted(self):
        failures, out, _ = self.run_report([self.ENTRY], {VAR: BSS, GUARD: BSS + 8}, update=False)
        self.assertEqual(failures, 0)
        self.assertIn("STATIC-UNVERIFIED  Helper()::s  single user", out)
        self.assertIn("not verified: single user 2 references to 2 objects", out)


# A made-up function A::Get() with a local static and its guard, and two functions of its object that reference
# the static: A::Dynamic() (the call to Get folded into Get's result) and A::Other().
GET, DYNAMIC, OTHER_FN = "_ZN1A3GetEv", "_ZNK1A7DynamicEv", "_ZN1A5OtherEv"
OWNED_VAR, OWNED_GUARD = "_ZZN1A3GetEvE1s", "_ZGVZN1A3GetEvE1s"
GET_AT, DYNAMIC_AT, OTHER_AT = 0x7100003000, 0x7100003100, 0x7100003200
# A second made-up getter of the same object, B::Get(), with its own static.
GET_B, OWNED_VAR_B = "_ZN1B3GetEv", "_ZZN1B3GetEvE1s"
GET_B_AT = 0x7100003300


def owned_function(symbol: str, address: int, refs, wrong: bool = False):
    """(FunctionResult, RelocReport) of a matching function whose unresolved references are `refs`, each
    (offset, static, use, the original's address), all to statics local to the object; with `wrong`, it also
    carries a wrong relocation of another kind."""
    relocs = {off: asmdiff.ObjReloc(275, sym, 0) for off, sym, _use, _w in refs}
    res = asmdiff.FunctionResult(symbol, address, 64, 64, relocs=relocs)
    rep = asmdiff.RelocReport(unchecked=Counter({"unresolved": len(refs)}) if refs else Counter(),
                              unresolved=[(sym, use) for _off, sym, use, _w in refs], owned=list(refs))
    if wrong:
        rep.mismatches.append(asmdiff.RelocMismatch(60, "call26", "_Z1fv", 0, 0x7100000010, 0x7100000020))
    return res, rep


def owned_region(address: int, size: int = 1):
    """region(), with the code below read-only data."""
    return "text" if address < 0x7101000000 else region(address, size)


@unittest.skipIf(check is None, "pyelftools not installed")
class OwnedStatics(unittest.TestCase):
    def test_local_statics_are_collected_with_their_offsets(self):
        relocs = {0: asmdiff.ObjReloc(asmdiff.GOT_PAGE, OWNED_VAR, 0, bind="local"),
                  4: asmdiff.ObjReloc(asmdiff.GOT_LO12, OWNED_VAR, 0, bind="local"),
                  8: asmdiff.ObjReloc(asmdiff.GOT_PAGE, OWNED_GUARD, 0),
                  12: asmdiff.ObjReloc(asmdiff.GOT_LO12, OWNED_GUARD, 0)}
        res = asmdiff.FunctionResult(DYNAMIC, 0x7100001000, 20, 20, relocs=relocs)
        rep = asmdiff.check_relocs(res, GotOriginal((BSS + 0x10, BSS + 0x18)), lambda sym: None)
        self.assertEqual(rep.owned, [(0, OWNED_VAR, "got", BSS + 0x10), (8, OWNED_GUARD, "got", BSS + 0x18)])
        self.assertEqual((rep.unchecked["unresolved"], rep.statics), (2, []))

    def test_owner_symbol(self):
        functions = {GET, DYNAMIC, "_ZN1A3GetEi"}
        self.assertEqual(inline_statics.owner_symbol(OWNED_VAR, functions), GET)
        self.assertEqual(inline_statics.owner_symbol(OWNED_GUARD, functions), GET)
        self.assertIsNone(inline_statics.owner_symbol(OWNED_VAR, {DYNAMIC}))

    @staticmethod
    def object(dynamic_at: int, matched: bool = True):
        """diffs and reports of one object: Get references its static at BSS (twice) and its guard at BSS + 8;
        Dynamic references the static at `dynamic_at`; Other matches and references nothing. With `matched`
        False, Get carries a wrong relocation of its own."""
        return OwnedStatics.functions([
            owned_function(GET, GET_AT, [(0, OWNED_GUARD, "address", BSS + 8), (8, OWNED_VAR, "address", BSS),
                                         (16, OWNED_VAR, "address", BSS)], wrong=not matched),
            owned_function(DYNAMIC, DYNAMIC_AT, [(4, OWNED_VAR, "address", dynamic_at)]),
            owned_function(OTHER_FN, OTHER_AT, [])])

    @staticmethod
    def functions(pairs):
        """diffs and reports (by index) of one object of owned_function pairs."""
        return [res for res, _rep in pairs], {i: rep for i, (_res, rep) in enumerate(pairs)}

    def derive(self, pairs):
        """owned_statics over one object of owned_function pairs: (reports, owned, the verified keys)."""
        diffs, reports = self.functions(pairs)
        owned = check.owned_statics(diffs, reports, {d.symbol for d in diffs}, {})
        ok, _problems = inline_statics.verify_owned(check.owned_uses(self.entries(diffs, reports, owned)), region)
        return reports, owned, ok

    def entries(self, diffs, reports, owned):
        return [{"address": res.address, "matching": True, "checked": dict(reports[i].checked),
                 "unchecked": dict(reports[i].unchecked),
                 "unresolved": [[use, sym] for sym, use in reports[i].unresolved],
                 "owned": owned.get(i, [])} for i, res in enumerate(diffs)]

    def test_a_reference_agreeing_with_its_function_is_verified(self):
        diffs, reports = self.object(BSS)
        owned = check.owned_statics(diffs, reports, {d.symbol for d in diffs}, {})
        key = inline_statics.owned_key(OWNED_VAR, GET_AT)
        self.assertEqual(owned[1], [[key, "address", BSS, OWNED_VAR]])
        self.assertEqual(sum(len(r.mismatches) for r in reports.values()), 0)
        entries = self.entries(diffs, reports, owned)
        found = check.owned_uses(entries)
        ok, problems = inline_statics.verify_owned(found, region)
        # The static: Get's two references and Dynamic's agree. The guard: Get alone names it.
        self.assertEqual(ok, {key: BSS})
        self.assertEqual(reasons(problems), [(inline_statics.owned_key(OWNED_GUARD, GET_AT), inline_statics.SINGLE)])
        # A guard before its variable does not matter here (the function's own code says which is which).
        guard = inline_statics.owned_key(OWNED_GUARD, GET_AT)
        both, _ = inline_statics.verify_owned(
            [inline_statics.Use(f"{a:#x}", s, "address", where) for a in (GET_AT, DYNAMIC_AT)
             for s, where in ((key, BSS + 0x10), (guard, BSS + 8))], region)
        self.assertEqual(both, {key: BSS + 0x10, guard: BSS + 8})
        checked, unchecked, unresolved = check.with_statics(entries[1], {}, ok)
        self.assertEqual((checked, unchecked, unresolved), (Counter({"static": 1}), Counter(), []))
        checked, unchecked, unresolved = check.with_statics(entries[0], {}, ok)
        self.assertEqual((checked, unchecked), (Counter({"static": 2}), Counter({"unresolved": 1})))
        self.assertEqual(unresolved, [["address", OWNED_GUARD]])
        # Another symbol referenced at the same address leaves it unchecked.
        _, problems = inline_statics.verify_owned(found, region, others=[inline_statics.Use(F1, VAR, "got", BSS)])
        self.assertIn((key, inline_statics.SHARED), reasons(problems))

    def test_a_reference_disagreeing_with_its_function_is_a_mismatch(self):
        diffs, reports = self.object(BSS + 0x40)
        owned = check.owned_statics(diffs, reports, {d.symbol for d in diffs}, {})
        self.assertNotIn(1, owned)
        rep = reports[1]
        self.assertEqual((rep.unresolved, rep.unchecked["unresolved"]), ([], 0))
        m, = rep.mismatches
        self.assertEqual((m.offset, m.kind, m.symbol, m.expected, m.actual), (4, "static", OWNED_VAR, BSS, BSS + 0x40))
        line = check.reloc_line(f"{DYNAMIC_AT:#x}", m, {}, check.ROOT / "src" / "made_up.cpp")
        self.assertTrue(line.startswith(f"RELOC  {DYNAMIC_AT:#x}  {OWNED_VAR}: its function {GET} encodes "
                                        f"{BSS:#x}; this reference  at {BSS + 0x40:#x}  +0x4  static"), line)

    def test_an_underivable_address_stays_unchecked(self):
        diffs, reports = self.object(BSS, matched=False)   # Get has a wrong relocation of its own
        self.assertEqual(check.owned_statics(diffs, reports, {d.symbol for d in diffs}, {}), {})
        self.assertEqual((reports[1].unresolved, reports[1].mismatches), ([(OWNED_VAR, "address")], []))
        # Get not in the object (or not mapped to an address): no owner.
        diffs, reports = self.object(BSS + 0x40)
        reports = {0: reports[1], 1: reports[2]}
        self.assertEqual(check.owned_statics(diffs[1:], reports, {DYNAMIC, OTHER_FN}, {}), {})
        self.assertEqual((reports[0].unresolved, reports[0].mismatches), ([(OWNED_VAR, "address")], []))
        _, problems = inline_statics.owned([inline_statics.Site(DYNAMIC, 4, OWNED_VAR, "address", BSS)],
                                           {DYNAMIC}, {DYNAMIC})
        self.assertEqual([(p.symbol, p.reason) for p in problems], [(OWNED_VAR, inline_statics.NO_OWNER)])
        # Get's own references disagree.
        sites = [inline_statics.Site(GET, 0, OWNED_VAR, "address", BSS),
                 inline_statics.Site(GET, 8, OWNED_VAR, "address", BSS + 8)]
        derived, problems = inline_statics.owned(sites, {GET}, {GET})
        self.assertEqual((derived, [p.reason for p in problems]), ({}, [inline_statics.OWNER_DISAGREES]))

    def test_the_static_of_a_file_local_helper_inlined_everywhere(self):
        """No function of the object is the helper: the matched functions that name its static agree on its address, or
        nothing says where it is. A helper other units see (`Get`) never counts as inlined away."""
        for static in ("_ZZL6helpervE1s", "_ZGVZN12_GLOBAL__N_16helperEvE1s"):
            def owned(*sites, static=static, matched=(DYNAMIC, OTHER_FN)):
                uses = [inline_statics.Site(f, 0, static, "address", at) for f, at in sites]
                return inline_statics.owned(uses, {DYNAMIC, OTHER_FN}, set(matched))[0]
            owner = min(DYNAMIC, OTHER_FN)
            self.assertEqual(owned((DYNAMIC, BSS), (OTHER_FN, BSS)), {static: (owner, BSS)})
            self.assertEqual(owned((DYNAMIC, BSS), (OTHER_FN, BSS + 8)), {})
            self.assertEqual(owned((DYNAMIC, BSS), matched=()), {})
        self.assertEqual(owned((DYNAMIC, BSS), (OTHER_FN, BSS), static=OWNED_VAR), {})

    def test_an_owner_naming_its_static_at_two_addresses_is_a_mismatch(self):
        # Review of 2026-12-08, R2-15: one static in the source where the original has two objects.
        diffs, reports = self.functions([
            owned_function(GET, GET_AT, [(0, OWNED_GUARD, "address", BSS + 0x20), (8, OWNED_VAR, "address", BSS),
                                         (16, OWNED_VAR, "address", BSS + 0x10)]),
            owned_function(DYNAMIC, DYNAMIC_AT, [(4, OWNED_VAR, "address", BSS)])])
        split: dict = {}
        owned = check.owned_statics(diffs, reports, {d.symbol for d in diffs}, {}, split)
        named = f"{BSS:#x}, {BSS + 0x10:#x}"
        self.assertEqual(split, {0: [[OWNED_VAR, named]]})
        got = [(m.offset, m.kind, m.symbol, m.expected, m.actual) for m in reports[0].mismatches]
        self.assertEqual(got, [(8, "static", OWNED_VAR, BSS + 0x10, BSS), (16, "static", OWNED_VAR, BSS, BSS + 0x10)])
        self.assertEqual(reports[0].unresolved, [(OWNED_GUARD, "address")])   # Get is no owner of its guard now
        self.assertEqual(owned, {})
        # Dynamic's reference has nothing to be compared with, and stays unresolved.
        self.assertEqual((reports[1].unresolved, reports[1].mismatches), ([(OWNED_VAR, "address")], []))
        line = check.reloc_line(f"{GET_AT:#x}", reports[0].mismatches[0], {}, check.ROOT / "src" / "made_up.cpp")
        self.assertIn(f"its own function names {named}; this reference  at {BSS:#x}  +0x8  static", line)
        # Without `split` the mismatches are made all the same.
        diffs, reports = self.functions([owned_function(GET, GET_AT, [(8, OWNED_VAR, "address", BSS),
                                                                      (16, OWNED_VAR, "address", BSS + 0x10)])])
        check.owned_statics(diffs, reports, {GET}, {})
        self.assertEqual(len(reports[0].mismatches), 2)

    def test_an_owner_that_does_not_name_its_static_derives_nothing(self):
        derived, problems = inline_statics.owned([inline_statics.Site(DYNAMIC, 4, OWNED_VAR, "address", BSS)],
                                                 {GET, DYNAMIC}, {GET, DYNAMIC})
        self.assertEqual((derived, [p.reason for p in problems]), ({}, [inline_statics.OWNER_SILENT]))

    def test_the_owner_alone_is_a_single_user(self):
        diffs, reports = self.functions([owned_function(GET, GET_AT, [(0, OWNED_VAR, "address", BSS),
                                                                      (8, OWNED_VAR, "address", BSS)])])
        owned = check.owned_statics(diffs, reports, {GET}, {})
        ok, problems = inline_statics.verify_owned(check.owned_uses(self.entries(diffs, reports, owned)), region)
        self.assertEqual(ok, {})
        self.assertEqual(reasons(problems), [(inline_statics.owned_key(OWNED_VAR, GET_AT), inline_statics.SINGLE)])

    def test_owner_mapping(self):
        lam = "_ZZN1A3GetEvENKUlvE_clEv"   # the call operator of a lambda in A::Get()
        functions = {GET, lam}
        self.assertEqual(inline_statics.owner_symbol("_ZZZN1A3GetEvENKUlvE_clEvE1s", functions), lam)
        self.assertEqual(inline_statics.owner_symbol("_ZGVZZN1A3GetEvENKUlvE_clEvE1s", functions), lam)
        self.assertEqual(inline_statics.owner_symbol(OWNED_VAR, functions), GET)
        # A member function of a class local to A::Get() is a function of its own, named under Get.
        self.assertEqual(inline_statics.owner_symbol("_ZZN1A3GetEvEN1L1gEv", {GET}), GET)
        # A second static of the same name in Get (a discriminator).
        self.assertEqual(inline_statics.owner_symbol("_ZZN1A3GetEvE1s_0", functions), GET)
        # One instance of a function template, beside another.
        self.assertEqual(inline_statics.owner_symbol("_ZZ1fIiEvvE1s", {"_Z1fIiEvv", "_Z1fIlEvv"}), "_Z1fIiEvv")
        # A function in an anonymous namespace.
        self.assertEqual(inline_statics.owner_symbol("_ZZN12_GLOBAL__N_13getEvE1s", {"_ZN12_GLOBAL__N_13getEv"}),
                         "_ZN12_GLOBAL__N_13getEv")

    def test_local_static_binding(self):
        def local(bind, section=False, symbol=OWNED_VAR):
            return asmdiff.local_static(asmdiff.ObjReloc(275, symbol, 0, section=section, bind=bind))
        self.assertEqual([local("local"), local(""), local("weak"), local("global"), local("undefined")],
                         [True, True, False, False, False])
        self.assertFalse(local("", section=True))   # a section-relative reference
        self.assertTrue(local("local", symbol=OWNED_GUARD))
        self.assertFalse(local("local", symbol="_ZGVN1A1xE"))   # the guard of a static data member: not a local
        # The weak (inline) ones go to the inline statics' rule.
        self.assertTrue(asmdiff.inline_static(asmdiff.ObjReloc(275, OWNED_VAR, 0, bind="weak")))

    def test_owned_keys_region_named_and_shared_refusals(self):
        guard, var = inline_statics.owned_key(OWNED_GUARD, GET_AT), inline_statics.owned_key(OWNED_VAR, GET_AT)
        two = (f"{GET_AT:#x}", f"{DYNAMIC_AT:#x}")
        # A guard outside .bss.
        ok, problems = inline_statics.verify_owned([inline_statics.Use(f, guard, "address", DATA + 8) for f in two],
                                                   owned_region)
        self.assertEqual((ok, reasons(problems)), ({}, [(guard, inline_statics.REGION)]))
        # A variable in the code.
        ok, problems = inline_statics.verify_owned([inline_statics.Use(f, var, "address", 0x7100000400) for f in two],
                                                   owned_region)
        self.assertEqual((ok, reasons(problems)), ({}, [(var, inline_statics.REGION)]))
        # A named global of the tree at the address.
        ok, problems = inline_statics.verify_owned([inline_statics.Use(f, var, "address", BSS) for f in two],
                                                   owned_region, named={BSS})
        self.assertEqual((ok, reasons(problems)), ({}, [(var, inline_statics.GLOBAL)]))
        # Two objects' statics at one address: our link has two objects where the original has one.
        other = inline_statics.owned_key(OWNED_VAR, 0x7100004000)
        uses = [inline_statics.Use(f, var, "address", BSS) for f in two]
        uses += [inline_statics.Use(f, other, "address", BSS) for f in ("0x7100004000", "0x7100004100")]
        ok, problems = inline_statics.verify_owned(uses, owned_region)
        self.assertEqual((ok, reasons(problems)), ({}, [(var, inline_statics.SHARED), (other, inline_statics.SHARED)]))

    def test_a_guard_named_for_its_variable_is_a_mismatch(self):
        # Get's guard is at BSS + 8 and its variable at BSS; Dynamic names the guard where the original has the variable.
        reports, owned, _ok = self.derive([
            owned_function(GET, GET_AT, [(0, OWNED_GUARD, "address", BSS + 8), (8, OWNED_VAR, "address", BSS)]),
            owned_function(DYNAMIC, DYNAMIC_AT, [(4, OWNED_GUARD, "address", BSS)])])
        m, = reports[1].mismatches
        self.assertEqual((m.kind, m.symbol, m.expected, m.actual), ("static", OWNED_GUARD, BSS + 8, BSS))
        self.assertNotIn(1, owned)

    def test_a_wrong_reference_leaves_the_others_verified(self):
        reports, owned, ok = self.derive([owned_function(GET, GET_AT, [(0, OWNED_VAR, "address", BSS)]),
                                          owned_function(DYNAMIC, DYNAMIC_AT, [(4, OWNED_VAR, "address", BSS + 0x100)]),
                                          owned_function(OTHER_FN, OTHER_AT, [(4, OWNED_VAR, "address", BSS)])])
        self.assertEqual([len(reports[i].mismatches) for i in range(3)], [0, 1, 0])
        self.assertEqual(ok, {inline_statics.owned_key(OWNED_VAR, GET_AT): BSS})
        self.assertNotIn(1, owned)

    def test_an_owner_with_a_wrong_static_reference_derives_nothing(self):
        # A::Get names B::Get's static where B::Get's own code has another address: A::Get is wrong, so it owns
        # nothing, and A::Get's static is no longer derived (Dynamic's reference to it stays unresolved).
        def pairs():
            return [owned_function(GET, GET_AT, [(0, OWNED_VAR, "address", BSS),
                                                 (8, OWNED_VAR_B, "address", BSS + 0x80)]),
                    owned_function(GET_B, GET_B_AT, [(0, OWNED_VAR_B, "address", BSS + 0x40)]),
                    owned_function(DYNAMIC, DYNAMIC_AT, [(4, OWNED_VAR, "address", BSS)])]
        for get, dynamic, order in ((0, 2, pairs()), (2, 0, pairs()[::-1])):   # in either order of the object
            reports, owned, ok = self.derive(order)
            m, = reports[get].mismatches
            self.assertEqual((m.kind, m.symbol, m.expected, m.actual), ("static", OWNED_VAR_B, BSS + 0x40, BSS + 0x80))
            self.assertNotIn(inline_statics.owned_key(OWNED_VAR, GET_AT), ok)
            self.assertEqual((reports[dynamic].unresolved, reports[dynamic].mismatches), ([(OWNED_VAR, "address")], []))
            self.assertNotIn(dynamic, owned)

    def test_two_owners_disagreeing_with_each_other_derive_nothing(self):
        # A::Get names B::Get's static, and B::Get A::Get's, each at an address the other's code does not have:
        # one of them is wrong and nothing says which, so both stay unresolved and neither is a mismatch.
        reports, owned, ok = self.derive([
            owned_function(GET, GET_AT, [(0, OWNED_VAR, "address", BSS), (8, OWNED_VAR_B, "address", BSS + 0x80)]),
            owned_function(GET_B, GET_B_AT, [(0, OWNED_VAR_B, "address", BSS + 0x40),
                                             (8, OWNED_VAR, "address", BSS + 0xC0)])])
        self.assertEqual((owned, ok, [r.mismatches for r in reports.values()]), ({}, {}, [[], []]))


if __name__ == "__main__":
    unittest.main()
