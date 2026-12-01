"""tools/refl_families.py: the sub-families of the reflection sources, and how tools/progress.py --quality counts
a directory read as sub-families (made-up sources and headers, no game data)."""
import contextlib
import io
import tempfile
import unittest
from pathlib import Path

from tools.tests import _path  # noqa: F401
import progress
import refl_families as rf

SHARED = """\
#pragma once
// the shared pieces, made up: fn_7100000001 in a comment does not count
namespace base::reflection {
class CType {
public:
    void* m_attributes;
};
class CClass : public CType {
public:
    int m_fields;
};
struct Attributes {
    u8 unk_0x0[0x38];
    template <class T>
    void Add(const char* key, const T& value);
};
struct ClassDescription {
    static constexpr int size = 0;
};
}  // namespace base::reflection
base::reflection::Attributes* TypeAttributes(base::reflection::CType* type);
void AddReflectedField(base::reflection::CClass* cls, const char* name, int type, int offset);
#define DREAD_REFLECTED_FIELD(T, NAME, OFFSET) \\
    AddReflectedField(cls, NAME, sizeof(T), OFFSET)
#define DREAD_REFLECTED_FIELD_OF(TYPE_NAME, NAME, OFFSET) AddReflectedField(cls, NAME, 0, OFFSET)
#define DREAD_REFLECTED_FUNCTION_OF(NAME, INVOKER) AddReflectedField(cls, NAME, 0, 0)
#define DREAD_REFLECTED_DECLARED_CLASS(T, PARENT) \\
    const base::reflection::CClass* T::refl_GetClass() { return Describe(#T, PARENT::refl_GetClass()); }
#define DREAD_REFLECTED_CLASS(T, PARENT) namespace T { const base::reflection::CClass* refl_GetClass(); }
const base::reflection::CClass* Describe(const char* name, const base::reflection::CClass* parent);
"""

HEADERS = {
    "include/shared.h": SHARED,
    # a declared class with typed members and a typed base (the parent its macro names, CBase, has a pad)
    "include/reflected/CGood.h": """\
#include "reflected/CBase.h"
#include "math/CVec.h"
#include "math/CBlob.h"
struct CPlain {
    u32 nCount;
};
class CGood : public CPlain {
public:
    static bool refl_Equals(const void* a, const void* b);
    static void refl_AddFields(base::reflection::CClass* cls);
    static void refl_AddAttributes(base::reflection::CClass* cls);
    static const base::reflection::CClass* refl_GetClass();
    struct refl_Description;
    f32 fSpeed;
    CVec vPos;
    CBlob oBlob;
};
""",
    "include/reflected/CBase.h": "class CBase {\npublic:\n    static const base::reflection::CClass* refl_GetClass();\n"
                                 "    u8 pad_0x8[0x10];\n};\n",
    "include/math/CVec.h": "struct CVec {\n    f32 x, y;\n};\n",
    "include/math/CBlob.h": "struct CBlob {\n    CBlob() asm(\"fn_7100000040\");\n    u32 count;\n};\n",
    # a class whose own block is clean, two bases below one with a member nothing describes
    "include/reflected/CChild.h": """\
#include "reflected/CMid.h"
class CChild : public game::CMid {
public:
    static s32 refl_Hash();
    f32 fTime;
};
""",
    "include/reflected/CMid.h": """\
namespace game {
struct CRoot {
    u8 pad_0x8[0x10];
};
class CMid : public CRoot {
public:
    u32 nFlags;
};
}
""",
    # a declared class with a member nothing describes
    "include/reflected/CPadded.h": "class CPadded {\npublic:\n    static s32 refl_Hash();\n    u8 pad_0x8[0x20];\n};\n",
    "src/reflection/ReflectedTypes.h": """\
extern base::reflection::CType g_unk_7101d4bfc0;
constexpr const base::reflection::CType* TypeNamed(std::string_view name) {
    if (name == "CGood::EMode")
        return &g_unk_7101d4bfc0;
    return nullptr;
}
""",
}

