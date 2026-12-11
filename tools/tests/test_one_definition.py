"""tools/one_definition.py: the findings over made-up units, port/sample_duplicates.txt, and (with a clang++ that
can target x86_64-linux-gnu) the ELF reader on small objects compiled here: two bodies of one inline operator, as
in #1159; one inline function whose strings and constants each unit lays out differently; one function under two
signatures."""

import shutil
import subprocess
import tempfile
import unittest
from pathlib import Path

from tools.tests import _path  # noqa: F401
import one_definition as od
import port_sweep


def unit(source, strong=None, weak=None, functions=()):
    return od.Unit(source, dict(strong or {}), dict(weak or {}), set(functions))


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

    def test_the_repository_list(self):
        rows = od.known()
        for (kind, name), row in rows.items():
            self.assertIn(kind, ("STRONG", "BODIES", "SIGNATURES"), name)
            self.assertGreaterEqual(row["count"], 2, name)
            self.assertTrue(row["reason"].strip(), name)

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
        with tempfile.TemporaryDirectory() as tmp:
            out = []
            for name, text in sorted(sources.items()):
                src, obj = Path(tmp) / name, Path(tmp) / (name + ".o")
                src.write_text(text, encoding="utf-8")
                subprocess.run([CXX, "--target=x86_64-linux-gnu", "-std=c++1z", "-O0", "-fPIC", "-fno-rtti",
                                "-fno-exceptions", "-c", str(src), "-o", str(obj)], check=True, capture_output=True)
                out.append(od.read_unit(name, obj))
            return out

    def test_the_operator_of_1159(self):
        vec = "struct V { float x, y, z; };\n"
        units = self.units({
            "shelmit.cpp": vec + "inline V operator*(const V& a, float s) { return V{a.x * s, a.y * s, a.z * s}; }\n"
                                 "float use(const V& v) { return (v * 2.0f).x; }\n",
            "minimap.cpp": vec + "struct W { float x, y, z, w; };\n"
                                 "inline W operator*(const V& a, float s) { return W{a.x * s, a.y * s, a.z * s, 1}; }\n"
                                 "float use2(const V& v) { return (v * 2.0f).w; }\n"})
        found = od.find(units, {})
        self.assertEqual([(f["kind"], f["name"]) for f in found], [("BODIES", "_ZmlRK1Vf")])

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
