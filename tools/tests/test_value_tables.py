"""A switch's value lookup table (issue #1172; the owner's class (iv) of 2026-12-08, docs/reference.md): check_relocs
verifies a function's own table of constant values, the one Clang makes of a switch whose cases each yield a
constant, on the owner's three conditions: it is the compiler's private table for that function (asmdiff.value_table,
ObjData.users), the original's bytes at the address the function encodes equal ours over the whole table
(asmdiff.compare_value_table), and no other function of the original reaches it (Original.references_into,
asmdiff.Reach).

The code here is assembled by hand (each word checked against llvm-mc) and placed at made-up addresses, with made-up
tables, so no game data is involved; the objects are minimal hand-written ELF files. One case compiles small switches
with the project compiler, and is skipped without it."""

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

from dread import reloc_ceiling

try:
    import asmdiff
    import check
except ImportError:  # pyelftools missing
    asmdiff = check = None

TEXT = 0x7100001000       # our function; the others follow it
RODATA = 0x7100100000     # one page of read-only data
TABLE = RODATA + 0x208    # where the "original" keeps the table
VALUES = struct.pack("<3I", 2, 3, 1)
RET, NOP = 0xD65F03C0, 0xD503201F


def adrp(rd: int, pc: int = 0, target: int = 0) -> int:
    delta = (target >> 12) - (pc >> 12)
    return 0x90000000 | (delta & 3) << 29 | (delta >> 2 & 0x7FFFF) << 5 | rd


def add(rd: int, rn: int, imm: int) -> int:          # add xD, xN, #imm
    return 0x91000000 | imm << 10 | rn << 5 | rd


