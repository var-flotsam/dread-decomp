"""The verdict digest covers the read-only data a function refers to (equiv_test.digest "a2", asmdiff.read_object's
ObjFunction.rodata; the review of 2026-12-01, V3), and --restamp moves a row to the new format only when its old
digest is of the code there is now. Objects are written by hand here (a minimal ELF64 relocatable): no compiler
and no game files."""
import struct
import tempfile
import unittest
from pathlib import Path
from types import SimpleNamespace

from tools.tests import _path  # noqa: F401
import asmdiff
import equiv_test

ALLOC, WRITE, EXEC = 2, 1, 4
ADRP, ADD_LO12, ABS64, CALL26 = 275, 277, 257, 283
CODE = b"".join(w.to_bytes(4, "little") for w in (0x90000008, 0x91000108, 0xD65F03C0))   # adrp; add; ret
CALL = b"".join(w.to_bytes(4, "little") for w in (0x94000000, 0xD65F03C0))               # bl; ret


def write_elf(path: Path, sections: list[dict], symbols: list[tuple], relas: dict[str, list[tuple]]) -> None:
    """A relocatable AArch64 ELF64 object. `sections`: {name, flags, data, entsize?} (PROGBITS, indices from 1);
    `symbols`: (name, value, size, type, bind, section name or None), locals first; `relas`: section name ->
    [(offset, symbol index (1-based, as in `symbols`), type, addend)]."""
    secs = [dict(s, type=1) for s in sections]
    index = {s["name"]: i + 1 for i, s in enumerate(secs)}
    strtab = b"\0"
    syms = struct.pack("<IBBHQQ", 0, 0, 0, 0, 0, 0)
    first_global = 1 + sum(1 for s in symbols if s[4] == 0)
    for name, value, size, typ, bind, sec in symbols:
        off = len(strtab)
        strtab += name.encode() + b"\0" if name else b""
        syms += struct.pack("<IBBHQQ", off if name else 0, bind << 4 | typ, 0, index[sec] if sec else 0, value, size)
    symtab_index = len(secs) + len(relas) + 1
    for name, rows in relas.items():
        data = b"".join(struct.pack("<QQq", o, s << 32 | t, a) for o, s, t, a in rows)
        secs.append({"name": f".rela{name}", "type": 4, "flags": 0, "data": data, "entsize": 24,
                     "link": symtab_index, "info": index[name]})
    secs.append({"name": ".symtab", "type": 2, "flags": 0, "data": syms, "entsize": 24,
                 "link": symtab_index + 1, "info": first_global})
    secs.append({"name": ".strtab", "type": 3, "flags": 0, "data": strtab})
    secs.append({"name": ".shstrtab", "type": 3, "flags": 0, "data": b""})
    shstr = b"\0"
    for s in secs:
        s["name_off"] = len(shstr)
        shstr += s["name"].encode() + b"\0"
    secs[-1]["data"] = shstr
    body = b""
    for s in secs:
        s["offset"] = 64 + len(body)
        body += s["data"] + b"\0" * (-len(s["data"]) % 8)
    shoff = 64 + len(body)
    head = b"\x7fELF" + bytes([2, 1, 1, 0]) + bytes(8)
    head += struct.pack("<HHIQQQIHHHHHH", 1, 183, 1, 0, 0, shoff, 0, 64, 0, 0, 64, len(secs) + 1, len(secs))
    table = bytes(64)
    for s in secs:
        table += struct.pack("<IIQQQQIIQQ", s["name_off"], s["type"], s["flags"], 0, s["offset"], len(s["data"]),
                             s.get("link", 0), s.get("info", 0), 8, s.get("entsize", 0))
    path.write_bytes(head + body + table)