SOURCE = """\
// Generated, made up.
#include "shared.h"
#include "ReflectedTypes.h"
#include "reflected/CGood.h"
#include "reflected/CPadded.h"
#include "reflected/CChild.h"
using base::reflection::CClass;
void fn_7100000050();

// CGood
bool CGood::refl_Equals(const void* a, const void* b) { return a == b; }
void CGood::refl_AddAttributes(CClass* cls) {
    TypeAttributes(cls)->Add<const char*>("Description", "Good");
}
void CGood::refl_AddFields(CClass* cls) {
    DREAD_REFLECTED_FIELD(f32, "fSpeed", offsetof(CGood, fSpeed));
}
void CGood::refl_Copy(CClass* cls) {
    DREAD_REFLECTED_FIELD(CVec, "vPos", offsetof(CGood, vPos));
}
void CGood::refl_Blob(CClass* cls) {
    DREAD_REFLECTED_FIELD(int, "oBlob", offsetof(CGood, oBlob));
}
void CGood::refl_Mode(CClass* cls) {
    DREAD_REFLECTED_FIELD_OF("CGood::EMode", "eMode", 0);
}
void CGood::refl_Invoke(CClass* cls) {
    DREAD_REFLECTED_FUNCTION_OF("GetSpeed", fn_7100000050);
}
void CGood::refl_Raw(CClass* cls) { cls->m_fields = *(int*)((char*)cls + 0x10); }
struct CGood::refl_Description : base::reflection::ClassDescription {
    static constexpr int size = sizeof(CGood);
};
DREAD_REFLECTED_DECLARED_CLASS(CGood, CBase);

// CPadded
s32 CPadded::refl_Hash() { return -1; }
DREAD_REFLECTED_DECLARED_CLASS(CPadded, CBase);

// CChild
s32 CChild::refl_Hash() { return -1; }
DREAD_REFLECTED_DECLARED_CLASS(CChild, game::CMid);

// game::CBare
namespace game::CBare {
bool refl_Equals(const void* a, const void* b) { return a == b; }
}
DREAD_REFLECTED_CLASS(game::CBare, CBase);

const base::reflection::CType* fn_7100000060() { return nullptr; }
"""

NAMES = {
    "CGood::refl_Equals": "reflection-declared",       # one plain line; the class's own block is clean
    "CGood::refl_AddFields": "reflection-declared",    # a member of a plain type, placed by offsetof
    "CGood::refl_Copy": "reflection-declared",         # a member whose type's block is clean (CVec)
    "CGood::refl_AddAttributes": "reflection-open",    # TypeAttributes returns Attributes, whose bytes are unk_0x0
    "CGood::refl_Blob": "reflection-open",             # the member's type has an asm label, one type away
    "CGood::refl_Mode": "reflection-open",             # the type object the name stands for is by address
    "CGood::refl_Raw": "reflection-open",              # an offset cast in its own text
    "CGood::refl_GetClass": "reflection-open",         # the macro's line names CBase, which has a pad
    "base::reflection::CClass::CClass<CGood::refl_Description>": "reflection-open",
    "CChild::refl_Hash": "reflection-open",            # an inherited member: a base of its base has a pad
    "CGood::refl_Invoke": "reflection-functions",
    "CPadded::refl_Hash": "reflection-open",           # its own class has a member nothing describes
    "game::CBare::refl_Equals": "reflection-undeclared",
    "base::reflection::CClass::CClass<game::CBare::refl_Description>": "reflection-undeclared",
    "fn_7100000060": "reflection-other",
    "base::reflection::CPointerType::CPointerType<UnkRefl_fn_7100000070>": "reflection-other",
    "CMissing::refl_Equals": "reflection-other",       # no class macro of the file names its class
}


def tree(root: Path) -> Path:
    for rel, text in HEADERS.items():
        (root / rel).parent.mkdir(parents=True, exist_ok=True)
        (root / rel).write_text(text, encoding="utf-8")
    src = root / "src" / "reflection" / "Made.cpp"
    src.write_text(SOURCE, encoding="utf-8")
    return src


