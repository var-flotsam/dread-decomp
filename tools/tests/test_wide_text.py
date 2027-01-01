"""32-bit text (owner, 2026-12-31): check_relocs compares a 32-bit string literal with the original's as it does a
one-byte one (asmdiff.ObjReloc.wide), and a function's own 32-bit text in plain .rodata, the initial value Clang keeps
of a local array or struct, when it is private to the function, the code only loads from inside it and nothing else of
the original reaches it (asmdiff.plain_text, compare_plain_text). Other text must fail; anything else stays unchecked.

The code is assembled by hand and placed at made-up addresses, with made-up texts, so no game data is involved. One
case compiles a small source with the project compiler, and is skipped without it."""

import struct
import subprocess
import tempfile
import unittest
from pathlib import Path

from tools.tests import _path  # noqa: F401
import buildcfg
import fetch_toolchains

from tools.tests.test_value_tables import (LLVM9, LLVM9_LO, LLVM9_PAGE, NOP, RET, RODATA, TABLE, TEXT, ModuleOriginal,
                                           add, adrp, b, bl, cbz_w, code, ldr_w, mov_x, ours)

try:
    import asmdiff
except ImportError:  # pyelftools missing
    asmdiff = None


def u32(text: str) -> bytes:
    return (text + "\0").encode("utf-32-le")


TEXT32 = u32("ab")
LDR_X8_X9 = 0xF9400128           # ldr x8, [x9]
LOAD = [
    adrp(9),                     # 0  adrp x9, text
    add(9, 9, 0),                # 4  add  x9, x9, :lo12:text
    mov_x(10, 9),                # 8  mov  x10, x9
    LDR_X8_X9,                   # 12 ldr  x8, [x9]
    0xF9000008,                  # 16 str  x8, [x0]
    ldr_w(8, 10, 8),             # 20 ldr  w8, [x10, #8]
    0xB9000808,                  # 24 str  w8, [x0, #8]
    RET,                         # 28
]


@unittest.skipUnless(asmdiff, "needs pyelftools")
class Literal(unittest.TestCase):
    """A reference to a 32-bit string literal (.rodata.str4.4)."""

    def report(self, wide, theirs, at=TABLE, part="rodata", pair=True):
        words = [adrp(1, TEXT, at), add(1, 1, at & 0xFFF), RET]
        original = ModuleOriginal(part=part)
        original.text, original.sizes = code(words), {TEXT: 12}
        page = bytearray(b"\xee" * 0x1000)
        page[at - RODATA:at - RODATA + len(theirs)] = theirs
        original.page = bytes(page)
        relocs = {0: asmdiff.ObjReloc(275, ".rodata.str4.4", 0, section=True, wide=wide)}
        if pair:
            relocs[4] = asmdiff.ObjReloc(277, ".rodata.str4.4", 0, section=True, wide=wide)
        res = asmdiff.FunctionResult("fn_7100001000", TEXT, 12, 12, [], relocs, (), ".text.fn_7100001000")
        return asmdiff.check_relocs(res, original, lambda sym: None)

    def failed(self, *args, **kw) -> str:
        rep = self.report(*args, **kw)
        self.assertEqual((dict(rep.checked), dict(rep.unchecked), [m.kind for m in rep.mismatches]), ({}, {}, ["string"]))
        return asmdiff.format_mismatch(rep.mismatches[0])

    def test_the_same_text_is_checked(self):
        for text in ("%x", "", "\u00e9\u4e00"):
            with self.subTest(text):
                rep = self.report(u32(text), u32(text))
                self.assertEqual((dict(rep.checked), dict(rep.unchecked), rep.mismatches), ({"string": 1}, {}, []))

    def test_other_text_fails(self):
        self.assertIn('U"%x" -> original U"%f"', self.failed(u32("%x"), u32("%f")))
        self.assertIn('U"%x" -> original U"%xy"...', self.failed(u32("%x"), u32("%xy")))
        self.failed(u32("ab"), u32("a"))                          # a shorter one
        self.failed(u32(""), u32("a"))
        self.failed(u32("ab"), b"ab\0" + bytes(9))                # one-byte characters
        self.failed(u32("ab"), ("ab\0" + "\0" * 3).encode("utf-16-le"))

    def test_every_byte_counts(self):
        text = u32("ab")
        for i in range(len(text)):
            with self.subTest(i):
                self.failed(text, text[:i] + bytes([text[i] ^ 1]) + text[i + 1:])

    def test_another_place_fails(self):
        self.assertIn("read-only data", self.failed(u32("ab"), u32("ab"), part="data"))
        self.assertIn("32-bit character", self.failed(u32("ab"), u32("ab"), at=TABLE + 2))

    def test_what_is_not_read_stays_unchecked(self):
        for kw in ({"wide": None}, {"wide": u32("ab"), "pair": False}):      # 16-bit text; a page alone
            with self.subTest(kw):
                rep = self.report(theirs=u32("ab"), **kw)
                self.assertEqual((dict(rep.checked), dict(rep.unchecked), rep.mismatches), ({}, {"string": 1}, []))

    def test_it_is_not_part_of_the_verdict_digest(self):
        import equiv_test
        R = asmdiff.ObjReloc
        plain, wide = (R(275, ".rodata.str4.4", 0, section=True, wide=w) for w in (None, u32("ab")))
        self.assertEqual(equiv_test.digest(b"\0" * 8, {0: plain}), equiv_test.digest(b"\0" * 8, {0: wide}))


