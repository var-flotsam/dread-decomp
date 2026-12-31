"""tools/one_definition.py: the findings over made-up units, the IR type reader on made-up IR lines, an ELF object
with extended section indexes built here, port/sample_duplicates.txt, the known list's ratchet, and (with a clang++
that can target x86_64-linux-gnu) the whole reading on small sources compiled here as the tool compiles src/: two
bodies of one inline operator, as in #1159; inline functions that differ only in a local array, a jump table or a
same-named file-static helper or a file-static function a helper calls; one inline function each unit lays out
differently; one name with two types, structures of two sizes, vtables of two lengths. The sources are made up for
the tests (the reviews of pull request #1206, cases A to S, J3 to J7, T1 to T3 and V1)."""

import contextlib
import io
import os
import shutil
import struct
import subprocess
import sys
import tempfile
import time
import unittest
from pathlib import Path
from unittest import mock

from tools.tests import _path  # noqa: F401
import check
import one_definition as od
import port_sweep


def unit(source, strong=None, weak=None, functions=(), types=None, declared=()):
    return od.Unit(source, dict(strong or {}), dict(weak or {}), set(functions), dict(types or {}), set(declared))


class Find(unittest.TestCase):
    def test_a_strong_symbol_in_two_objects(self):
        found = od.find([unit("src/a.cpp", strong={"g_x": "1"}), unit("src/b.cpp", strong={"g_x": "1"})], {})
        self.assertEqual(found, [{"kind": "STRONG", "name": "g_x", "sources": ["src/a.cpp", "src/b.cpp"]}])

    def test_one_weak_name_with_two_bodies(self):
        units = [unit("src/a.cpp", weak={"_ZmlRK1Vf": "1"}), unit("src/b.cpp", weak={"_ZmlRK1Vf": "2"}),
                 unit("src/c.cpp", weak={"_ZmlRK1Vf": "1"})]
        found = od.find(units, {})
        self.assertEqual(len(found), 1)
        self.assertEqual(found[0]["kind"], "BODIES")
        self.assertEqual(found[0]["groups"], [["src/a.cpp", "src/c.cpp"], ["src/b.cpp"]])

    def test_one_weak_name_with_one_body_is_fine(self):
        self.assertEqual(od.find([unit("src/a.cpp", weak={"_Z1kf": "1"}), unit("src/b.cpp", weak={"_Z1kf": "1"})], {}), [])

    def test_a_strong_and_a_different_weak_body(self):
        found = od.find([unit("src/a.cpp", strong={"_Z1kf": "1"}), unit("src/b.cpp", weak={"_Z1kf": "2"})], {})
        self.assertEqual([f["kind"] for f in found], ["BODIES"])

    def test_one_function_under_two_signatures(self):
        units = [unit("src/a.cpp", functions={"_Z12fn_7100000010i"}), unit("src/b.cpp", functions={"_Z12fn_7100000010f"}),
                 unit("src/c.cpp", functions={"_Z12fn_7100000020v"})]
        names = {"_Z12fn_7100000010i": "fn_7100000010(int)", "_Z12fn_7100000010f": "fn_7100000010(float)",
                 "_Z12fn_7100000020v": "fn_7100000020()"}
        found = od.find(units, names)
        self.assertEqual(len(found), 1)
        self.assertEqual(found[0]["kind"], "SIGNATURES")
        self.assertEqual(found[0]["name"], "fn_7100000010")
        self.assertEqual(found[0]["symbols"], {"fn_7100000010(float)": ["src/b.cpp"], "fn_7100000010(int)": ["src/a.cpp"]})

    def test_a_constructors_variants_are_one_signature(self):
        names = {"_ZN17Unk_fn_710037415cC1Ev": "Unk_fn_710037415c::Unk_fn_710037415c()",
                 "_ZN17Unk_fn_710037415cC2Ev": "Unk_fn_710037415c::Unk_fn_710037415c()"}
        self.assertEqual(od.find([unit("src/a.cpp", functions=set(names))], names), [])

    def test_a_lambda_inside_the_function_is_not_the_function(self):
        names = {"_Z13fn_71011fe3d8Pv": "fn_71011fe3d8(void*)",
                 "_ZZ13fn_71011fe3d8PvENK3$_0clEv": "fn_71011fe3d8(void*)::$_0::operator()() const"}
        self.assertEqual(od.find([unit("src/a.cpp", functions=set(names))], names), [])

    def test_the_placeholder_beside_the_renamed_function(self):
        names = {"_Z13fn_7100227448v": "fn_7100227448()", "_ZN6CActor13refl_GetClassEv": "CActor::refl_GetClass()"}
        units = [unit("src/flag_id/f.cpp", functions={"_Z13fn_7100227448v"}),
                 unit("src/reflection/CActor.cpp", functions={"_ZN6CActor13refl_GetClassEv"})]
        self.assertEqual(od.find(units, names), [])  # without the function list, nothing ties the two
        found = od.find(units, names, {"CActor::refl_GetClass": "7100227448"})
        self.assertEqual([(f["kind"], f["name"]) for f in found], [("SIGNATURES", "fn_7100227448")])

    def test_two_real_names_alone_are_left_alone(self):
        names = {"_ZN4CFoo3SetEi": "CFoo::Set(int)", "_ZN4CFoo3SetEf": "CFoo::Set(float)"}
        units = [unit("src/a.cpp", functions={"_ZN4CFoo3SetEi"}), unit("src/b.cpp", functions={"_ZN4CFoo3SetEf"})]
        self.assertEqual(od.find(units, names, {"CFoo::Set": "7100000010"}), [])

    def test_one_name_with_two_types(self):
        units = [unit("src/a.cpp", types={"g_val": "i32"}), unit("src/b.cpp", types={"g_val": "float"}),
                 unit("src/c.cpp", types={"g_val": "i32", "g_other": "ptr"})]
        found = od.find(units, {})
        self.assertEqual([(f["kind"], f["name"]) for f in found], [("TYPES", "g_val")])
        self.assertEqual(found[0]["types"], {"float": ["src/b.cpp"], "i32": ["src/a.cpp", "src/c.cpp"]})
        self.assertEqual(od.count(found[0]), 2)

    def test_an_array_of_unknown_bound_matches_any_bound(self):
        units = [unit("src/a.cpp", types={"g_tab": "[0 x i32]"}), unit("src/b.cpp", types={"g_tab": "[4 x i32]"})]
        self.assertEqual(od.find(units, {}), [])
        units.append(unit("src/c.cpp", types={"g_tab": "[5 x i32]"}))
        self.assertEqual([f["kind"] for f in od.find(units, {})], ["TYPES"])
        units = [unit("src/a.cpp", types={"g_tab": "[0 x i32]"}), unit("src/b.cpp", types={"g_tab": "[4 x float]"})]
        self.assertEqual([f["kind"] for f in od.find(units, {})], ["TYPES"])

    def test_structure_names_are_not_compared(self):
        units = [unit("src/a.cpp", types={"g_s": "%UnkReflType", "_Z1fv": "void (ptr sret(%A))"}),
                 unit("src/b.cpp", types={"g_s": '%"base::reflection::CType"', "_Z1fv": "void (ptr sret(%B))"})]
        self.assertEqual(od.find(units, {}), [])
        units.append(unit("src/c.cpp", types={"g_s": "i32"}))
        found = od.find(units, {})
        self.assertEqual(found[0]["types"], {'%"base::reflection::CType" / %UnkReflType': ["src/a.cpp", "src/b.cpp"],
                                             "i32": ["src/c.cpp"]})

    def test_structures_of_other_sizes_are_compared(self):
        units = [unit("src/a.cpp", types={"_Z1fv": "void (ptr sret(%A#24))", "g_s": "%A#4"}),
                 unit("src/b.cpp", types={"_Z1fv": "void (ptr sret(%B#64))", "g_s": '%"{ i32 }"#4'})]
        self.assertEqual([(f["kind"], f["name"]) for f in od.find(units, {})], [("TYPES", "_Z1fv")])

    def test_a_variable_declared_as_a_smaller_structure(self):
        # A placeholder structure that names only the members a unit uses: no read past the object's end.
        defined = unit("src/a.cpp", types={"g_s": '%"base::CType"#224', "_ZTV1V": '%"{ [5 x ptr] }"#40'})
        smaller = unit("src/b.cpp", types={"g_s": "%UnkType#72", "_ZTV1V": '%"{ [4 x ptr] }"#32'},
                       declared={"g_s", "_ZTV1V"})
        found = od.find([defined, smaller], {})
        self.assertEqual([(f["kind"], f["name"]) for f in found], [("TYPES", "_ZTV1V")])  # a vtable: whole
        larger = unit("src/c.cpp", types={"g_s": "%UnkBig#256"}, declared={"g_s"})
        found = od.find([defined, smaller, larger], {})
        self.assertEqual(found[1]["types"], {'%"base::CType"#224 / %UnkType#72': ["src/a.cpp", "src/b.cpp"],
                                             "%UnkBig#256": ["src/c.cpp"]})
        scalar = unit("src/d.cpp", types={"g_s": "i32"}, declared={"g_s"})
        self.assertEqual(len(od.find([defined, scalar], {})), 1)  # not a structure: compared as before
        # declarations only: each structure no larger than the largest
        self.assertEqual(od.find([smaller, unit("src/c.cpp", types={"g_s": "%UnkBig#256"}, declared={"g_s"})], {}), [])
        # an array definition is an aggregate too
        array = unit("src/e.cpp", types={"g_t": "[8 x i32]"})
        self.assertEqual(od.find([array, unit("src/f.cpp", types={"g_t": "%UnkHead#8"}, declared={"g_t"})], {}), [])

    def test_w2_a_structure_declared_over_a_scalar(self):
        # The final review's W2: `int g` defined, `struct { float f; }` declared elsewhere, is two types.
        units = [unit("src/a.cpp", types={"g": "i32"}), unit("src/b.cpp", types={"g": "%W#4"}, declared={"g"})]
        self.assertEqual([(f["kind"], f["name"]) for f in od.find(units, {})], [("TYPES", "g")])
        units = [unit("src/a.cpp", types={"g": "i64"}, declared={"g"}), unit("src/b.cpp", types={"g": "%W#4"}, declared={"g"})]
        self.assertEqual([(f["kind"], f["name"]) for f in od.find(units, {})], [("TYPES", "g")])

    def test_shape_sizes(self):
        self.assertEqual(od.shape_size("%T#24"), 24)
        self.assertEqual(od.shape_size("[3 x %T#8]"), 24)
        self.assertEqual(od.shape_size("i32"), 4)
        self.assertIsNone(od.shape_size("%T#?"))
        self.assertIsNone(od.shape_size("void (ptr)"))

    def test_an_opaque_structure_matches_any_size(self):
        units = [unit("src/a.cpp", types={"g_s": "%A#?"}), unit("src/b.cpp", types={"g_s": "%B#24"})]
        self.assertEqual(od.find(units, {}), [])
        units.append(unit("src/c.cpp", types={"g_s": "%C#32"}))
        found = od.find(units, {})
        self.assertEqual(found[0]["types"], {"%A#? / %B#24": ["src/a.cpp", "src/b.cpp"], "%C#32": ["src/c.cpp"]})
        units = [unit("src/a.cpp", types={"g_t": "[0 x %A#?]"}), unit("src/b.cpp", types={"g_t": "[3 x %B#8]"})]
        self.assertEqual(od.find(units, {}), [])

    def test_an_address_only_declaration_matches_any_type(self):
        units = [unit("src/a.cpp", types={"g_x": "[0 x i8]"}), unit("src/b.cpp", types={"g_x": "%UnkThing"})]
        self.assertEqual(od.find(units, {}), [])

    def test_the_lifted_units_types_are_not_compared(self):
        units = [unit("src/lifted/lifted_000.cpp", types={"_Z13fn_7100000010v": "ptr ()"}, weak={"_Z1kv": "1"}),
                 unit("src/game/a.cpp", types={"_Z13fn_7100000010v": "void ()"}, weak={"_Z1kv": "2"})]
        self.assertEqual([f["kind"] for f in od.find(units, {})], ["BODIES"])


