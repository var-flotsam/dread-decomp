"""tools/one_definition.py: the findings over made-up units, the IR type reader on made-up IR lines, an ELF object
with extended section indexes built here, port/sample_duplicates.txt, the known list's ratchet, and (with a clang++
that can target x86_64-linux-gnu) the whole reading on small sources compiled here as the tool compiles src/: two
bodies of one inline operator, as in #1159; inline functions that differ only in a local array, a jump table or a
same-named file-static helper; one inline function each unit lays out differently; one name with two types. The
sources are made up for the tests (the review of pull request #1206, cases A to S)."""

import contextlib
import io
import shutil
import struct
import subprocess
import sys
import tempfile
import unittest
from pathlib import Path
from unittest import mock

from tools.tests import _path  # noqa: F401
import one_definition as od
import port_sweep


def unit(source, strong=None, weak=None, functions=(), types=None):
    return od.Unit(source, dict(strong or {}), dict(weak or {}), set(functions), dict(types or {}))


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
            "_Z1fv": "void (ptr sret(%W))", "quoted.name": "i32 (i32)", "_Z4pairv": "{ i64, i64 } ()"})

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
            "g_inl": "i32", "g_val": "float", "g_s": "%S", "g_t": '%"ns::T<int>"', "g_x": "{ i32, i32 }",
            "g_arr": "[0 x %E]", "g_tls": "i32"})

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
        base = od.parse_known('kind,name,count,reason\nBODIES,_Z1kf,3,"r, with a comma"\nBODIES,_Z1gf,2,r\n')
        self.assertEqual(base[("BODIES", "_Z1kf")], {"count": 3, "reason": "r, with a comma"})
        lowered = {("BODIES", "_Z1kf"): {"count": 2, "reason": "r"}}
        self.assertEqual(od.ratchet(base, lowered), [])
        raised = {**base, ("BODIES", "_Z1gf"): {"count": 3, "reason": "r"}}
        self.assertEqual(len(od.ratchet(base, raised)), 1)
        self.assertIn("raised from 2 to 3", od.ratchet(base, raised)[0])
        added = {**base, ("TYPES", "g_x"): {"count": 2, "reason": "r"}}
        self.assertIn("a new row", od.ratchet(base, added)[0])

    def test_the_repository_list(self):
        rows = od.known()
        for (kind, name), row in rows.items():
            self.assertIn(kind, od.KINDS, name)
            self.assertGreaterEqual(row["count"], 2, name)
            self.assertTrue(row["reason"].strip(), name)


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