@unittest.skipUnless(asmdiff, "needs pyelftools")
class Plain(unittest.TestCase):
    """A function's own 32-bit text in plain .rodata."""

    def report(self, theirs=TEXT32, words=LOAD, table=TEXT32, original=None, **kw):
        res = ours(words, table, page_off=0, lo_off=4, **kw)
        return asmdiff.check_relocs(res, ModuleOriginal(words, theirs, page_off=0, lo_off=4, **(original or {})),
                                    lambda sym: None)

    def unchecked(self, *args, **kw):
        rep = self.report(*args, **kw)
        self.assertEqual((dict(rep.checked), dict(rep.unchecked), rep.mismatches), ({}, {"section": 1}, []))

    def test_the_same_text_is_checked(self):
        rep = self.report()
        self.assertEqual((dict(rep.checked), dict(rep.unchecked), rep.mismatches), ({"text": 1}, {}, []))

    def test_every_byte_counts(self):
        for i in range(len(TEXT32)):
            with self.subTest(i):
                rep = self.report(TEXT32[:i] + bytes([TEXT32[i] ^ 1]) + TEXT32[i + 1:])
                self.assertEqual((dict(rep.checked), [m.kind for m in rep.mismatches]), ({}, ["text"]))
        self.assertIn('32-bit text U"ab" -> original U"ac"', asmdiff.format_mismatch(self.report(u32("ac")).mismatches[0]))

    def test_outside_read_only_data_fails(self):
        self.assertEqual([m.kind for m in self.report(original={"part": "data"}).mismatches], ["text"])

    def test_a_second_reference_to_the_same_text(self):
        words = LOAD[:-1] + LOAD
        res = ours(words, TEXT32, page_off=0, lo_off=4)
        res.relocs.update({28: res.relocs[0], 32: res.relocs[4]})
        original = ModuleOriginal(words, TEXT32, page_off=0, lo_off=4)
        for at, want in ((TABLE, {"text": 2}), (TABLE + 16, {"text": 1})):   # the second pair's own address is read
            second = list(struct.unpack(f"<{len(words)}I", original.text))
            second[7], second[8] = adrp(9, TEXT + 28, at), add(9, 9, at & 0xFFF)
            original.text = code(second)
            rep = asmdiff.check_relocs(res, original, lambda sym: None)
            self.assertEqual((dict(rep.checked), len(rep.mismatches)), (want, 2 - want["text"]))

    def test_data_that_is_no_text_stays_unchecked(self):
        pack = struct.pack
        for data in (bytes(4), pack("<3I", 97, 98, 99), pack("<4I", 97, 0, 98, 0), pack("<2I", 1, 0),
                     pack("<2I", 0x110000, 0), pack("<2I", 0xD800, 0), TEXT32 + b"\0\0", TEXT32 + bytes(4)):
            with self.subTest(data.hex()):
                self.unchecked(data, table=data)

    def test_shared_or_relocated_data_stays_unchecked(self):
        self.unchecked(users=2)
        self.unchecked(users=0)
        self.unchecked(table_relocs={0: asmdiff.ObjReloc(257, "x", 0)})
        self.unchecked(symbol=".rodata.fn_7100001000")

    def test_a_text_something_else_reaches_stays_unchecked(self):
        self.unchecked(original={"others": [lambda at: [adrp(8, at, TABLE), ldr_w(0, 8, 0x20C), RET]]})
        self.unchecked(original={"cells": [(TABLE + 4, 0x7100200000)]})
        self.unchecked(original={"reach": False})

    def test_any_other_use_of_its_address_stays_unchecked(self):
        """What a callee, a store or a register offset would read is not known to end with the text."""
        uses = {
            "a load past its end": {5: ldr_w(8, 10, 12)},
            "a load across its end": {5: 0xF9400548},                      # ldr x8, [x10, #8]
            "a load before it": {5: 0xB85FC148},                           # ldur w8, [x10, #-4]
            "an argument of a call": {2: mov_x(0, 9), 3: bl(4)},
            "the return value": {2: mov_x(0, 9), 4: NOP, 5: NOP, 6: NOP},
            "a stored copy": {4: 0xF9000009},                              # str x9, [x0]
            "a store into it": {4: 0xB9000128},                            # str w8, [x9]
            "a register offset": {5: 0xB8687948},                          # ldr w8, [x10, x8, lsl #2]
            "arithmetic": {5: 0xCB080148},                                 # sub x8, x10, x8
            "a compare": {5: 0xEB08015F},                                  # cmp x10, x8
            "an indexed load": {5: 0xB8404548},                            # ldr w8, [x10], #4
            "an indirect jump": {5: 0xD61F0100},                           # br x8
            "another copy, past a branch": {4: cbz_w(8, 2), 5: RET, 6: ldr_w(8, 10, 12)},
        }
        for name, change in uses.items():
            words = list(LOAD)
            for i, w in change.items():
                words[i] = w
            with self.subTest(name):
                self.unchecked(words=words)

    def test_every_path_is_followed(self):
        words = [*LOAD[:3], cbz_w(1, 3), LDR_X8_X9, b(2), ldr_w(8, 10, 8), RET]      # each way loads inside it
        self.assertEqual(dict(self.report(words=words).checked), {"text": 1})
        words[6] = ldr_w(8, 10, 12)
        self.unchecked(words=words)
        loop = [*LOAD[:3], ldr_w(8, 10, 0), add(10, 10, 4), cbz_w(8, -2), RET, RET]  # leaves the text as it goes round
        self.unchecked(words=loop)

    def test_a_call_keeps_only_what_survives_it(self):
        words = [*LOAD[:2], mov_x(19, 9), bl(4), ldr_w(8, 19, 8), RET]
        self.assertEqual(dict(self.report(words=words).checked), {"text": 1})
        words[4] = ldr_w(8, 19, 12)
        self.unchecked(words=words)

    def test_a_value_table_is_still_one(self):
        values = struct.pack("<3I", 97, 98, 0)                                   # (a table that is a text by its bytes)
        res = ours(LLVM9, values, page_off=LLVM9_PAGE, lo_off=LLVM9_LO)
        original = ModuleOriginal(LLVM9, values, page_off=LLVM9_PAGE, lo_off=LLVM9_LO)
        self.assertEqual(dict(asmdiff.check_relocs(res, original, lambda sym: None).checked), {"valuetable": 1})