class RodataDigest(unittest.TestCase):
    def setUp(self):
        self.tmp = tempfile.TemporaryDirectory()
        self.addCleanup(self.tmp.cleanup)
        self.n = 0

    def obj(self, sections, symbols, relas) -> dict[str, asmdiff.ObjFunction]:
        self.n += 1
        path = Path(self.tmp.name) / f"{self.n}.o"
        write_elf(path, sections, symbols, relas)
        return {f.symbol: f for f in asmdiff.read_object(path)}

    def switch(self, table: bytes, other: bytes, extra: bytes = b"\x09" * 8):
        """fn_7100000100 forms the address of its jump table (.rodata+0) and fn_7100000200 of its own (.rodata+4),
        as a compiler's .LJTI labels do: section-relative, no symbol of their own. `extra` is another section."""
        text = CODE + CODE
        sections = [{"name": ".text", "flags": ALLOC | EXEC, "data": text},
                    {"name": ".rodata", "flags": ALLOC, "data": table + other},
                    {"name": ".rodata.other", "flags": ALLOC, "data": extra}]
        symbols = [("", 0, 0, 3, 0, ".rodata"),
                   ("fn_7100000100", 0, 12, 2, 1, ".text"), ("fn_7100000200", 12, 12, 2, 1, ".text")]
        relas = {".text": [(0, 1, ADRP, 0), (4, 1, ADD_LO12, 0), (12, 1, ADRP, 4), (16, 1, ADD_LO12, 4)]}
        return self.obj(sections, symbols, relas)

    def test_a_jump_table_reaches_to_the_next_place_another_relocation_points_at(self):
        f = self.switch(b"\x01\x02\x03\x04", b"\x05\x06\x07\x08")["fn_7100000100"]
        self.assertEqual([d.data for d in f.rodata], [b"\x01\x02\x03\x04"])
        self.assertEqual(f.rodata[0].via, (0,))

    def test_a_changed_jump_table_changes_the_digest(self):
        a = self.switch(b"\x01\x02\x03\x04", b"\x05\x06\x07\x08")["fn_7100000100"]
        b = self.switch(b"\x01\x02\x03\x05", b"\x05\x06\x07\x08")["fn_7100000100"]
        self.assertEqual(a.code, b.code)
        self.assertNotEqual(equiv_test.digest_of(a), equiv_test.digest_of(b))
        # (the "a1" digest, the code and relocations only, could not tell them apart: the case "a2" closes)
        self.assertEqual(equiv_test.code_identity(a.code, a.relocs), equiv_test.code_identity(b.code, b.relocs))

    def test_unrelated_read_only_data_leaves_the_digest_alone(self):
        a = self.switch(b"\x01\x02\x03\x04", b"\x05\x06\x07\x08")["fn_7100000100"]
        b = self.switch(b"\x01\x02\x03\x04", b"\xff\xff\xff\xff")["fn_7100000100"]   # the other function's table
        c = self.switch(b"\x01\x02\x03\x04", b"\x05\x06\x07\x08", b"\x00" * 8)["fn_7100000100"]   # another section
        self.assertEqual(equiv_test.digest_of(a), equiv_test.digest_of(b))
        self.assertEqual(equiv_test.digest_of(a), equiv_test.digest_of(c))
        # and the other function's digest does change with its own table
        self.assertNotEqual(equiv_test.digest_of(self.switch(b"\x01\x02\x03\x04", b"\x05\x06\x07\x08")["fn_7100000200"]),
                            equiv_test.digest_of(self.switch(b"\x01\x02\x03\x04", b"\xff\x06\x07\x08")["fn_7100000200"]))

    def lookup(self, table: bytes, after: bytes = b"\xaa" * 4):
        """fn_7100000100 forms the address of a named constant object (a lookup table of 8 bytes) with a named
        object after it."""
        sections = [{"name": ".text", "flags": ALLOC | EXEC, "data": CODE},
                    {"name": ".rodata", "flags": ALLOC, "data": table + after}]
        symbols = [("_ZL5table", 0, 8, 1, 0, ".rodata"), ("_ZL5after", 8, 4, 1, 0, ".rodata"),
                   ("fn_7100000100", 0, 12, 2, 1, ".text")]
        return self.obj(sections, symbols, {".text": [(0, 1, ADRP, 0), (4, 1, ADD_LO12, 0)]})["fn_7100000100"]

    def test_a_named_lookup_table_counts_whole_by_its_symbol_s_size(self):
        f = self.lookup(bytes(range(8)))
        self.assertEqual([d.data for d in f.rodata], [bytes(range(8))])
        self.assertNotEqual(equiv_test.digest_of(f), equiv_test.digest_of(self.lookup(bytes(range(7)) + b"\x63")))
        self.assertEqual(equiv_test.digest_of(f), equiv_test.digest_of(self.lookup(bytes(range(8)), b"\xbb" * 4)))

    def pointers(self, callee: str):
        """fn_7100000100 forms the address of a table of pointers in .data.rel.ro whose entry the loader fills."""
        sections = [{"name": ".text", "flags": ALLOC | EXEC, "data": CODE},
                    {"name": ".data.rel.ro", "flags": ALLOC | WRITE, "data": bytes(8)}]
        symbols = [("_ZL8handlers", 0, 8, 1, 0, ".data.rel.ro"), ("fn_7100000100", 0, 12, 2, 1, ".text"),
                   (callee, 0, 0, 2, 1, None)]
        return self.obj(sections, symbols, {".text": [(0, 1, ADRP, 0), (4, 1, ADD_LO12, 0)],
                                            ".data.rel.ro": [(0, 3, ABS64, 0)]})["fn_7100000100"]

    def test_a_table_of_pointers_counts_by_what_its_entries_name(self):
        f = self.pointers("fn_7100000300")
        self.assertEqual(len(f.rodata), 1)
        self.assertEqual([r.symbol for r in f.rodata[0].relocs.values()], ["fn_7100000300"])
        self.assertNotEqual(equiv_test.digest_of(f), equiv_test.digest_of(self.pointers("fn_7100000400")))

    def test_writable_data_strings_and_calls_add_nothing(self):
        sections = [{"name": ".text", "flags": ALLOC | EXEC, "data": CODE + CALL},
                    {"name": ".data", "flags": ALLOC | WRITE, "data": bytes(8)},
                    {"name": ".rodata.str1.1", "flags": ALLOC | 0x30, "data": b"hi\0", "entsize": 1}]
        symbols = [("", 0, 0, 3, 0, ".data"), ("", 0, 0, 3, 0, ".rodata.str1.1"),
                   ("fn_7100000100", 0, 12, 2, 1, ".text"), ("fn_7100000200", 12, 8, 2, 1, ".text"),
                   ("fn_7100000900", 0, 0, 2, 1, None)]
        fs = self.obj(sections, symbols, {".text": [(0, 1, ADRP, 0), (4, 2, ADD_LO12, 0), (12, 5, CALL26, 0)]})
        self.assertEqual(fs["fn_7100000100"].rodata, ())
        self.assertEqual(fs["fn_7100000100"].relocs[4].data, b"hi\0")   # (the string: ObjReloc.data, as before)
        self.assertEqual(fs["fn_7100000200"].rodata, ())

    def test_the_new_format_has_its_own_prefix(self):
        f = self.lookup(bytes(8))
        self.assertTrue(equiv_test.digest_of(f).startswith(equiv_test.DIGEST + ":"))
        self.assertEqual(equiv_test.DIGEST, "a2")
        self.assertEqual(equiv_test.digests_of(f), (equiv_test.digest_of(f),))   # only today's format is current
        # with no read-only data the new digest still differs from the old one (another prefix)
        self.assertNotEqual(equiv_test.digest(CODE), equiv_test.code_identity(CODE))