def ldr_w(rt: int, rn: int, imm: int) -> int:        # ldr wT, [xN, #imm]
    return 0xB9400000 | (imm // 4) << 10 | rn << 5 | rt


def b(off_words: int) -> int:
    return 0x14000000 | off_words & 0x3FFFFFF


def bl(off_words: int) -> int:
    return 0x94000000 | off_words & 0x3FFFFFF


def cbz_w(rt: int, off_words: int) -> int:
    return 0x34000000 | (off_words & 0x7FFFF) << 5 | rt


def adr(rd: int, pc: int, target: int) -> int:
    d = target - pc
    return 0x10000000 | (d & 3) << 29 | (d >> 2 & 0x7FFFF) << 5 | rd


def mov_x(rd: int, rm: int) -> int:                  # mov xD, xM (orr xD, xzr, xM)
    return 0xAA0003E0 | rm << 16 | rd


def movz_w(rd: int, imm: int) -> int:
    return 0x52800000 | imm << 5 | rd


def code(words) -> bytes:
    return b"".join(struct.pack("<I", w) for w in words)


# The dispatch of the switch tools/tests' issue names (a u16 field, cases 0x2201..0x2203 yield 2, 3 and 1), as Clang
# compiles it: page at 20, add at 24, load at 32.
DISPATCH = [
    0x79401808,              # 0  ldrh w8, [x0, #12]
    0x12844009,              # 4  mov  w9, #-0x2201
    0x0B090108,              # 8  add  w8, w8, w9       (a 32-bit write of the index: its upper half is clear)
    0x7100091F,              # 12 cmp  w8, #2
    0x540000C8,              # 16 b.hi 40
    adrp(9),                 # 20 adrp x9, table
    add(9, 9, 0),            # 24 add  x9, x9, :lo12:table
    0x92403D08,              # 28 and  x8, x8, #0xffff
    0xB8687920,              # 32 ldr  w0, [x9, x8, lsl #2]
    RET,                     # 36
    0x2A1F03E0,              # 40 mov  w0, wzr
    RET,                     # 44
]
PAGE_OFF, LO_OFF = 20, 24

# The same switch as the project's LLVM 9.0.1 compiles it (Compiled below), the shape of the function the review of
# 2026-12-14 found unverified: a u16 field less a constant, compared with 2, `b.hi` to the default at the end, the index
# sign-extended after the compare (sxth), then the adrp, the add and the load; page at 24, low half at 28.
LLVM9 = [0x79401808, 0x12844009, 0x0B090108, 0x7100091F, 0x540000C8, 0x93403D08, adrp(9), add(9, 9, 0),
         0xB8687920, RET, 0x2A1F03E0, RET]
LLVM9_PAGE, LLVM9_LO = 24, 28

# DISPATCH with the index scaled before the load instead of in it, into another register, which the load then adds
# unshifted: the form Clang emits when the scaled index has more than one use (SHARED below). Page at 20, load at 32.
PRESCALED = [
    0x79401808,              # 0  ldrh w8, [x0, #12]
    0x12844009,              # 4  mov  w9, #-0x2201
    0x0B090108,              # 8  add  w8, w8, w9       (a 32-bit write of the index: its upper half is clear)
    0x7100091F,              # 12 cmp  w8, #2
    0x540000C8,              # 16 b.hi 40
    adrp(9),                 # 20 adrp x9, table
    add(9, 9, 0),            # 24 add  x9, x9, :lo12:table
    0x937E7D0A,              # 28 sbfiz x10, x8, #2, #32
    0xB86A6920,              # 32 ldr  w0, [x9, x10]
    RET,                     # 36
    0x2A1F03E0,              # 40 mov  w0, wzr
    RET,                     # 44
]

# A switch whose cases each yield three values: one table each, read with one index (the case less 2, compared
# unsigned with 3), scaled once in place for the three loads, two into float registers and one into an integer one.
SHARED = [
    0x51000828,              # 0  sub  w8, w1, #2
    0x71000D1F,              # 4  cmp  w8, #3
    0x54000182,              # 8  b.hs 56
    adrp(9),                 # 12 adrp x9, first
    add(9, 9, 0),            # 16 add  x9, x9, :lo12:first
    adrp(10),                # 20 adrp x10, second
    add(10, 10, 0),          # 24 add  x10, x10, :lo12:second
    0x937E7D08,              # 28 sbfiz x8, x8, #2, #32
    adrp(11),                # 32 adrp x11, third
    add(11, 11, 0),          # 36 add  x11, x11, :lo12:third
    0xBC686920,              # 40 ldr  s0, [x9, x8]
    0xBC686941,              # 44 ldr  s1, [x10, x8]
    0xB8686968,              # 48 ldr  w8, [x11, x8]
    RET,                     # 52
    RET,                     # 56
]
SHARED_TABLES = [(12, 16, struct.pack("<3f", 1.5, 0.25, 8.0)), (20, 24, struct.pack("<3f", 2.0, -1.0, 0.5)),
                 (32, 36, struct.pack("<3i", 7, -3, 9))]


def ours(words=DISPATCH, table=VALUES, users=1, table_relocs=None, symbol=".rodata", diff=(), page_off=PAGE_OFF,
         lo_off=LO_OFF):
    """Our side: the function as our object has it, its relocations section-relative into .rodata."""
    data = (asmdiff.ObjData((page_off,), table, table_relocs or {}, users),)
    relocs = {page_off: asmdiff.ObjReloc(275, symbol, 0x10, section=True),
              lo_off: asmdiff.ObjReloc(277, symbol, 0x10, section=True)}
    n = 4 * len(words)
    return asmdiff.FunctionResult("fn_7100001000", TEXT, n, n, list(diff), relocs, data, ".text.fn_7100001000")


def ours_tables(words, tables):
    """ours() with several private tables: `tables` lists (page offset, low-half offset, table)."""
    data = tuple(asmdiff.ObjData((page_off,), table, {}, 1) for page_off, _lo_off, table in tables)
    relocs = {}
    for i, (page_off, lo_off, _table) in enumerate(tables):
        relocs[page_off] = asmdiff.ObjReloc(275, ".rodata", 0x10 * (i + 1), section=True)
        relocs[lo_off] = asmdiff.ObjReloc(277, ".rodata", 0x10 * (i + 1), section=True)
    n = 4 * len(words)
    return asmdiff.FunctionResult("fn_7100001000", TEXT, n, n, [], relocs, data, ".text.fn_7100001000")


class ModuleOriginal:
    """A made-up module: our function at TEXT with `words` (its adrp + add pointing at TABLE), then `others` (lists
    of words, each a function; a None list is code outside every known function), and one page of read-only data
    at RODATA holding `table` at TABLE. `cells` are relocated data cells: (address held, cell's address)."""

    def __init__(self, words=DISPATCH, table=VALUES, others=(), cells=(), part="rodata", reach=True,
                 page_off=PAGE_OFF, lo_off=LO_OFF):
        words = list(words)
        words[page_off // 4] = adrp(9, TEXT + page_off, TABLE)
        words[lo_off // 4] = add(9, 9, TABLE & 0xFFF)
        blobs, self.sizes, at = [code(words)], {TEXT: 4 * len(words)}, TEXT + 4 * len(words)
        for fn in others:
            body = code(fn(at) if callable(fn) else fn)
            if not (callable(fn) and getattr(fn, "outside", False)):
                self.sizes[at] = len(body)
            blobs.append(body)
            at += len(body)
        self.text = b"".join(blobs)
        page = bytearray(0x1000)
        page[TABLE - RODATA:TABLE - RODATA + len(table)] = table
        self.page, self.part, self.cells = bytes(page), part, sorted(cells)
        if not reach:
            self.references_into = self.reaches_into = None

    def function(self, address: int) -> bytes:
        return self.text[address - TEXT:address - TEXT + self.sizes[address]]

    def data_at(self, address: int, size: int):
        if RODATA <= address and address + size <= RODATA + len(self.page):
            return self.page[address - RODATA:address - RODATA + size]
        return None

    def region(self, address: int, size: int = 1):
        return self.part if self.data_at(address, size) is not None else None

    def plt_import(self, address: int):
        return None

    def reaches_into(self, lo: int, hi: int, own=(0, 0)):
        functions = sorted((a, a + n) for a, n in self.sizes.items())
        return asmdiff.Reach(self.text, TEXT, functions, self.cells).reaches_into(lo, hi, own)

    def references_into(self, lo: int, hi: int, own=(0, 0)):
        return [a for a, _why in self.reaches_into(lo, hi, own)]


def outside(make):
    make.outside = True
    return make


@unittest.skipUnless(asmdiff, "needs pyelftools")
class Decode(unittest.TestCase):
    def table(self, words=DISPATCH, **kw):
        res = ours(words, **kw)
        return asmdiff.value_table(res, code(words), PAGE_OFF, LO_OFF)

    def test_the_compilers_dispatch_decodes(self):
        t = self.table()
        self.assertEqual((t.width, t.count, t.load, t.data), (4, 3, 32, VALUES))

    def test_the_project_compilers_shape_decodes(self):
        res = ours(LLVM9, page_off=LLVM9_PAGE, lo_off=LLVM9_LO)
        t = asmdiff.value_table(res, code(LLVM9), LLVM9_PAGE, LLVM9_LO)
        self.assertEqual((t.width, t.count, t.load), (4, 3, 32))

    def test_a_refusal_says_why(self):
        def why(words=DISPATCH, **kw):
            return asmdiff.value_table_why(ours(words, **kw), code(words), PAGE_OFF, LO_OFF)
        self.assertIsInstance(why(), asmdiff.ValueTable)
        self.assertIn("2 sections of our object point into the table", why(users=2))
        self.assertIn("holds relocations", why(table_relocs={0: asmdiff.ObjReloc(257, "x", 0)}))
        self.assertIn("not plain read-only data", why(symbol=".rodata.str1.1"))
        words = list(DISPATCH)
        words[11] = 0xD61F0100                            # br x8
        self.assertIn("indirect jump", why(words))
        words = list(DISPATCH)
        words[3] = 0x71000D1F                             # cmp w8, #3: four entries
        self.assertIn("4 entries of 4 bytes, more than our table's 12 bytes", why(words))

    def test_only_the_entries_the_compare_allows_are_compared(self):
        t = self.table(table=VALUES + b"\xee" * 8)   # whatever follows in our .rodata is not the table
        self.assertEqual(t.data, VALUES)

    def test_b_hs_allows_k_entries(self):
        words = list(DISPATCH)
        words[3], words[4] = 0x71000D1F, 0x540000C2      # cmp w8, #3; b.hs 40
        self.assertEqual(self.table(words).count, 3)

    def test_a_compare_allowing_more_than_our_table_holds_is_not_decoded(self):
        words = list(DISPATCH)
        words[3] = 0x71000D1F                             # cmp w8, #3; b.hi: four entries, ours holds three
        self.assertIsNone(self.table(words))

    def test_other_widths(self):
        words = list(DISPATCH)
        words[8] = 0xBC687920                             # ldr s0, [x9, x8, lsl #2]
        self.assertEqual(self.table(words).width, 4)
        words[8] = 0xF8687920                             # ldr x0, [x9, x8, lsl #3]
        self.assertIsNone(self.table(words))              # three 8-byte entries: ours holds 12 bytes
        self.assertEqual(self.table(words, table=VALUES * 2).count, 3)
        words[8] = 0x38684920                             # ldrb w0, [x9, w8, uxtw]
        self.assertEqual(self.table(words).width, 1)

    def test_a_64_bit_index_must_be_bounded_in_all_its_bits(self):
        words = list(DISPATCH)
        words[2], words[7] = NOP, NOP                     # no 32-bit write before the compare, no `and`
        self.assertIsNone(self.table(words))              # lsl: the upper half of x8 is not known
        words[8] = 0xB8685920                             # ldr w0, [x9, w8, uxtw #2]: the low half only
        self.assertEqual(self.table(words).count, 3)
        words[8], words[7] = 0xB8687920, 0x2A0803E8        # lsl again, after mov w8, w8 (zero-extends)
        self.assertEqual(self.table(words).count, 3)
        words[7] = 0xD3403D08                             # ubfx x8, x8, #0, #16 (the low 16 bits)
        self.assertEqual(self.table(words).count, 3)
        words[7] = 0xD340FD08                             # ubfx x8, x8, #0, #64: all of it, no bound
        self.assertIsNone(self.table(words))
        words[7] = 0xD3441D08                             # ubfx x8, x8, #4, #4: not from bit 0
        self.assertIsNone(self.table(words))
        words[7] = 0x93403D08                             # sxth x8, w8: the project compiler's; entries 0-2
        self.assertEqual(self.table(words).count, 3)       # keep bit 15 clear, so x8 is the index
        words[7] = 0x93401D08                             # sxtb x8, w8: entries 0-2 keep bit 7 clear too
        self.assertEqual(self.table(words).count, 3)
        words[3] = 0x7102011F                             # cmp w8, #128: 129 entries, so bit 7 may be set
        self.assertIsNone(self.table(words, table=VALUES * 43))
        words[7] = 0x93403D08                             # sxth: bit 15 stays clear for 129 entries
        self.assertEqual(self.table(words, table=VALUES * 43).count, 129)
        words[7], words[3] = NOP, 0xF100091F               # a 64-bit compare bounds all of it
        self.assertEqual(self.table(words).count, 3)

    def test_the_index_and_the_table_register_must_not_change_in_between(self):
        words = list(DISPATCH)
        words[7] = 0x11000508                             # add w8, w8, #1 after the compare
        self.assertIsNone(self.table(words))
        words[7] = mov_x(9, 0)                            # the table register rewritten
        self.assertIsNone(self.table(words))

    def test_a_branch_into_the_dispatch_is_not_decoded(self):
        words = list(DISPATCH)
        words[11] = b(-4)                                 # at 44: b 28, past the compare
        self.assertIsNone(self.table(words))
        words[11] = 0xD61F0100                            # br x8: targets the code does not say
        self.assertIsNone(self.table(words))

    def test_a_shared_or_relocated_or_unmatched_table_is_not_decoded(self):
        self.assertIsNone(self.table(users=2))           # another function's section points into it too
        self.assertIsNone(self.table(users=0))
        self.assertIsNone(self.table(table_relocs={0: asmdiff.ObjReloc(257, "x", 0)}))   # addresses, not values
        self.assertIsNone(self.table(symbol=".rodata.str1.1"))
        self.assertIsNone(self.table(symbol=".data"))
        self.assertIsNone(self.table(diff=[1]))          # bytes that differ: equiv_test's to judge

    def test_an_index_scaled_before_the_load_decodes(self):
        t = self.table(PRESCALED)
        self.assertEqual((t.width, t.count, t.load, t.data), (4, 3, 32, VALUES))
        for shift in (0xD37E7D0A,                         # ubfiz x10, x8, #2, #32
                      0x531E750A,                         # lsl w10, w8, #2
                      0xD37EF50A):                        # lsl x10, x8, #2 (x8 bounded in all 64 bits: the add at 8)
            words = list(PRESCALED)
            words[7] = shift
            self.assertEqual(self.table(words).count, 3, f"{shift:#x}")
        words = list(PRESCALED)
        words[8] = 0xBC6A6920                             # ldr s0, [x9, x10]
        self.assertEqual(self.table(words).width, 4)
        words[8] = 0xB86A4920                             # ldr w0, [x9, w10, uxtw]
        self.assertEqual(self.table(words).width, 4)
        words[7], words[8] = 0x937E7D08, 0xB8686920       # in place: sbfiz x8, x8, #2, #32; ldr w0, [x9, x8]
        self.assertEqual(self.table(words).count, 3)

    def test_one_index_scaled_once_for_three_tables(self):
        res = ours_tables(SHARED, SHARED_TABLES)
        found = [asmdiff.value_table(res, code(SHARED), page_off, lo_off) for page_off, lo_off, _ in SHARED_TABLES]
        self.assertEqual([(t.width, t.count, t.load, t.data) for t in found],
                         [(4, 3, load, table) for load, (_, _, table) in zip((40, 44, 48), SHARED_TABLES)])

    def test_a_shift_other_than_the_entry_width_is_not_decoded(self):
        def why(words, **kw):
            return asmdiff.value_table_why(ours(words, **kw), code(words), PAGE_OFF, LO_OFF)
        words = list(PRESCALED)
        words[7] = 0x937D7D0A                             # sbfiz x10, x8, #3, #32: 8 bytes a step, entries of 4
        self.assertIn("scales the index by 8, not the entry's 4 bytes", why(words))
        words[7] = 0xD37FF90A                             # lsl x10, x8, #1
        self.assertIn("scales the index by 2, not the entry's 4 bytes", why(words))
        words[7], words[8] = 0xD37EF50A, 0xF86A6920       # lsl x10, x8, #2; ldr x0, [x9, x10]: entries of 8
        self.assertIn("scales the index by 4, not the entry's 8 bytes", why(words, table=VALUES * 2))
        words[8] = 0x786A6920                             # ldrh w0, [x9, x10]: entries of 2
        self.assertIn("scales the index by 4, not the entry's 2 bytes", why(words))
        words[7], words[8] = 0x937E7D0A, 0xB86A7920       # sbfiz, then the load's own lsl #2 too: scaled twice
        self.assertIn("does not follow a compare of the load's index", why(words))

    def test_a_scaled_index_keeps_the_other_conditions(self):
        def why(words, page_off=PAGE_OFF, lo_off=LO_OFF, **kw):
            res = ours(words, page_off=page_off, lo_off=lo_off, **kw)
            return asmdiff.value_table_why(res, code(words), page_off, lo_off)
        words = list(PRESCALED)
        words[2], words[7] = 0x937E7D0A, NOP              # the shift before the compare
        self.assertIn("by a shift after the compare", why(words))
        words = list(PRESCALED)
        words[7] = 0x937E7D6A                             # sbfiz x10, x11: not the compared index
        self.assertIn("does not follow a compare of the load's index", why(words))
        words[7] = 0x937E7D2A                             # sbfiz x10, x9: the table register
        self.assertIn("the zero register or the table register", why(words))
        words = list(PRESCALED)
        words[2], words[7] = NOP, 0xD37EF50A              # lsl x10, x8, #2 takes all 64 bits; nothing bounds the top
        self.assertIn("upper half nothing bounds", why(words))
        words[7] = 0x937E7D0A                             # sbfiz #2, #32 takes the low 32, which the compare bounds
        self.assertEqual(why(words).count, 3)
        words[7], words[3] = 0xD37EF50A, 0xF100091F       # lsl x10 after a 64-bit compare
        self.assertEqual(why(words).count, 3)
        words = list(PRESCALED)
        words[7] = 0x937E050A                             # sbfiz x10, x8, #2, #2: entry 2 sets the field's sign bit
        self.assertIn("sign bit the compare does not keep clear", why(words))
        words[7] = 0xD37E050A                             # ubfiz x10, x8, #2, #2: entries 0-2 fit in two bits
        self.assertEqual(why(words).count, 3)
        words = list(PRESCALED)
        words[11] = b(-4)                                 # at 44: b 28, onto the shift
        self.assertIn("a branch of the function lands", why(words))
        # Between the shift and the third table's load: the index rewritten, or the table register
        words = list(SHARED)
        words[10] = 0x11000508                            # add w8, w8, #1 after the shift
        self.assertIn("not scaled to the entry", why(words, 32, 36, table=SHARED_TABLES[2][2]))
        words = list(SHARED)
        words[11] = mov_x(11, 0)                          # mov x11, x0
        self.assertIn("table register is written", why(words, 32, 36, table=SHARED_TABLES[2][2]))


@unittest.skipUnless(asmdiff, "needs pyelftools")
class Compare(unittest.TestCase):
    def report(self, *, res=None, **kw):
        original = ModuleOriginal(**kw)
        return asmdiff.check_relocs(res or ours(), original, lambda sym: None)

    def assertChecked(self, rep):
        self.assertEqual((rep.checked["valuetable"], dict(rep.unchecked), rep.mismatches), (1, {}, []))

    def assertUnchecked(self, rep):
        self.assertEqual((rep.checked["valuetable"], dict(rep.unchecked), rep.mismatches), (0, {"section": 1}, []))
        self.assertEqual(rep.sections, [(".rodata", "section")])

    def test_the_same_table_nobody_else_reaches_is_checked(self):
        self.assertChecked(self.report())

    def test_an_index_scaled_before_the_load_meets_the_same_three_conditions(self):
        self.assertChecked(self.report(res=ours(PRESCALED), words=PRESCALED))
        rep = self.report(res=ours(PRESCALED), words=PRESCALED, table=struct.pack("<3I", 2, 4, 1))
        self.assertEqual([(m.kind, m.actual) for m in rep.mismatches], [("valuetable", TABLE)])
        same = lambda at: [adrp(8, at, TABLE), add(8, 8, TABLE & 0xFFF), 0xB8605900, RET]   # ldr w0, [x8, w0, uxtw #2]
        self.assertUnchecked(self.report(res=ours(PRESCALED), words=PRESCALED, others=[same]))
        self.assertUnchecked(self.report(res=ours(PRESCALED, users=2), words=PRESCALED))

    def test_a_different_entry_fails(self):
        rep = self.report(table=struct.pack("<3I", 2, 4, 1))
        self.assertEqual([(m.kind, m.actual) for m in rep.mismatches], [("valuetable", TABLE)])
        self.assertIn("the original's entry 1 differs", asmdiff.format_mismatch(rep.mismatches[0]))

    def test_a_table_outside_read_only_data_fails(self):
        rep = self.report(part="data")
        self.assertIn("not in the module's read-only data", asmdiff.format_mismatch(rep.mismatches[0]))

    def test_an_original_that_cannot_say_who_reaches_it_leaves_it_unchecked(self):
        self.assertUnchecked(self.report(reach=False))

    def test_another_function_forming_its_address_leaves_it_unchecked(self):
        same = lambda at: [adrp(8, at, TABLE), add(8, 8, TABLE & 0xFFF), 0xB8605900, RET]   # ldr w0, [x8, w0, uxtw #2]
        self.assertUnchecked(self.report(others=[same]))

    def test_loads_at_an_offset_from_the_page(self):
        into = lambda at: [adrp(8, at, TABLE), ldr_w(0, 8, 0x20C), RET]
        away = lambda at: [adrp(8, at, TABLE), ldr_w(0, 8, 0x100), RET]
        self.assertUnchecked(self.report(others=[into]))
        self.assertChecked(self.report(others=[away]))

    def test_any_other_use_of_the_page_counts(self):
        copied = lambda at: [adrp(8, at, TABLE), mov_x(1, 8), RET]
        passed = lambda at: [adrp(1, at, TABLE), bl(-100), RET]
        returned = lambda at: [adrp(0, at, TABLE), RET]
        for other in (copied, passed, returned):
            self.assertUnchecked(self.report(others=[other]))

    def test_addresses_formed_from_the_page(self):
        derived_into = lambda at: [adrp(8, at, TABLE), add(8, 8, 0x200), ldr_w(0, 8, 8), RET]
        derived_away = lambda at: [adrp(8, at, TABLE), add(0, 8, 0x100), ldr_w(1, 0, 4), bl(-100), RET]
        self.assertUnchecked(self.report(others=[derived_into]))
        self.assertChecked(self.report(others=[derived_away]))   # another object's address, passed on

    def test_an_add_into_the_pages_own_register_forms_an_address(self):
        # adrp x8; add x8, x8, #lo: the usual way to address another object on the page (the review of 2026-12-14
        # found the table refused; this add was taken for a store of the page)
        other = lambda at: [adrp(8, at, TABLE), add(8, 8, 0x100), ldr_w(0, 8, 4), RET]
        self.assertChecked(self.report(others=[other]))

    def test_the_page_is_followed_until_overwritten(self):
        killed = lambda at: [adrp(8, at, TABLE), movz_w(8, 1), add(0, 8, TABLE & 0xFFF), RET]
        self.assertChecked(self.report(others=[killed]))

    def test_branches_and_calls_are_followed(self):
        branch = lambda at: [adrp(8, at, TABLE), cbz_w(0, 2), RET, ldr_w(0, 8, 0x20C), RET]
        kept = lambda at: [adrp(19, at, TABLE), bl(-100), ldr_w(0, 19, 0x208), RET]
        lost = lambda at: [adrp(9, at, TABLE), bl(-100), ldr_w(0, 9, 0x208), RET]   # x9 does not survive a call
        self.assertUnchecked(self.report(others=[branch]))
        self.assertUnchecked(self.report(others=[kept]))
        self.assertChecked(self.report(others=[lost]))

    def test_an_indirect_jump_with_the_page_live_counts(self):
        jump = lambda at: [adrp(8, at, TABLE), 0xD61F0020]   # br x1
        self.assertUnchecked(self.report(others=[jump]))

    def test_adr_literal_and_data_cells_count(self):
        near = lambda at: [adr(0, at, TABLE + 4), RET]
        self.assertUnchecked(self.report(others=[near]))
        self.assertUnchecked(self.report(cells=[(TABLE + 8, RODATA + 0x800)]))
        self.assertChecked(self.report(cells=[(TABLE + 12, RODATA + 0x800)]))   # just past the table

    def test_code_outside_every_known_function_is_followed_like_a_function(self):
        # (no FDE gives its bounds: the stretch between the known functions around it stands for them)
        away = outside(lambda at: [adrp(8, at, TABLE), ldr_w(0, 8, 0x100), RET])
        returned = outside(lambda at: [adrp(0, at, TABLE), RET])
        into = outside(lambda at: [adrp(8, at, TABLE), ldr_w(0, 8, 0x20C), RET])
        self.assertChecked(self.report(others=[away]))
        self.assertUnchecked(self.report(others=[returned]))
        self.assertUnchecked(self.report(others=[into, [RET]]))   # a known function after it bounds it

    def test_another_functions_jump_table_on_the_same_page(self):
        # A switch's jump table at RODATA + 0x100, its base live at the `br`: followed from every instruction of the
        # function (where the jump may land), it reaches only its own table.
        def jumps(at, case=movz_w(0, 1)):
            return [adrp(9, at, TABLE), add(9, 9, 0x100), 0x71000C1F,   # cmp w0, #3
                    0x54000108,                                         # b.hi +8 words
                    adr(10, at + 16, at + 32), 0x3860692B,              # adr x10, cases; ldrb w11, [x9, x0]
                    0x8B0B094A, 0xD61F0140,                             # add x10, x10, x11, lsl #2; br x10
                    case, RET, movz_w(0, 2), RET]
        self.assertChecked(self.report(others=[jumps]))
        # a case that loads at an offset from the jump table's base into the value table counts
        into = lambda at: jumps(at, ldr_w(0, 9, 0x10C))
        rep = self.report(others=[into])
        self.assertUnchecked(rep)
        self.assertIn("an address live at an indirect jump may reach the table", rep.notes[0][1])

    def test_the_project_compilers_shape_with_neighbours(self):
        # the function the review of 2026-12-14 found unverified, as LLVM 9 lays it out (synthetic bytes, a made-up
        # table), among a jump-table dispatch and code without known bounds that use the same page for other objects
        res = ours(LLVM9, page_off=LLVM9_PAGE, lo_off=LLVM9_LO)
        neighbours = [lambda at: [adrp(8, at, TABLE), add(8, 8, 0x100), 0xB8605900, 0xD61F0100],   # br x8
                      outside(lambda at: [adrp(1, at, TABLE), add(1, 1, 0x40), bl(-100), RET]),
                      [RET]]
        original = ModuleOriginal(LLVM9, others=neighbours, page_off=LLVM9_PAGE, lo_off=LLVM9_LO)
        rep = asmdiff.check_relocs(res, original, lambda sym: None)
        self.assertEqual((rep.checked["valuetable"], dict(rep.unchecked), rep.mismatches, rep.notes),
                         (1, {}, [], []))

    def test_an_unchecked_table_says_why(self):
        rep = self.report(others=[lambda at: [adrp(8, at, TABLE), 0xD61F0020]])   # br x1 with the page live
        self.assertEqual(rep.notes, [(PAGE_OFF, "not verified as a value table: decoded (3 entries of 4 bytes), but "
                                                f"1 other place(s) of the original may reach its table: "
                                                f"{TEXT + 48:#x} (the page is live at an indirect jump)")])
        rep = self.report(res=ours(users=2))
        self.assertEqual(rep.notes, [(PAGE_OFF, "not verified as a value table: 2 sections of our object point into "
                                                "the table (a private table has one: the function's)")])
        rep = self.report(reach=False)
        self.assertIn("the original cannot say what else reaches its table", rep.notes[0][1])
        self.assertEqual(self.report().notes, [])

    def test_our_own_function_is_not_another(self):
        # the function's own adrp is the one it decodes; Reach leaves the function's own range out
        original = ModuleOriginal()
        functions = sorted((a, a + n) for a, n in original.sizes.items())
        reach = asmdiff.Reach(original.text, TEXT, functions, [])
        self.assertEqual(reach.references_into(TABLE, TABLE + 12), [TEXT + PAGE_OFF])
        self.assertEqual(reach.references_into(TABLE, TABLE + 12, (TEXT, TEXT + 48)), [])


@unittest.skipUnless(asmdiff, "needs pyelftools")
class Reasons(unittest.TestCase):
    """Why a table stayed unchecked reaches check.py's UNCHECKED line (asmdiff.py -v prints the same notes)."""

    def test_the_unchecked_line_names_why(self):
        scope = f"{TEXT:#x}"
        args = argparse.Namespace(update=False, raise_reloc_ceiling=None, version="2.1.0", reloc_class=None,
                                  raise_why=None, raised_by=None, own_table_compared=None)
        out = io.StringIO()
        with tempfile.TemporaryDirectory() as d:
            path, table = Path(d) / "reloc_ceiling.csv", Path(d) / "reloc_classes.csv"
            reloc_ceiling.write({}, path)
            table.write_text("class,approved,decided,what\nother,no,,g\n", encoding="utf-8")
            with mock.patch.object(reloc_ceiling, "PATH", path), \
                    mock.patch.object(reloc_ceiling, "CLASSES_PATH", table), contextlib.redirect_stdout(out):
                rises = check.unchecked_ratchet(
                    Counter({(scope, "section"): 1}), {}, {scope: ("O", "fn_7100001000", 1.0)}, args, failed=False,
                    classes_of={scope: (Counter({"other": 1}), [])},
                    notes_of={scope: ["+0x18 not verified as a value table: the function has an indirect jump"]})
        self.assertEqual(rises, [(scope, "section", 1, 0)])
        self.assertIn("UNCHECKED  0x7100001000  fn_7100001000  section 1 > ceiling 0: +0x18 not verified as a value "
                      "table: the function has an indirect jump", out.getvalue())


@unittest.skipUnless(asmdiff, "needs pyelftools")
class ObjectUsers(unittest.TestCase):
    """ObjData.users from a hand-written object: how many sections point into each read-only range."""

    def setUp(self):
        from tools.tests.test_equiv_digest_rodata import write_elf
        self.write_elf = write_elf
        self.tmp = tempfile.TemporaryDirectory()
        self.addCleanup(self.tmp.cleanup)

    def objects(self, b_addend: int):
        dispatch = code([adrp(9), add(9, 9, 0), RET])
        sections = [{"name": ".text.fn_7100000100", "flags": 6, "data": dispatch},
                    {"name": ".text.fn_7100000200", "flags": 6, "data": dispatch},
                    {"name": ".rodata", "flags": 2, "data": VALUES + VALUES}]
        symbols = [("", 0, 0, 3, 0, ".rodata"),
                   ("fn_7100000100", 0, 12, 2, 1, ".text.fn_7100000100"),
                   ("fn_7100000200", 0, 12, 2, 1, ".text.fn_7100000200")]
        relas = {".text.fn_7100000100": [(0, 1, 275, 0), (4, 1, 277, 0)],
                 ".text.fn_7100000200": [(0, 1, 275, b_addend), (4, 1, 277, b_addend)]}
        path = Path(self.tmp.name) / f"{b_addend}.o"
        self.write_elf(path, sections, symbols, relas)
        return {f.symbol: f for f in asmdiff.read_object(path)}

    def test_each_function_its_own_table(self):
        fns = self.objects(12)
        self.assertEqual([(d.data, d.users) for d in fns["fn_7100000100"].rodata], [(VALUES, 1)])
        self.assertEqual([(d.data, d.users) for d in fns["fn_7100000200"].rodata], [(VALUES, 1)])

    def test_one_table_two_functions(self):
        # the compiler merges identical private constants: both functions then form the same address
        fns = self.objects(0)
        self.assertEqual([d.users for d in fns["fn_7100000100"].rodata], [2])
        self.assertEqual([d.users for d in fns["fn_7100000200"].rodata], [2])

    def test_users_is_not_part_of_the_verdict_digest(self):
        import equiv_test
        fn = self.objects(12)["fn_7100000100"]
        bare = tuple(asmdiff.ObjData(d.via, d.data, d.relocs) for d in fn.rodata)
        self.assertEqual(equiv_test.digest(fn.code, fn.relocs, fn.rodata),
                         equiv_test.digest(fn.code, fn.relocs, bare))


SWITCHES = """
struct S { char pad[12]; unsigned short type; };
extern "C" int fn_7100000100(const S* s) {
    switch (s->type) { case 0x2201: return 2; case 0x2202: return 3; case 0x2203: return 1; default: return 0; }
}
extern "C" int fn_7100000200(int x) {
    switch (x) { case 10: return 1; case 11: return -3; case 12: return 9; case 13: return 4; case 14: return 7;
                 case 15: return 2; default: return 5; }
}
extern "C" int fn_7100000300(int x) {
    switch (x) { case 10: return 1; case 11: return -3; case 12: return 9; case 13: return 4; case 14: return 7;
                 case 15: return 2; default: return 5; }
}
struct V { float a; float b; int c; };
extern "C" void fn_7100000400(V* v, int id) {
    float a, b; int c;
    switch (id) {
    case 2: a = 1.5f; b = 2.0f; c = 7; break;
    case 3: a = 0.25f; b = -1.0f; c = 3; break;
    case 4: a = 8.0f; b = 0.5f; c = 9; break;
    case 5: a = 3.0f; b = 6.0f; c = 1; break;
    case 6: a = 0.75f; b = 4.0f; c = 2; break;
    default: return;
    }
    v->a = a; v->b = b; v->c = c;
}
"""


@unittest.skipUnless(asmdiff and fetch_toolchains.clang_path(buildcfg.COMPILER).is_file(),
                     "needs the project compiler and pyelftools")
class Compiled(unittest.TestCase):
    """The project compiler's own switch value tables: the decoder reads what it emits."""

    @classmethod
    def setUpClass(cls):
        d = Path(tempfile.mkdtemp())
        src, obj = d / "values.cpp", d / "values.o"
        src.write_text(SWITCHES, encoding="utf-8")
        subprocess.run(buildcfg.cxx_command(src, obj), check=True)
        cls.fns = {f.symbol: f for f in asmdiff.read_object(obj)}

    def decode(self, symbol: str):
        fn = self.fns[symbol]
        page_off = next(o for o, r in sorted(fn.relocs.items()) if r.section and r.type == 275)
        lo_off = next(o for o, r in sorted(fn.relocs.items()) if o > page_off and r.type == 277)
        address = int(symbol[3:], 16)
        res = asmdiff.FunctionResult(symbol, address, len(fn.code), len(fn.code), relocs=fn.relocs,
                                     rodata=fn.rodata, section=fn.section)
        return fn, res, page_off, lo_off

    def test_a_private_table_decodes_and_checks(self):
        fn, res, page_off, lo_off = self.decode("fn_7100000100")
        table = asmdiff.value_table(res, fn.code, page_off, lo_off)
        # (this test's own switch, compiled here: its words name what the decoder did not take, never game code)
        self.assertIsNotNone(table, f"page at {page_off}, low half at {lo_off}: "
                             + " ".join(f"{w:08x}" for w in struct.unpack(f"<{len(fn.code) // 4}I", fn.code))
                             + f"; rodata {[(d.via, len(d.data), d.users, bool(d.relocs)) for d in fn.rodata]}")
        self.assertEqual((table.width, table.count, table.data), (4, 3, VALUES))
        words = [struct.unpack_from("<I", fn.code, o)[0] for o in range(0, len(fn.code), 4)]
        original = ModuleOriginal.__new__(ModuleOriginal)
        words[page_off // 4] = adrp(words[page_off // 4] & 31, 0x7100000100 + page_off, TABLE)
        words[lo_off // 4] = words[lo_off // 4] & ~(0xFFF << 10) & 0xFFFFFFFF | (TABLE & 0xFFF) << 10
        original.text, original.sizes, original.cells, original.part = code(words), {0x7100000100: len(fn.code)}, [], \
            "rodata"
        page = bytearray(0x1000)
        page[TABLE - RODATA:TABLE - RODATA + 12] = VALUES
        original.page = bytes(page)
        original.function = lambda address: original.text
        original.references_into = lambda lo, hi, own=(0, 0): asmdiff.Reach(
            original.text, 0x7100000100, [(0x7100000100, 0x7100000100 + len(fn.code))], []).references_into(lo, hi, own)
        rep = asmdiff.check_relocs(res, original, lambda sym: None)
        self.assertEqual((rep.checked["valuetable"], rep.unchecked["section"], rep.mismatches), (1, 0, []))

    def test_identical_tables_merged_into_one_are_shared(self):
        addends = set()
        for symbol in ("fn_7100000200", "fn_7100000300"):
            fn, res, page_off, lo_off = self.decode(symbol)
            addends.add(fn.relocs[page_off].addend)
            self.assertEqual([d.users for d in fn.rodata], [2], symbol)
            self.assertIsNone(asmdiff.value_table(res, fn.code, page_off, lo_off))
        self.assertEqual(len(addends), 1)   # one table, at one place in .rodata

    def test_three_tables_read_with_one_scaled_index(self):
        # the compiler scales the index once for the three loads (the scaled index has several uses), which then add
        # it unshifted
        fn, res, _, _ = self.decode("fn_7100000400")
        found = []
        for page_off, r in sorted(fn.relocs.items()):
            if r.section and r.type == 275:
                lo_off = next(o for o, r2 in sorted(fn.relocs.items()) if o > page_off and r2.type == 277
                              and r2.addend == r.addend)
                found.append(asmdiff.value_table_why(res, fn.code, page_off, lo_off))
        self.assertEqual(sorted((t.width, t.count, t.data) for t in found if isinstance(t, asmdiff.ValueTable)),
                         sorted([(4, 5, struct.pack("<5f", 1.5, 0.25, 8.0, 3.0, 0.75)),
                                 (4, 5, struct.pack("<5f", 2.0, -1.0, 0.5, 6.0, 4.0)),
                                 (4, 5, struct.pack("<5i", 7, 3, 9, 1, 2))]), found)


if __name__ == "__main__":
    unittest.main()