class IrTypes(unittest.TestCase):
    """The IR reader on lines of the forms clang writes (made up, not from any game source)."""

    def test_functions(self):
        ir = ("define linkonce_odr noundef ptr @_Z3getPv(ptr noundef %0) #0 comdat {\n"
              "declare void @foo_c(double noundef) #1\n"
              'declare noundef i32 @printf(ptr noundef, ...) #1\n'
              "define dso_local void @_Z1fv(ptr dead_on_unwind noalias writable sret(%struct.W.12) align 4 %0) #0 {\n"
              "define internal noundef i32 @_ZL1hv() #0 {\n"
              "declare void @llvm.memcpy.p0.p0.i64(ptr noalias writeonly captures(none), ptr, i64, i1 immarg) #2\n"
              'define weak_odr noundef range(i32 0, 2) i32 @"quoted\\2Ename"(i32 noundef zeroext %x) {\n'
              "declare { i64, i64 } @_Z4pairv() #1\n")
        self.assertEqual(od.ir_types(ir), {
            "_Z3getPv": "ptr (ptr)", "foo_c": "void (double)", "printf": "i32 (ptr, ...)",
            "_Z1fv": "void (ptr sret(%W#?))", "quoted.name": "i32 (i32)", "_Z4pairv": "{ i64, i64 } ()"})
        sized = "%struct.W.12 = type { i32, [5 x i8], ptr }\n" + ir
        self.assertEqual(od.ir_types(sized)["_Z1fv"], "void (ptr sret(%W#24))")

    def test_variables(self):
        ir = ("@g_inl = linkonce_odr global i32 0, comdat, align 4\n"
              "@g_val = external global float, align 4\n"
              "@__const._Z3tabi.t = private unnamed_addr constant [5 x i32] [i32 1, i32 2, i32 3, i32 4, i32 5]\n"
              "@g_s = external global %class.S.3, align 4\n"
              '@g_t = dso_local global %"struct.ns::T<int>.1" zeroinitializer, align 4\n'
              "@g_u = dso_local global { i32, [4 x i8] } { i32 1, [4 x i8] undef }, align 4\n"
              "@g_x = external global { i32, i32 }, align 4\n"
              "@g_arr = external global [0 x %struct.E], align 4\n"
              "@_ZN1SC1Ev = dso_local unnamed_addr alias void (ptr), ptr @_ZN1SC2Ev\n"
              "@g_tls = thread_local(initialexec) global i32 0, align 4\n")
        self.assertEqual(od.ir_types(ir), {
            "g_inl": "i32", "g_val": "float", "g_s": "%S#?", "g_t": '%"ns::T<int>"#?', "g_u": "%\"{ i32, [4 x i8] }\"#8",
            "g_x": '%"{ i32, i32 }"#8', "g_arr": "[0 x %E#?]", "g_tls": "i32"})
        sized = ('%"struct.ns::T<int>.1" = type { i8, i64 }\n%class.S.3 = type opaque\n'
                 "%struct.E = type <{ i8, i32 }>\n" + ir)
        got = od.ir_types(sized)
        self.assertEqual((got["g_t"], got["g_s"], got["g_arr"]), ('%"ns::T<int>"#16', "%S#?", "[0 x %E#5]"))

    def test_sizes(self):
        lay = od.Layouts(od.type_definitions(
            "%struct.A = type { i8, i64 }\n%struct.B = type { %struct.A, i32 }\n%struct.C = type { [3 x %struct.B] }\n"
            "%struct.D = type <{ i8, i64 }>\n%struct.F = type { x86_fp80, i1 }\n%struct.G = type { <4 x float>, i8 }\n"
            "%struct.H = type opaque\n%struct.I = type { %struct.H, i32 }\n%struct.J = type {}\n"))
        sizes = {n: lay.size("%struct." + n) for n in "ABCDFGHIJ"}
        self.assertEqual(sizes, {"A": "16", "B": "24", "C": "72", "D": "9", "F": "32", "G": "32", "H": "?",
                                 "I": "?", "J": "0"})
        self.assertEqual(lay.size("{ [5 x ptr] }"), "40")
        self.assertEqual(lay.size("i48"), "8")

    def test_a_vtable_definition_is_compared_by_size(self):
        ir = ("@_ZTV1V = dso_local unnamed_addr constant { [5 x ptr] } { [5 x ptr] [ptr null, ptr null, ptr @a,"
              " ptr @b, ptr @c] }, align 8\n"
              "@_ZTV1W = external unnamed_addr constant { [4 x ptr] }, align 8\n")
        self.assertEqual(od.ir_types(ir), {"_ZTV1V": '%"{ [5 x ptr] }"#40', "_ZTV1W": '%"{ [4 x ptr] }"#32'})

    def test_a_long_initializer_is_not_read_past_the_type(self):
        line = "@g_big = dso_local global [3 x i32] [" + ", ".join(["i32 7"] * 3000) + "], align 4\n"
        self.assertEqual(od.ir_types(line), {"g_big": "[3 x i32]"})