class Classify(unittest.TestCase):
    def test_each_function_is_in_exactly_one_sub_family(self):
        with tempfile.TemporaryDirectory() as d:
            src = tree(Path(d))
            headers = rf.Headers(Path(d))
            got = {n: rf.classify(SOURCE, n, src, headers)[0] for n in NAMES}
        self.assertEqual(got, NAMES)
        self.assertEqual(set(NAMES.values()), set(rf.SUBFAMILIES))

    def test_why_names_the_placeholder_and_what_led_to_it(self):
        with tempfile.TemporaryDirectory() as d:
            src = tree(Path(d))
            headers = rf.Headers(Path(d))
            why = lambda n, depth=rf.DEPTH: rf.classify(SOURCE, n, src, headers, depth)  # noqa: E731
            self.assertEqual(why("CGood::refl_Equals"), ("reflection-declared", []))
            self.assertEqual(why("CGood::refl_AddAttributes")[1], [(2, "unk_0x0", "Attributes")])
            self.assertEqual(why("CGood::refl_Blob")[1], [(2, "asm(", "CBlob")])
            self.assertEqual(why("CGood::refl_Mode")[1][0], (1, "g_unk_7101d4bfc0", "CGood::EMode"))
            self.assertEqual(why("CGood::refl_Raw")[1][0][0], 0)
            self.assertEqual(why("CPadded::refl_Hash")[1], [(1, "pad_0x8", "CPadded")])
            self.assertEqual(why("CGood::refl_GetClass")[1], [(1, "pad_0x8", "CBase")])
            # a class's inherited members are its members: its bases are in reach, all the way up
            self.assertEqual(why("CChild::refl_Hash")[1], [(1, "pad_0x8", "CMid : CRoot")])
            self.assertEqual(rf.base_names("class A : public ns::B<C>, private D {"), ["ns", "B", "C", "D"])
            self.assertEqual(rf.base_names("struct A {"), [])
            self.assertEqual(rf.base_names("struct ns::A {"), [])
            # one step fewer does not see a type that a named declaration names; none sees only the text
            self.assertEqual(why("CGood::refl_Blob", 1)[0], "reflection-declared")
            self.assertEqual(why("CPadded::refl_Hash", 0)[0], "reflection-declared")
            self.assertEqual(why("CGood::refl_Raw", 0)[0], "reflection-open")
            self.assertEqual(why("CGood::refl_Invoke")[1], ["DREAD_REFLECTED_FUNCTION_OF"])
            self.assertEqual(why("game::CBare::refl_Equals")[1], ["DREAD_REFLECTED_CLASS"])

    def test_class_and_role_by_the_cache_s_name(self):
        self.assertEqual(rf.class_of("animtree::CNode::refl_Hash"), ("animtree::CNode", "refl_Hash"))
        self.assertEqual(rf.class_of("base::reflection::CClass::CClass<a::CB::refl_Description>"),
                         ("a::CB", "refl_InitClass"))
        self.assertEqual(rf.class_of("bool CThing::refl_Equals(void const*, void const*)"), ("CThing", "refl_Equals"))
        self.assertIsNone(rf.class_of("fn_7100000060"))
        self.assertIsNone(rf.class_of("base::reflection::CType const* base::reflection::refl_GetPointerType<X>"))