class Restamp(unittest.TestCase):
    """--restamp writes today's digest only for a row whose old digest is of the code there is now."""

    def func(self, code=CODE, data=b"\x01\x02"):
        rodata = (asmdiff.ObjData((0,), data, {}),) if data else ()
        return SimpleNamespace(code=code, relocs={}, rodata=rodata)

    def row(self, d, verdict="proved"):
        return {"address": "0x7100000100", "digest": d, "verdict": verdict, "rules": str(equiv_test.RULES),
                "detail": "x"}

    def test_an_old_row_of_this_code_is_restamped(self):
        f = self.func()
        new, same, refused = equiv_test.restamp_plan({0x7100000100: self.row(equiv_test.code_identity(CODE))},
                                                     {0x7100000100: [f]})
        self.assertEqual(new, {0x7100000100: equiv_test.digest_of(f)})
        self.assertEqual((same, refused), ([], []))

    def test_a_legacy_row_of_this_code_is_restamped_too(self):
        new, _, refused = equiv_test.restamp_plan({1: self.row(equiv_test.legacy_digest(CODE))}, {1: [self.func()]})
        self.assertEqual((list(new), refused), ([1], []))

    def test_a_stale_row_is_refused_and_left_alone(self):
        table = {1: self.row(equiv_test.code_identity(CALL))}   # judged on other code
        new, same, refused = equiv_test.restamp_plan(table, {1: [self.func()]})
        self.assertEqual((new, same), ({}, []))
        self.assertEqual(refused[0][0], 1)
        self.assertIn("stale", refused[0][1])
        self.assertIn("no function of src/", equiv_test.restamp_plan(table, {})[2][0][1])

    def test_a_row_already_in_today_s_format_is_left_as_it_is(self):
        f = self.func()
        new, same, refused = equiv_test.restamp_plan({1: self.row(equiv_test.digest_of(f))}, {1: [f]})
        self.assertEqual((new, same, refused), ({}, [1], []))

    def test_a_row_of_today_s_format_whose_data_changed_is_refused(self):
        table = {1: self.row(equiv_test.digest_of(self.func(data=b"\x09")))}
        self.assertEqual(len(equiv_test.restamp_plan(table, {1: [self.func()]})[2]), 1)

    def test_a_restamped_row_is_current_and_an_old_one_is_not(self):
        f = self.func()
        old = self.row(equiv_test.code_identity(CODE))
        self.assertFalse(equiv_test.current(old, equiv_test.digests_of(f)))
        new, _, _ = equiv_test.restamp_plan({1: old}, {1: [f]})
        self.assertTrue(equiv_test.current({**old, "digest": new[1]}, equiv_test.digests_of(f)))


if __name__ == "__main__":
    unittest.main()