def elf_with_extended_indexes(missing_table: bool = False) -> bytes:
    """A relocatable ELF64 object whose header leaves the section count and the names' index to section 0 (as
    an object with more than 65,280 sections must) and whose one symbol has its section index in .symtab_shndx."""
    names = b"\0.shstrtab\0.symtab\0.strtab\0.symtab_shndx\0.text\0"
    strtab = b"\0f\0"
    text = b"\x90\x90\xc3\x00"
    symtab = bytes(24) + struct.pack("<IBBHQQ", 1, (od.STB_GLOBAL << 4) | od.STT_FUNC, 0, od.SHN_XINDEX, 0, 3)
    shndx = struct.pack("<II", 0, 5)
    blobs = [names, strtab, symtab, shndx, text]
    offsets, data = [], bytearray(64)
    for b in blobs:
        offsets.append(len(data))
        data += b
    while len(data) % 8:
        data += b"\0"
    shoff = len(data)
    count = 6
    sh_type = [3, 3, od.SHT_SYMTAB, 0 if missing_table else od.SHT_SYMTAB_SHNDX, 1]
    # section 0 carries the real count (size) and the names' index (link)
    data += struct.pack("<IIQQQQIIQQ", 0, 0, 0, 0, 0, count, 1, 0, 0, 0)
    name_at = [names.index(n) for n in (b".shstrtab", b".strtab", b".symtab", b".symtab_shndx", b".text")]
    links = [0, 0, 2, 3, 0]
    for i, b in enumerate(blobs):
        data += struct.pack("<IIQQQQIIQQ", name_at[i], sh_type[i], 6 if i == 4 else 0, 0, offsets[i], len(b),
                            links[i], 1 if i == 2 else 0, 1, 24 if i == 2 else 0)
    ident = b"\x7fELF" + bytes([2, 1, 1]) + bytes(9)
    header = ident + struct.pack("<HHIQQQIHHHHHH", 1, 62, 1, 0, 0, shoff, 0, 64, 0, 0, 64, 0, od.SHN_XINDEX)
    data[:64] = header
    return bytes(data)


class ExtendedSectionIndexes(unittest.TestCase):
    def test_read(self):
        elf = od.Elf.parse(elf_with_extended_indexes())
        self.assertEqual([s.name for s in elf.sections], ["", ".shstrtab", ".strtab", ".symtab", ".symtab_shndx", ".text"])
        f = elf.symbols[1]
        self.assertEqual((f.name, f.shndx, f.defined), ("f", 5, True))
        strong, weak, functions = od.definitions(elf)
        self.assertEqual((set(strong), weak, functions), ({"f"}, {}, {"f"}))

    def test_no_index_table_is_an_error(self):
        with self.assertRaisesRegex(ValueError, "SHT_SYMTAB_SHNDX"):
            od.Elf.parse(elf_with_extended_indexes(missing_table=True))


class ImmediateAfter(unittest.TestCase):
    def test_cases(self):
        disp = b"\0\0\0\0"
        self.assertEqual(od.immediate_after(b"\xc7\x05" + disp + b"\5\0\0\0", 2), 4)        # movl $imm32, x(%rip)
        self.assertEqual(od.immediate_after(b"\x66\xc7\x05" + disp + b"\5\0", 3), 2)        # movw $imm16
        self.assertEqual(od.immediate_after(b"\x48\xc7\x05" + disp + b"\5\0\0\0", 3), 4)    # movq $imm32
        self.assertEqual(od.immediate_after(b"\xc6\x05" + disp + b"\1", 2), 1)              # movb $imm8
        self.assertEqual(od.immediate_after(b"\x83\x3d" + disp + b"\0", 2), 1)              # cmpl $imm8
        self.assertEqual(od.immediate_after(b"\x8b\x05" + disp, 2), 0)                      # movl x(%rip), %eax
        self.assertEqual(od.immediate_after(b"\xe8" + disp, 1), 0)                          # call rel32
        self.assertEqual(od.immediate_after(b"\x66\x0f\x3a\x0f\x05" + disp + b"\1", 5), 1)  # palignr $imm8
        self.assertEqual(od.immediate_after(b"\xf7\x05" + disp + b"\1\0\0\0", 2), 4)        # testl $imm32
        self.assertEqual(od.immediate_after(b"\xf7\x1d" + disp, 2), 0)                      # negl x(%rip)


class DefaultObjects(unittest.TestCase):
    def test_one_folder_per_worktree(self):
        a, b = od.default_objects(Path("/repos/dread-wt-a")), od.default_objects(Path("/repos/dread-wt-b"))
        self.assertNotEqual(a, b)
        self.assertEqual(a.parent, Path("/repos/dread-wt-a/build/port/one_definition"))
        self.assertTrue(a.name.startswith("dread-wt-a-"))
        self.assertEqual(a, od.default_objects(Path("/repos/dread-wt-a")))


class LocalEntity(unittest.TestCase):
    def test_cases(self):
        self.assertTrue(od.local_entity("fn_71011fe3d8(void*, char*)::$_0::operator()() const"))
        self.assertTrue(od.local_entity("fn_7100000010(int)::s_table"))
        self.assertFalse(od.local_entity("fn_7100000010(int)"))
        self.assertFalse(od.local_entity("(anonymous namespace)::fn_7100000010(int)"))
        self.assertFalse(od.local_entity("Unk_fn_71005a2dd8::Unk_fn_71005a2dd8()"))
        self.assertFalse(od.local_entity("f<&fn_7100000010>()"))


class FunctionAddresses(unittest.TestCase):
    def test_unique_member_names_only(self):
        with tempfile.TemporaryDirectory() as tmp:
            (Path(tmp) / "main_00.csv").write_text(
                "address,size,name,name_source,subsystem,status\n"
                "0x7100000010,4,CActor::refl_GetClass,reflection,game,O\n"
                "0x7100000020,4,CFoo::~CFoo,rtti,game,U\n"
                "0x7100000030,4,CFoo::~CFoo,rtti,game,U\n"
                "0x7100000040,4,operator new,symbol,runtime,L\n"
                "0x7100000050,4,CFoo::operator=,inferred,game,U\n"
                "0x7100000060,4,fn_7100000060,unknown,game,U\n"
                "0x7100000070,4,CList<int>::Push,inferred,game,U\n", encoding="utf-8")
            self.assertEqual(od.function_addresses(Path(tmp)),
                             {"CActor::refl_GetClass": "7100000010", "CList::Push": "7100000070"})