class Declarations(unittest.TestCase):
    def test_types_statements_macros_and_includes(self):
        decls, macros, includes = rf.declarations(
            '#include "a/b.h"\n// #include "no.h"\n#define TWO(A) \\\n    first(A); \\\n    second(A)\n'
            "template <class T, class U>\nstruct Pair {\n    T first;\n    U second;\n};\n"
            "using Fn = void (*)(int);\nextern int g_count;\nint Sum(int a, int b);\nu8 bytes[4];\n"
            'CType object asm("g_unk_7100000001");\nenum class EMode : u8 { A, B };\n')
        self.assertEqual(includes, ["a/b.h"])
        self.assertIn("second(A)", macros["TWO"])                     # the continuation lines are the macro's
        self.assertNotIn("first", [n for n in decls if n == "TWO"])
        self.assertEqual([k for k, _ in decls["Pair"]], [True])       # the whole block, once
        self.assertIn("U second", decls["Pair"][0][1])
        self.assertNotIn("T", decls)                                  # a template parameter is not a type
        self.assertNotIn("U", decls)
        for name in ("Fn", "g_count", "Sum", "bytes", "object", "first", "second"):
            self.assertEqual([k for k, _ in decls[name]], [False], name)
        self.assertEqual([k for k, _ in decls["EMode"]], [True])

    def test_placeholders(self):
        code = rf.strip('fn_7100123456(); UnkThing t; p->field_0x18; g_unk_7101d47108; p->vf_0x48(); u8 pad_0x40[8]; '
                        'a.attrs_0x70; void f() asm("fn_7100000001"); x = *(u32*)((char*)p + 0x10); '
                        '// fn_7100000002\nconst char* s = "g_unk_7100000003"; UnkNoArg(); m_count = 0x10;')
        self.assertEqual(rf.open_tokens(code), ["fn_7100123456", "UnkThing", "field_0x18", "g_unk_7101d47108", "vf_0x48",
                                                "pad_0x40", "attrs_0x70", "asm(", "(char*)p+0x10"])


CURRENT = lambda row: ("current", "")  # noqa: E731
CHANGED = lambda row: ("changed", f"1 commit to tools/refl_families.py since {row['generator_commit']}")  # noqa: E731