SOURCE = """
struct Three { char32_t a, b, c; };
void take(const char32_t*);
void take16(const char16_t*);
void fill(Three*);
extern "C" void fn_7100000100() { take(U"%x"); }
extern "C" void fn_7100000200() { take16(u"%x"); }
extern "C" void fn_7100000300() { Three t = {'a', 'b', 0}; fill(&t); }
"""


@unittest.skipUnless(asmdiff and fetch_toolchains.clang_path(buildcfg.COMPILER).is_file(),
                     "needs the project compiler")
class Compiled(unittest.TestCase):
    """The project compiler's own 32-bit texts: read_object and plain_text read what it emits."""

    @classmethod
    def setUpClass(cls):
        d = Path(tempfile.mkdtemp())
        src, obj = d / "texts.cpp", d / "texts.o"
        src.write_text(SOURCE, encoding="utf-8")
        subprocess.run(buildcfg.cxx_command(src, obj), check=True)
        cls.fns = {f.symbol: f for f in asmdiff.read_object(obj)}

    def test_literals(self):
        self.assertEqual({(r.data, r.wide) for r in self.fns["fn_7100000100"].relocs.values() if r.section},
                         {(None, u32("%x"))})
        self.assertEqual({(r.data, r.wide) for r in self.fns["fn_7100000200"].relocs.values() if r.section},
                         {(None, None)})

    def test_an_initial_value(self):
        fn = self.fns["fn_7100000300"]
        page = next(o for o, r in sorted(fn.relocs.items()) if r.section and r.type == 275)
        low = next(o for o, r in sorted(fn.relocs.items()) if o > page and r.section and r.type == 277)
        res = asmdiff.FunctionResult(fn.symbol, 0x7100000300, len(fn.code), len(fn.code), relocs=fn.relocs,
                                     rodata=fn.rodata, section=fn.section)
        self.assertEqual(asmdiff.plain_text(res, fn.code, page, low, {}), u32("ab"))


if __name__ == "__main__":
    unittest.main()