class Known(unittest.TestCase):
    def test_judge(self):
        rows = {("BODIES", "_Z1kf"): {"count": 2, "reason": "r"}}
        two = {"kind": "BODIES", "name": "_Z1kf", "sources": ["a", "b"], "groups": [["a"], ["b"]]}
        three = dict(two, groups=[["a"], ["b"], ["c"]])
        other = dict(two, name="_Z1gf")
        self.assertEqual(od.judge([two], rows), [""])
        self.assertIn("the known list says 2", od.judge([three], rows)[0])
        self.assertIn("lower its row", od.judge([dict(two, kind="BODIES", groups=[["a"]])], rows)[0])
        self.assertEqual(od.judge([other], rows), ["not in the known list"])

    def test_judge_by_units(self):
        rows = {("BODIES", "_Z1kf"): {"count": 2, "sources": {"a", "b", "c"}, "reason": "r"}}
        found = {"kind": "BODIES", "name": "_Z1kf", "sources": ["a", "b", "c"], "groups": [["a", "b"], ["c"]]}
        self.assertEqual(od.judge([found], rows), [""])
        self.assertEqual(od.joined(found, rows), [])
        fewer = dict(found, sources=["a", "c"], groups=[["a"], ["c"]])
        self.assertIn("take off its row: b", od.judge([fewer], rows)[0])
        self.assertEqual(od.judge([fewer], rows, partial=True), [""])

    def test_a_unit_the_row_does_not_list_joins_it(self):
        # The 2026-12-15 friction audit, package 14: a new unit repeating a known body, or bringing another body,
        # joins the known row and passes; a name not in the list still fails.
        rows = od.parse_known("kind,name,count,sources,reason\nBODIES,_Z1kf,2,a b | c,r\n")
        found = {"kind": "BODIES", "name": "_Z1kf", "sources": ["a", "b", "c"], "groups": [["a", "b"], ["c"]]}
        same = dict(found, sources=["a", "b", "c", "d"], groups=[["a", "b", "d"], ["c"]])
        other = dict(found, sources=["a", "b", "c", "d"], groups=[["a", "b"], ["c"], ["d"]])
        for joining in (same, other):
            self.assertEqual(od.judge([joining], rows), [""])
            self.assertEqual(od.judge([joining], rows, partial=True), [""])
            self.assertEqual(od.joined(joining, rows), ["d"])
        # a listed unit that now defines the name another way is no join
        split = dict(found, groups=[["a"], ["b"], ["c"]])
        self.assertIn("the units its row lists define it 3 ways now", od.judge([split], rows)[0])
        moved = dict(found, sources=["a", "b", "c", "d"], groups=[["a", "d"], ["b", "c"]])
        self.assertIn("grouped otherwise", od.judge([moved], rows)[0])
        # a listed unit gone still lowers the row, joins or not
        gone = dict(found, sources=["a", "c", "d"], groups=[["a", "d"], ["c"]])
        self.assertIn("take off its row: b", od.judge([gone], rows)[0])
        self.assertEqual(od.judge([dict(found, name="_Z1gf")], rows), ["not in the known list"])
        self.assertEqual(od.joined(dict(found, name="_Z1gf"), rows), [])
        strong = od.parse_known("kind,name,count,sources,reason\nSTRONG,g_x,2,a b,r\n")
        both = {"kind": "STRONG", "name": "g_x", "sources": ["a", "b", "c"]}
        self.assertEqual(od.judge([both], strong), [""])
        self.assertEqual(od.joined(both, strong), ["c"])

    def test_judge_by_groups(self):
        rows = od.parse_known("kind,name,count,sources,reason\nBODIES,_Z1kf,2,a b | c,r\n")
        found = {"kind": "BODIES", "name": "_Z1kf", "sources": ["a", "b", "c"], "groups": [["c"], ["a", "b"]]}
        self.assertEqual(od.judge([found], rows), [""])
        moved = dict(found, groups=[["a"], ["b", "c"]])  # the same units, b now with c's body
        self.assertIn("grouped otherwise", od.judge([moved], rows)[0])
        part = dict(found, sources=["a", "c"], groups=[["a"], ["c"]])
        self.assertEqual(od.judge([part], rows, partial=True), [""])
        merged = dict(found, sources=["a", "c"], groups=[["a", "c"]], kind="BODIES")
        self.assertNotEqual(od.judge([merged], rows, partial=True), [""])
        self.assertEqual(od.format_groups(od.finding_groups(found)), "a b | c")
        types = {"kind": "TYPES", "name": "g", "sources": ["a", "b"], "types": {"i32": ["b"], "float": ["a"]}}
        self.assertEqual(od.format_groups(od.finding_groups(types)), "a | b")

    def test_counts(self):
        self.assertEqual(od.count({"kind": "STRONG", "sources": ["a", "b", "c"]}), 3)
        self.assertEqual(od.count({"kind": "SIGNATURES", "symbols": {"f(int)": ["a"], "f(float)": ["b"]}}), 2)
        self.assertEqual(od.count({"kind": "TYPES", "types": {"i32": ["a"], "float": ["b"], "ptr": ["c"]}}), 3)

    def test_a_partial_run_passes_fewer_and_finds_no_stale_row(self):
        rows = {("BODIES", "_Z1kf"): {"count": 3, "reason": "r"}, ("BODIES", "_Z1gf"): {"count": 2, "reason": "r"}}
        two = {"kind": "BODIES", "name": "_Z1kf", "sources": ["a", "b"], "groups": [["a"], ["b"]]}
        four = dict(two, groups=[["a"], ["b"], ["c"], ["d"]])
        self.assertEqual(od.judge([two], rows, partial=True), [""])
        self.assertIn("lower its row", od.judge([two], rows)[0])
        self.assertIn("the known list says 3", od.judge([four], rows, partial=True)[0])
        self.assertEqual(od.stale_rows(rows, [two], partial=True), [])
        self.assertEqual(od.stale_rows(rows, [two]), [("BODIES", "_Z1gf")])

    def test_the_ratchet(self):
        base = od.parse_known('kind,name,count,sources,reason\nBODIES,_Z1kf,3,a | b | c,"r, with a comma"\n'
                              "BODIES,_Z1gf,2,a | b,r\n")
        self.assertEqual(base[("BODIES", "_Z1kf")],
                         {"count": 3, "sources": {"a", "b", "c"}, "reason": "r, with a comma",
                          "groups": [frozenset("a"), frozenset("b"), frozenset("c")]})

        def row(text, count=2):
            groups = [frozenset(g.split()) for g in text.split("|")]
            return {"count": count, "sources": set().union(*groups), "groups": groups, "reason": "r"}

        lowered = {("BODIES", "_Z1kf"): row("a | b")}
        self.assertEqual(od.ratchet(base, lowered), ([], []))
        added = {**base, ("TYPES", "g_x"): row("a | b")}
        self.assertIn("a new row", od.ratchet(base, added)[0][0])
        # a count raised by a new unit with its own body is a join
        joined = {**base, ("BODIES", "_Z1gf"): row("a | b | c", 3)}
        self.assertEqual(od.ratchet(base, joined), ([], ["BODIES _Z1gf: joined by c (count 2 -> 3)"]))
        # a listed unit that defines the name another way now: the base's units counted more ways
        was = od.parse_known("kind,name,count,sources,reason\nBODIES,_Z1gf,2,a b | c,r\n")
        split = {("BODIES", "_Z1gf"): row("a | b | c", 3)}
        self.assertIn("counted 3 ways now, 2 at the base", od.ratchet(was, split)[0][0])

    def test_units_join_a_known_row(self):
        # The 2026-12-15 friction audit, package 14: a row may gain units, at the same count or with the ways they
        # bring; a renamed unit is a join too (the old unit lost, the new one added).
        base = od.parse_known("kind,name,count,sources,reason\nBODIES,_Z1gf,2,a q | b,r\nBODIES,_Z1hf,2,a | q,r\n")

        def head(gf, hf, gf_count=2):
            text = f"kind,name,count,sources,reason\nBODIES,_Z1gf,{gf_count},{gf},r\nBODIES,_Z1hf,2,{hf},r\n"
            return od.parse_known(text)

        self.assertEqual(od.ratchet(base, head("a q | b", "a | q")), ([], []))
        self.assertEqual(od.ratchet(base, head("a q d | b", "a | q")), ([], ["BODIES _Z1gf: joined by d"]))
        self.assertEqual(od.ratchet(base, head("a q | b | d", "a | q", 3)),
                         ([], ["BODIES _Z1gf: joined by d (count 2 -> 3)"]))
        # q renamed to p in both rows
        self.assertEqual(od.ratchet(base, head("a p | b", "a | p")),
                         ([], ["BODIES _Z1gf: joined by p", "BODIES _Z1hf: joined by p"]))

    def test_a_count_is_raised_only_by_the_ways_joining_units_bring(self):
        # The count is read as written: groups unchanged under a higher count are no join.
        base = od.parse_known("kind,name,count,sources,reason\nBODIES,_Z1gf,2,a q | b,r\nSTRONG,g_x,2,a b,r\n")

        def head(gf, gf_count, x="a b", x_count=2):
            return od.parse_known(f"kind,name,count,sources,reason\nBODIES,_Z1gf,{gf_count},{gf},r\n"
                                  f"STRONG,g_x,{x_count},{x},r\n")
        # R2: the count raised, the groups as they were
        failures, joins = od.ratchet(base, head("a q | b", 3))
        self.assertEqual(failures, ["BODIES _Z1gf: count raised from 2 to 3, and the units that joined it bring 0 "
                                    "ways (at most 2)"])
        self.assertEqual(joins, [])
        # R2b: one unit joins with a body of its own (one way) and the count goes up by two
        failures, joins = od.ratchet(base, head("a q | b | d", 4))
        self.assertEqual(failures, ["BODIES _Z1gf: count raised from 2 to 4, and the units that joined it bring 1 "
                                    "ways (at most 3)"])
        self.assertEqual(joins, ["BODIES _Z1gf: joined by d (count 2 -> 4)"])
        # a unit that joins a listed body brings no way
        self.assertIn("count raised from 2 to 3", od.ratchet(base, head("a q d | b", 3))[0][0])
        # J5: one unit with a body of its own, the count up by one: a join
        self.assertEqual(od.ratchet(base, head("a q | b | d", 3)), ([], ["BODIES _Z1gf: joined by d (count 2 -> 3)"]))
        # two units joining, each with a body of its own, and one with a listed body
        self.assertEqual(od.ratchet(base, head("a q e | b | d | f", 4))[0], [])
        # a STRONG row counts objects: each unit that joins brings one
        self.assertEqual(od.ratchet(base, head("a q | b", 2, "a b c", 3)),
                         ([], ["STRONG g_x: joined by c (count 2 -> 3)"]))
        self.assertIn("STRONG g_x: count raised from 2 to 4", od.ratchet(base, head("a q | b", 2, "a b c", 4))[0][0])
        self.assertIn("STRONG g_x: count raised from 2 to 3", od.ratchet(base, head("a q | b", 2, "a b", 3))[0][0])

    def test_a_row_that_lists_no_units_is_refused(self):
        # With no units every unit would join the row, so it would pass any finding of its name.
        for sources in ("", " | ", '""'):
            with self.assertRaises(SystemExit) as caught:
                od.parse_known(f"kind,name,count,sources,reason\nBODIES,_Z1gf,0,{sources},r\n")
            self.assertIn("BODIES _Z1gf lists no units", str(caught.exception))
        rows = {("BODIES", "_Z1gf"): {"count": 0, "sources": set(), "groups": [], "reason": "r"}}
        found = {"kind": "BODIES", "name": "_Z1gf", "sources": ["a", "b"], "groups": [["a"], ["b"]]}
        self.assertEqual(od.judge([found], rows), ["its row lists no units: list the units that define it"])
        self.assertEqual(od.judge([found], rows, partial=True), ["its row lists no units: list the units that define it"])

    def test_an_old_list_without_sources(self):
        old = od.parse_known("kind,name,count,reason\nBODIES,_Z1gf,2,r\n")
        self.assertEqual((old[("BODIES", "_Z1gf")]["sources"], old[("BODIES", "_Z1gf")]["groups"]), (None, None))
        head = od.parse_known("kind,name,count,sources,reason\nBODIES,_Z1gf,2,a d | b,r\n")
        self.assertEqual(od.ratchet(old, head), ([], []))
        raised = od.parse_known("kind,name,count,sources,reason\nBODIES,_Z1gf,3,a | d | b,r\n")
        self.assertIn("raised from 2 to 3", od.ratchet(old, raised)[0][0])

    def test_known_at(self):
        # The list is looked for with changed_paths.files (unquoted names) and read with `git show`.
        with mock.patch.object(od.changed_paths, "files") as files, mock.patch.object(od, "_git") as git:
            files.return_value = []
            self.assertIsNone(od.known_at("abc"))  # the revision has no such file
            git.assert_not_called()
            files.return_value = [od.KNOWN_REL]
            git.side_effect = [subprocess.CompletedProcess([], 0, "kind,name,count,reason\n", "")]
            self.assertEqual(od.known_at("abc"), "kind,name,count,reason\n")
            self.assertEqual(files.call_args.args[1:], ("abc", (od.KNOWN_REL,)))
            files.side_effect = RuntimeError("git ls-tree failed: fatal: not a tree object")
            with self.assertRaises(SystemExit):
                od.known_at("abc")
            files.side_effect = None
            git.side_effect = [subprocess.CompletedProcess([], 128, "", "fatal: bad object")]
            with self.assertRaises(SystemExit):
                od.known_at("abc")

    def test_the_repository_list(self):
        rows = od.known()
        for (kind, name), row in rows.items():
            self.assertIn(kind, od.KINDS, name)
            self.assertGreaterEqual(row["count"], 2, name)
            self.assertTrue(row["reason"].strip(), name)
            self.assertIsNotNone(row["sources"], name)
            self.assertGreaterEqual(len(row["sources"]), 2 if kind != "SIGNATURES" else 1, name)
            for src in row["sources"]:
                self.assertTrue(src.startswith("src/"), src)