class Counted(unittest.TestCase):
    """names_report over the made-up tree: a directory read as sub-families counts by their reads alone."""

    def report(self, rows: list[str], state=CURRENT) -> dict:
        with tempfile.TemporaryDirectory() as d:
            root = Path(d)
            tree(root)
            reads = root / "family_reads.csv"
            reads.write_text(",".join(progress.FAMILY_COLUMNS) + "\n" + "".join(r + "\n" for r in rows),
                             encoding="utf-8")
            names = list(NAMES)
            table = [{"address": f"{0x100 + i:x}", "size": "8", "name": n} for i, n in enumerate(names)]
            qa = {0x100 + i: ("match_generated", False) for i in range(len(names))}
            qa[0x100 + names.index("CGood::refl_Copy")] = ("unproven", False)   # not matching: in no figure
            progress._CACHE_OBJECTS["made"] = [(Path("reflection/Made.o.diff.json"),
                                                [{"address": 0x100 + i, "name": n} for i, n in enumerate(names)])]
            old = progress.ROOT
            progress.ROOT = root
            try:
                return progress.names_report("made", table, qa, reads, state)
            finally:
                progress.ROOT = old
                del progress._CACHE_OBJECTS["made"]

    def test_every_matching_function_is_in_one_sub_family_row(self):
        n = self.report([])
        subs = n["subfamilies"]["reflection"]
        self.assertEqual(list(subs), list(rf.SUBFAMILIES))
        self.assertEqual({s: v["functions"] for s, v in subs.items()},
                         {"reflection-declared": 2, "reflection-open": 8, "reflection-functions": 1,
                          "reflection-undeclared": 2, "reflection-other": 3})
        self.assertEqual(sum(v["functions"] for v in subs.values()), n["generated"]["reflection"]["matching"]["functions"])
        self.assertEqual({v["state"] for v in subs.values()}, {"not read"})
        self.assertEqual(n["read_passed"]["functions"], 0)
        self.assertEqual(n["generated"]["reflection"]["clean"]["functions"], 0)

    def test_a_sub_family_s_passing_read_counts_its_functions_only(self):
        n = self.report(["reflection-declared,src/reflection/*.cpp,abc,2026-11-29,20,pass,reader,"])
        self.assertEqual(n["read_passed"], {"functions": 2, "bytes": 16})
        self.assertEqual(n["subfamilies"]["reflection"]["reflection-declared"]["state"], "passed")
        self.assertEqual(n["subfamilies"]["reflection"]["reflection-open"]["state"], "not read")
        q = {k: {"functions": 0, "bytes": 0} for k in progress.QUALITIES}
        self.assertEqual(progress.headline(q, n), {"functions": 2, "bytes": 16})

    def test_a_read_of_the_whole_directory_is_history(self):
        for family in ("reflection", "refl"):   # by its name or by its scope
            n = self.report([f"{family},src/reflection/*.cpp,abc,2026-11-28,20,pass,reader,"])
            self.assertEqual(n["read_passed"]["functions"], 0, family)
            self.assertEqual(n["read_history"], [family])
            self.assertEqual(n["read_failed"], {})
            self.assertEqual(n["read_stale"], {})
        # and it does not take a later sub-family read's place, nor the other way round
        n = self.report(["reflection-declared,src/reflection/*.cpp,abc,2026-11-29,20,pass,reader,",
                         "reflection,src/reflection/*.cpp,abc,2026-11-30,20,fail,reader,"])
        self.assertEqual(n["read_passed"]["functions"], 2)

    def test_a_failed_or_stale_sub_family_read_does_not_count(self):
        n = self.report(["reflection-declared,src/reflection/*.cpp,abc,2026-11-28,20,pass,reader,",
                         "reflection-declared,src/reflection/*.cpp,def,2026-11-29,20,fail,reader,3 of 20"])
        self.assertEqual(n["read_passed"]["functions"], 0)
        self.assertEqual(n["read_failed"]["reflection-declared"]["functions"], 2)
        self.assertEqual(n["subfamilies"]["reflection"]["reflection-declared"]["state"], "failed")
        n = self.report(["reflection-declared,src/reflection/*.cpp,abc,2026-11-29,20,pass,reader,"], CHANGED)
        self.assertEqual(n["read_passed"]["functions"], 0)
        self.assertEqual(n["read_stale"]["reflection-declared"]["functions"], 2)
        self.assertEqual(n["subfamilies"]["reflection"]["reflection-declared"]["state"], "changed")

    def test_the_table_has_a_row_per_sub_family_with_its_read(self):
        n = self.report(["reflection-declared,src/reflection/*.cpp,abc,2026-11-29,20,pass,reader,",
                         "reflection-open,src/reflection/*.cpp,abc,2026-11-29,20,fail,reader,",
                         "reflection,src/reflection/*.cpp,abc,2026-11-24,20,fail,reader,"])
        q = {k: {"functions": 0, "bytes": 0} for k in progress.QUALITIES}
        out = io.StringIO()
        with contextlib.redirect_stdout(out):
            progress.print_names(n, q, {"bytes": 800, "functions": 100})
        text = out.getvalue()
        self.assertIn("sub-family `reflection-declared` (class declared to its source, no function registration, no "
                      "placeholder in reach; matching): read and passed (2026-11-29, a sample of 20), counted | 2 | "
                      "0.00 MB | 2.00% |", text)
        self.assertIn("sub-family `reflection-open`", text)
        self.assertIn("read and failed (2026-11-29, a sample of 20), not counted | 8 |", text)
        self.assertIn("matching): not read, not counted | 3 |", text)
        self.assertNotIn("Generated `src/reflection/`, clean, not yet read", text)
        self.assertNotIn("Generated, read and failed: `reflection", text)   # each is in its sub-family's row
        self.assertIn("are history (`reflection`)", text)

    def test_the_rule_is_part_of_the_release_a_read_is_about(self):
        self.assertIn("tools/refl_families.py", progress.GENERATORS["reflection"])
        row = {"family": "reflection-declared", "scope": "src/reflection/*.cpp"}
        self.assertEqual(progress.family_dir(row), "reflection")
        self.assertEqual(set(progress.SPLIT), {rf.DIR})


if __name__ == "__main__":
    unittest.main()