class Run(unittest.TestCase):
    def test_a_source_without_an_object_fails_the_run(self):
        with tempfile.TemporaryDirectory() as tmp:
            argv = ["one_definition.py", "--no-compile", "--objects", tmp, "--only", r"^src/flag_id/fn_7100227448\.cpp$"]
            out = io.StringIO()
            with mock.patch.object(sys, "argv", argv), contextlib.redirect_stdout(out):
                code = od.main()
        self.assertEqual(code, 1)
        self.assertIn("NOT COMPILED src/flag_id/fn_7100227448.cpp", out.getvalue())
        self.assertIn("NOT COMPILED 1;", out.getvalue())
        self.assertNotIn("STALE ", out.getvalue().replace("STALE 0", ""))

    def test_an_object_without_its_ir_fails_the_run(self):
        src = od.ROOT / "src/flag_id/fn_7100227448.cpp"
        with tempfile.TemporaryDirectory() as tmp:
            obj = port_sweep.obj_path(src, Path(tmp))
            obj.parent.mkdir(parents=True, exist_ok=True)
            obj.write_bytes(b"")
            argv = ["one_definition.py", "--no-compile", "--objects", tmp, "--only", r"^src/flag_id/fn_7100227448\.cpp$"]
            out = io.StringIO()
            with mock.patch.object(sys, "argv", argv), contextlib.redirect_stdout(out):
                code = od.main()
        self.assertEqual(code, 1)
        self.assertIn("NOT COMPILED src/flag_id/fn_7100227448.cpp: no IR at", out.getvalue())

    def test_the_default_folder_is_removed_unless_kept(self):
        with tempfile.TemporaryDirectory() as tmp:
            folder = Path(tmp) / "objs"
            for keep in (False, True):
                folder.mkdir(exist_ok=True)
                argv = ["one_definition.py", "--only", r"^src/nothing-matches$"] + (["--keep"] if keep else [])
                out = io.StringIO()
                with mock.patch.object(sys, "argv", argv), mock.patch.object(od, "default_objects", return_value=folder), \
                        mock.patch.object(port_sweep, "compiler_version", return_value="clang"), \
                        contextlib.redirect_stdout(out):
                    self.assertEqual(od.main(), 0)
                self.assertEqual(folder.is_dir(), keep)
            argv = ["one_definition.py", "--only", r"^src/nothing-matches$", "--objects", str(folder)]
            with mock.patch.object(sys, "argv", argv), mock.patch.object(port_sweep, "compiler_version",
                                                                         return_value="clang"), \
                    contextlib.redirect_stdout(io.StringIO()):
                od.main()
            self.assertTrue(folder.is_dir())

    def test_an_address_inside_a_template_argument_is_not_the_function(self):
        names = {"_Z1fv": "f<&fn_7100000010>()", "_Z12fn_7100000010v": "fn_7100000010()"}
        found = od.find([unit("src/a.cpp", functions={"_Z1fv"}), unit("src/b.cpp", functions={"_Z12fn_7100000010v"})], names)
        self.assertEqual(found, [])


class SampleDuplicates(unittest.TestCase):
    def test_comments_and_blank_lines_skipped(self):
        with tempfile.TemporaryDirectory() as tmp:
            p = Path(tmp) / "list.txt"
            p.write_text("# why\n\nsrc/flag_id/a.cpp\n  src/flag_id/b.cpp  \n", encoding="utf-8")
            self.assertEqual(od.sample_duplicates(p), ["src/flag_id/a.cpp", "src/flag_id/b.cpp"])

    def test_the_repository_list_names_sources(self):
        for src in od.sample_duplicates():
            self.assertTrue(src.startswith("src/") and src.endswith(".cpp"), src)

    def test_a_listed_file_that_duplicates_nothing_is_stale(self):
        units = [unit("src/lifted/x.cpp", strong={"_Z1fv": "1"}),
                 unit("src/flag_id/dup.cpp", strong={"_Z1fv": "1"}),
                 unit("src/flag_id/alone.cpp", strong={"_Z1gv": "1"})]
        listed = ["src/flag_id/dup.cpp", "src/flag_id/alone.cpp", "src/flag_id/missing.cpp"]
        self.assertEqual(od.stale_samples(units, listed, {}), ["src/flag_id/alone.cpp"])


def linux_cxx():
    """A clang++ that compiles for x86_64-linux-gnu here, or None."""
    cxx = port_sweep.host_cxx()
    if not (Path(cxx).is_file() or shutil.which(cxx)):
        return None
    try:
        r = subprocess.run([cxx, "--target=x86_64-linux-gnu", "-x", "c++", "-fsyntax-only", "-"], input="int x;",
                           capture_output=True, text=True, timeout=60)
    except (OSError, subprocess.TimeoutExpired):
        return None
    return cxx if r.returncode == 0 else None


CXX = linux_cxx()


@unittest.skipUnless(CXX, "no clang++ that targets x86_64-linux-gnu")
class Reuse(unittest.TestCase):
    """--reuse: what od.compile_one takes again and what it compiles, on a source two headers deep."""

    def setUp(self):
        tmp = tempfile.TemporaryDirectory()
        self.addCleanup(tmp.cleanup)
        self.dir = Path(tmp.name).resolve()
        for sub in ("first", "second", "objs"):
            (self.dir / sub).mkdir()
        self.src = self.dir / "a.cpp"
        self.write("a.cpp", '#include "outer.h"\nint g_x = f();\n')
        self.write("second/outer.h", "#include <inner.h>\n")
        self.write("second/inner.h", "inline int f() { return 1; }\n")
        self.flags = ["--target=x86_64-linux-gnu", "-std=c++1z", "-O0", "-fPIC", "-w", "-S", "-emit-llvm",
                      "-I", str(self.dir / "first"), "-I", str(self.dir / "second")]
        self.obj = self.dir / "objs" / "a.o"
        patch = mock.patch.object(port_sweep, "obj_path", return_value=self.obj)
        patch.start()
        self.addCleanup(patch.stop)

    def write(self, name: str, text: str) -> None:
        (self.dir / name).write_text(text, encoding="utf-8")

    def reused(self, tools: str | None = "t", flags=(), start_ns: int | None = None) -> bool:
        """One run on the source: whether it took the earlier run's IR and object."""
        check.new_run()
        start = time.time_ns() + 2 * 10**9 if start_ns is None else start_ns   # (the inputs count as older)
        _, code, err = od.compile_one(CXX, [*self.flags, *flags], self.src, self.dir / "objs", None, tools, start)
        self.assertEqual(code, 0, err)
        return err is od.REUSED

    def body(self) -> dict[str, str]:
        return od.read_unit("src/a.cpp", self.obj).weak

    def test_an_unchanged_source_is_reused(self):
        self.assertFalse(self.reused())
        before = self.body()
        self.assertTrue(self.reused())
        self.assertEqual(self.body(), before)

    def test_a_nested_header(self):
        self.reused()
        before = self.body()
        self.write("second/inner.h", "inline int f() { return 2; }\n")
        self.assertFalse(self.reused())
        self.assertNotEqual(self.body(), before)

    def test_a_header_added_earlier_in_the_search_order(self):
        self.reused()
        self.write("first/inner.h", "inline int f() { return 2; }\n")
        self.assertFalse(self.reused())

    def test_the_compiler_or_the_flags(self):
        self.reused()
        self.assertFalse(self.reused(tools="another"))
        self.assertTrue(self.reused(tools="another"))
        self.assertFalse(self.reused(tools="another", flags=["-DX"]))

    def test_an_object_or_an_ir_changed_since(self):
        for path in (self.obj, od.ir_path(self.obj)):
            self.reused()
            path.write_bytes(path.read_bytes() + b"\n")
            self.assertFalse(self.reused())

    def test_an_input_changed_during_the_run_is_not_recorded(self):
        self.assertFalse(self.reused(start_ns=0))
        self.assertFalse(self.reused())

    def test_an_input_changed_while_it_is_recorded(self):
        inner, digest = self.dir / "second" / "inner.h", check.input_digest

        def late(path, scan=True):   # the header is edited just after its digest is taken
            d = digest(path, scan)
            if Path(path) == inner and inner.stat().st_size < 40:
                inner.write_text("inline int f() { return 2; } // edited while the run was recording it\n")
            return d
        with mock.patch.object(check, "input_digest", late):
            self.reused(start_ns=time.time_ns() + 10**9)   # (the headers as they are now count as older)
        self.assertFalse(od.record_path(self.obj).exists())

    def test_only_reuse_reuses(self):
        """The command line: --reuse takes the results again, another compiler's bytes or no --reuse does not."""
        windows = os.name == "nt"   # (which runs no shell script, but a batch file)
        cxx = self.dir / ("clang++.cmd" if windows else "clang++")
        cxx.write_text(f'@"{CXX}" %*\n' if windows else f'#!/bin/sh\nexec "{CXX}" "$@"\n')
        cxx.chmod(0o755)
        past = time.time_ns() - 10**12   # (the inputs count as older than the run)

        def main(*args):
            check.new_run()
            argv = ["one_definition.py", "--cxx", str(cxx), "--objects", str(self.dir / "objs"), *args]
            out = io.StringIO()
            with mock.patch.object(sys, "argv", argv), mock.patch.object(port_sweep, "sources", return_value=[self.src]), \
                    mock.patch.object(od, "flags", return_value=self.flags), \
                    mock.patch.object(od.time, "time_ns", return_value=past + 2 * 10**12), \
                    mock.patch.object(od, "stale_samples", return_value=[]), \
                    mock.patch.object(od, "stale_rows", return_value=[]), contextlib.redirect_stdout(out):
                self.assertEqual(od.main(), 0, out.getvalue())
            return "1 sources reused" in out.getvalue()
        self.assertFalse(main("--reuse"))
        self.assertTrue(main("--reuse"))
        cxx.write_text(cxx.read_text() + ("@rem" if windows else "#") + " another build of it\n")
        self.assertFalse(main("--reuse"))
        self.assertTrue(main("--reuse"))
        self.assertFalse(main())
        self.assertFalse(od.record_path(self.obj).exists())

    def test_a_cold_run_reuses_and_leaves_nothing(self):
        self.reused()
        self.assertFalse(self.reused(tools=None))
        self.assertFalse(self.reused())

    def test_the_toolchain_is_identified(self):
        key = od.toolchain(CXX, self.flags)
        self.assertIsNotNone(key)
        self.assertEqual(od.toolchain(CXX, self.flags), key)
        self.assertNotEqual(od.toolchain(CXX, [*self.flags, "-DX"]), key)
        self.assertIsNone(od.toolchain(str(self.dir / "clang++"), self.flags))


@unittest.skipUnless(CXX, "no clang++ that targets x86_64-linux-gnu")
class Objects(unittest.TestCase):
    """Small sources compiled as the tool compiles src/ (-O0, x86_64-linux-gnu, -fPIC), with no headers."""

    def units(self, sources: dict[str, str]) -> list[od.Unit]:
        """Each source to IR and the IR to an object, as od.compile_one does, and read back."""
        with tempfile.TemporaryDirectory() as tmp:
            out = []
            for name, text in sorted(sources.items()):
                src, ll, obj = Path(tmp) / name, Path(tmp) / (name + ".ll"), Path(tmp) / (name + ".o")
                src.write_text(text, encoding="utf-8")
                subprocess.run([CXX, "--target=x86_64-linux-gnu", "-std=c++1z", "-fclang-abi-compat=9.0", "-O0",
                                "-fPIC", "-fno-rtti", "-fno-exceptions", "-w", "-S", "-emit-llvm", str(src), "-o",
                                str(ll)], check=True, capture_output=True)
                subprocess.run([CXX, *od.CODEGEN_FLAGS, str(ll), "-o", str(obj)], check=True, capture_output=True)
                out.append(od.read_unit("src/" + name, obj))
            return out

    def kinds(self, sources: dict[str, str]) -> list[tuple[str, str]]:
        units = self.units(sources)
        try:
            names = od.demangle_all(units)
        except SystemExit:
            names = {}
        return [(f["kind"], names.get(f["name"], f["name"])) for f in od.find(units, names)]

    # The review's cases (pull request #1206), each a pair of units that disagree on one name.

    def test_h_a_local_array_copied_from_rodata(self):
        self.assertEqual(self.kinds({
            "a.cpp": "inline int tab(int i) { const int t[5] = {1, 2, 3, 4, 5}; return t[i]; } int ua(int i) { return tab(i); }\n",
            "b.cpp": "inline int tab(int i) { const int t[5] = {1, 2, 3, 4, 6}; return t[i]; } int ub(int i) { return tab(i); }\n",
        }), [("BODIES", "tab(int)")])

    SWITCH = ("extern int f0(); extern int f1(); extern int f2(); extern int f3(); extern int f4();\n"
              "inline int sw(int x) {{ switch (x) {{ case {0}: return f0(); case {1}: return f1(); case {2}: return f2();"
              " case {3}: return f3(); case {4}: return f4(); }} return -1; }}\n")

    def test_i_a_jump_table(self):
        self.assertEqual(self.kinds({
            "a.cpp": self.SWITCH.format(0, 1, 2, 3, 4) + "int ua(int x) { return sw(x); }\n",
            "b.cpp": self.SWITCH.format(1, 0, 2, 3, 4) + "int ub(int x) { return sw(x); }\n",
        }), [("BODIES", "sw(int)")])

    def test_j_a_same_named_file_static_helper(self):
        self.assertEqual(self.kinds({
            "a.cpp": "extern int ext1(); static int h() { return ext1(); } inline int k() { return h(); } int ua() { return k(); }\n",
            "b.cpp": "extern int ext2(); static int h() { return ext2(); } inline int k() { return h(); } int ub() { return k(); }\n",
        }), [("BODIES", "k()")])

    # The re-review's cases (dd1c2a8f0): a file-static function's call to another in the same unit.

    def test_j3_a_table_two_file_static_calls_down(self):
        self.assertEqual(self.kinds({
            "a.cpp": "static int t(int i) { const int q[6] = {1,2,3,4,5,6}; return q[i]; } static int h(int i) { return t(i); }"
                     " inline int k(int i) { return h(i); } int ua(int i) { return k(i); }\n",
            "b.cpp": "static int t(int i) { const int q[6] = {1,2,3,4,5,7}; return q[i]; } static int h(int i) { return t(i); }"
                     " inline int k(int i) { return h(i); } int ub(int i) { return k(i); }\n",
        }), [("BODIES", "k(int)")])

    def test_j6_a_file_static_callee_of_a_file_static_helper(self):
        self.assertEqual(self.kinds({
            "a.cpp": "static int t() { return 1; } static int h() { return t(); } inline int k() { return h(); } int ua() { return k(); }\n",
            "b.cpp": "static int t() { return 2; } static int h() { return t(); } inline int k() { return h(); } int ub() { return k(); }\n",
        }), [("BODIES", "k()")])

    def test_j7_the_same_file_static_chain_laid_out_differently(self):
        self.assertEqual(self.kinds({
            "a.cpp": "int pre1() { return 0; } static int t() { return 1; } static int h() { return t(); }"
                     " inline int k() { return h(); } int ua() { return k(); }\n",
            "b.cpp": "static int t() { return 1; } static int h() { return t(); } inline int k() { return h(); } int ub() { return k(); }\n",
        }), [])

    def test_t1_t2_t3_structures_of_other_sizes(self):
        self.assertEqual(sorted(self.kinds({
            "a.cpp": "struct Big1 { long a[3]; }; Big1 fn_7100000030() { return Big1{}; }\n"
                     'struct P1 { long a[3]; }; extern "C" long cpass(P1 p) { return p.a[0]; }\n'
                     "struct G1 { int a; }; G1 g_unk_7100000050;\n",
            "b.cpp": "struct Big2 { long a[8]; }; Big2 fn_7100000030(); long ub() { return fn_7100000030().a[7]; }\n"
                     'struct P2 { long a[6]; }; extern "C" long cpass(P2 p); long ub2() { P2 p{}; return cpass(p); }\n'
                     "struct G2 { int a[16]; }; extern G2 g_unk_7100000050; int ub3() { return g_unk_7100000050.a[15]; }\n",
        })), [("TYPES", "cpass"), ("TYPES", "fn_7100000030()"), ("TYPES", "g_unk_7100000050")])

    def test_v1_a_vtable_of_three_slots_and_of_two(self):
        self.assertEqual(self.kinds({
            "a.cpp": "struct V { virtual void k(); virtual int f(); virtual int g(); }; void V::k() {} int V::f() { return 1; }"
                     " int V::g() { return 2; }\n",
            "b.cpp": "struct V { virtual void k(); virtual int f(); V() {} }; V* ub() { return new V; }\n",
        }), [("TYPES", "vtable for V")])

    def test_w2_an_int_declared_as_a_structure(self):
        self.assertEqual(self.kinds({
            "a.cpp": "int g_w2 = 3;\n",
            "b.cpp": "struct W2 { float f; }; extern W2 g_w2; float ub() { return g_w2.f; }\n",
        }), [("TYPES", "g_w2")])

    def test_a_literal_initializer_against_another_type(self):
        self.assertEqual(self.kinds({
            "a.cpp": "union U8 { int i; char c[12]; }; U8 g_un = { 5 };\n"
                     "struct PadS { char c; long l; }; PadS g_pad = { 1, 2 };\n"
                     "struct PadT { char c; long l; }; PadT g_same = { 1, 2 };\n",
            "b.cpp": "extern int g_un; extern int g_pad; struct PadT { char c; long l; }; extern PadT g_same;\n"
                     "int ub() { return g_un + g_pad + g_same.c; }\n",
        }), [("TYPES", "g_pad"), ("TYPES", "g_un")])

    def test_the_same_tables_and_helpers_laid_out_differently(self):
        shared = (self.SWITCH.format(0, 1, 2, 3, 4) +
                  "static int s_count; static int helper() { return s_count; }\n"
                  "inline int tab(int i) { const int t[5] = {1, 2, 3, 4, 5}; return t[i] + helper(); }\n"
                  "inline void bump() { s_count = 5; }\n")
        self.assertEqual(self.kinds({
            "a.cpp": "static int s_pad[3]; static int pt(int i) { const int q[7] = {9, 9, 9, 9, 9, 9, 9}; return q[i]; }\n"
                     "static int other(int x) { switch (x) { case 3: return 1; case 4: return 7; case 5: return 2;"
                     " case 6: return 8; case 7: return 4; } return 0; }\n" + shared +
                     "int ua(int x) { s_pad[0] = 1; bump(); return pt(x) + other(x) + sw(x) + tab(x); }\n",
            "b.cpp": shared + "static int s_after[5];\n"
                     "int ub(int x) { bump(); s_after[1] = 2; return sw(x) + tab(x); }\n",
        }), [])

    def test_b_a_return_type_under_one_mangled_name(self):
        self.assertEqual(self.kinds({
            "a.cpp": "int fn_7100000010(int x) { return x; }\n",
            "b.cpp": "float fn_7100000010(int); float ub() { return fn_7100000010(1); }\n",
        }), [("TYPES", "fn_7100000010(int)")])

    def test_c_an_extern_c_function_declared_with_other_parameters(self):
        self.assertEqual(self.kinds({
            "a.cpp": 'extern "C" void foo_c(int) {}\n',
            "b.cpp": 'extern "C" void foo_c(double); void ub() { foo_c(1.0); }\n',
        }), [("TYPES", "foo_c")])

    def test_d_a_variable_defined_int_and_declared_float(self):
        self.assertEqual(self.kinds({
            "a.cpp": "int g_val = 0;\n",
            "b.cpp": "extern float g_val; float ub() { return g_val; }\n",
        }), [("TYPES", "g_val")])

    def test_e_an_inline_variable_of_two_types(self):
        self.assertEqual(self.kinds({
            "a.cpp": "inline int g_inl; int* ua() { return &g_inl; }\n",
            "b.cpp": "inline float g_inl; float* ub() { return &g_inl; }\n",
        }), [("TYPES", "g_inl")])

    def test_a_pointer_types_are_not_told_apart(self):
        # Scope, not a wish: LLVM's pointers carry no pointee type, and the two bodies are the same bytes.
        self.assertEqual(self.kinds({
            "a.cpp": "struct A { int x; }; inline A* get(void* p) { return (A*)p; } int ua(void* p) { return get(p)->x; }\n",
            "b.cpp": "struct B { long y; long z; }; inline B* get(void* p) { return (B*)p; } long ub(void* p) { return get(p)->z; }\n",
        }), [])

    def test_types_two_units_agree_on(self):
        self.assertEqual(self.kinds({
            "a.cpp": "struct S { int a; float b; }; S g_s; int g_tab[4] = {1, 2, 3, 4};\n"
                     "union U { int i; float f; }; U g_u = {.f = 1.0f};\n",
            "b.cpp": "class S { public: int a; float b; }; extern S g_s; extern int g_tab[];\n"
                     "union U { int i; float f; }; extern U g_u;\n"
                     "float ub() { return g_s.b + g_tab[2] + g_u.f; }\n",
        }), [])

    def test_qrs_what_is_not_one_name(self):
        self.assertEqual(self.kinds({
            "a.cpp": "static int same() { return 1; } int ua() { return same(); }\n"
                     "__attribute__((weak)) int wk() { return 7; }\n"
                     "namespace { struct Z { int f() { return 1; } }; } int ua2() { Z z; return z.f(); }\n",
            "b.cpp": "static int same() { return 2; } int ub() { return same(); }\n"
                     "__attribute__((weak)) int wk() { return 7; }\n"
                     "namespace { struct Z { int f() { return 2; } }; } int ub2() { Z z; return z.f(); }\n",
        }), [])

    def test_the_operator_of_1159(self):
        vec = "struct V { float x, y, z; };\n"
        units = self.units({
            "shelmit.cpp": vec + "inline V operator*(const V& a, float s) { return V{a.x * s, a.y * s, a.z * s}; }\n"
                                 "float use(const V& v) { return (v * 2.0f).x; }\n",
            "minimap.cpp": vec + "struct W { float x, y, z, w; };\n"
                                 "inline W operator*(const V& a, float s) { return W{a.x * s, a.y * s, a.z * s, 1}; }\n"
                                 "float use2(const V& v) { return (v * 2.0f).w; }\n"})
        found = od.find(units, {})
        # Two bodies, and two types: the 12-byte and the 16-byte results reach the caller in different registers.
        self.assertEqual([(f["kind"], f["name"]) for f in found], [("BODIES", "_ZmlRK1Vf"), ("TYPES", "_ZmlRK1Vf")])

    def test_one_inline_function_laid_out_differently(self):
        shared = ('extern "C" int printf(const char*, ...);\n'
                  'inline float k(float x) { static int n; ++n; printf("hello %d\\n", n); return x * 3.25f + 1.5f; }\n'
                  "struct B { virtual ~B() {} virtual int f() { return 1; } };\n")
        units = self.units({
            "c.cpp": 'static const char* other() { return "an unrelated string first"; }\n'
                     "static float c0() { return 9.75f; }\n" + shared +
                     "float c1() { other(); c0(); B b; return k(2) + b.f(); }\n",
            "d.cpp": shared + "float d1() { B* b = new B; return k(3) + b->f(); }\n"})
        self.assertIn("_Z1kf", units[0].weak)
        self.assertEqual(od.find(units, {}), [])

    def test_one_inline_function_with_another_constant(self):
        units = self.units({"a.cpp": "inline float k(float x) { return x * 3.25f; } float a() { return k(1); }\n",
                            "b.cpp": "inline float k(float x) { return x * 3.5f; } float b() { return k(1); }\n"})
        self.assertEqual([f["kind"] for f in od.find(units, {})], ["BODIES"])

    def test_one_function_two_signatures(self):
        units = self.units({"a.cpp": "void fn_7100000010(int) {}\n", "b.cpp": "void fn_7100000010(float) {}\n"})
        try:
            names = od.demangle_all(units)
        except SystemExit:
            self.skipTest("no demangler")
        self.assertEqual(names["_Z13fn_7100000010i"], "fn_7100000010(int)")
        self.assertEqual([(f["kind"], f["name"]) for f in od.find(units, names)], [("SIGNATURES", "fn_7100000010")])


if __name__ == "__main__":
    unittest.main()
