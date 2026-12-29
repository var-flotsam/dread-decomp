"""tools/refl_families.py: the sub-families of the reflection sources, and how tools/progress.py --quality counts
a directory read as sub-families (made-up sources and headers, no game data)."""
import contextlib
import io
import os
import subprocess
import sys
import tempfile
import unittest
from pathlib import Path
from unittest import mock

from tools.tests import _path  # noqa: F401
from tools.tests._whole_tree import whole_tree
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
struct CPlain {
    u32 nCount;
};
class CGood : public CPlain {
public:
    static bool refl_Equals(const void* a, const void* b);
    static s32 refl_Hash();
    static void refl_AddFields(base::reflection::CClass* cls);
    static void refl_AddAttributes(base::reflection::CClass* cls);
    static const base::reflection::CClass* refl_GetClass();
    static base::reflection::Attributes* Attrs();   // a method's signature is not a member: not followed
    struct refl_Description;
    f32 fSpeed;
    CVec vPos;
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
    # a member whose type has an asm label, one type away
    "include/reflected/CBlobby.h": """\
#include "math/CBlob.h"
class CBlobby {
public:
    static s32 refl_Hash();
    static void refl_AddFields(base::reflection::CClass* cls);
    f32 fTime;
    CBlob oBlob;
};
""",
    # member types, transitively: a base's member's type's member's type has bytes nothing describes; a pointer
    # to that type is not a member of it (CPointing)
    "include/reflected/CDeep.h": """\
struct Entry {
    u8 unk_0x0[0x8];
    s32 refs;
};
struct Holder {
    Entry entries[2];
};
class CPointing {
public:
    static s32 refl_Hash();
    Entry* entry;
    const Holder& holder;
};
struct CDeepBase {
    Holder holder;
};
class CDeep : public CDeepBase {
public:
    static s32 refl_Hash();
    f32 fTime;
};
""",
    # a base class's constructor, defined out of its class in a header, names a global under an asm label
    "include/reflected/CBuilt.h": """\
struct Registry {
    u32 count;
};
extern Registry g_registry asm("g_unk_7100000500");
void Track(Registry* registry);
struct CBuiltBase {
    CBuiltBase();
    u32 n;
};
inline CBuiltBase::CBuiltBase() : n(0) {
    Track(&g_registry);
}
class CBuilt : public CBuiltBase {
public:
    static s32 refl_Hash();
    f32 fTime;
};
""",
    # a name whose inline destructor names a global under an asm label (a temporary of it runs that destructor),
    # and a key whose inline getter, defined out of its class, returns a global named by address
    "include/base/Name.h": """\
struct NamePool {
    u32 count;
};
extern NamePool* g_names asm("g_unk_7100000200");
void ReleaseName(NamePool* pool, const char* text);
class CName {
public:
    CName(const char* text, bool flag);
    ~CName() { ReleaseName(g_names, text); }
    const char* text;
};
void Use(const CName& name);
struct CKey {
    static CKey& None();
    u32 value;
};
extern CKey g_unk_7100000300;
inline CKey& CKey::None() { return g_unk_7100000300; }
void UseKey(const CKey& key);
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
#include "reflected/CBlobby.h"
#include "reflected/CDeep.h"
#include "reflected/CBuilt.h"
#include "base/Name.h"
using base::reflection::CClass;
void InvokeGetSpeed();
extern u8 g_unk_7100000400;
s32 Helper() { return *(s32*)&g_unk_7100000400; }   // the source's own functions are not followed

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
s32 CGood::refl_Hash() { return Helper(); }
void CGood::refl_Name(CClass* cls) { Use(CName("Good", true)); }
void CGood::refl_Key(CClass* cls) { UseKey(CKey::None()); }
void CGood::refl_Mode(CClass* cls) {
    DREAD_REFLECTED_FIELD_OF("CGood::EMode", "eMode", 0);
}
void CGood::refl_Invoke(CClass* cls) {
    DREAD_REFLECTED_FUNCTION_OF("GetSpeed", InvokeGetSpeed);
}
void CGood::refl_Raw(CClass* cls) { cls->m_fields = *(int*)((char*)cls + 0x10); }
struct CGood::refl_Description : base::reflection::ClassDescription {
    static constexpr int size = sizeof(CGood);
};
DREAD_REFLECTED_DECLARED_CLASS(CGood, CBase);

// CBlobby
s32 CBlobby::refl_Hash() { return -1; }
void CBlobby::refl_AddFields(CClass* cls) {
    DREAD_REFLECTED_FIELD(int, "oBlob", offsetof(CBlobby, oBlob));
}
DREAD_REFLECTED_DECLARED_CLASS(CBlobby, CPlain);

// CDeep
s32 CDeep::refl_Hash() { return -1; }
DREAD_REFLECTED_DECLARED_CLASS(CDeep, CPlain);

// CPointing
s32 CPointing::refl_Hash() { return -1; }
DREAD_REFLECTED_DECLARED_CLASS(CPointing, CPlain);

// CBuilt
s32 CBuilt::refl_Hash() { return -1; }
DREAD_REFLECTED_DECLARED_CLASS(CBuilt, CPlain);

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
    "CGood::refl_Hash": "reflection-declared",         # calls a function of its own source (not followed)
    "CPointing::refl_Hash": "reflection-declared",     # members that point to (or refer to) a type with unk_
    # Two steps or more from the text: out of reach since 2026-12-15 (DEPTH 1; the friction audit's 2.14), so
    # declared. test_why shows each one's placeholder at the full reach.
    "CGood::refl_AddAttributes": "reflection-declared",   # TypeAttributes returns Attributes, whose bytes are unk_0x0
    "CBlobby::refl_Hash": "reflection-declared",       # a member's type has an asm label, though the text never
    "CBlobby::refl_AddFields": "reflection-declared",  # touches the member; and a text that names it
    "CDeep::refl_Hash": "reflection-declared",         # member types, transitively, through its base
    "CBuilt::refl_Hash": "reflection-declared",        # its base's constructor names a global under an asm label
    "CGood::refl_Name": "reflection-declared",         # a temporary's inline destructor names one
    "CGood::refl_Key": "reflection-open",              # an inline getter returns a global named by address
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
            # CPointing, declared with nothing in reach, given a member whose pointee's class is not known yet
            with mock.patch.object(rf, "class_data", lambda: ({}, {"CPointing": ["target"]})):
                pointing = rf.classify(SOURCE, "CPointing::refl_Hash", src, headers)
        self.assertEqual(got, NAMES)
        self.assertEqual(pointing, ("reflection-untyped-pointee",
                                    ["CPointing::target: the pointee's class is not known yet"]))
        self.assertEqual(set(NAMES.values()) | {pointing[0]}, set(rf.SUBFAMILIES))

    def test_why_names_the_placeholder_and_what_led_to_it(self):
        with tempfile.TemporaryDirectory() as d:
            src = tree(Path(d))
            headers = rf.Headers(Path(d))
            # at the full reach (DEPTH None, the rule until 2026-12-15), to show each placeholder's step
            why = lambda n, depth=None: rf.classify(SOURCE, n, src, headers, depth)  # noqa: E731
            self.assertEqual(rf.DEPTH, 1)   # the rule: one step from the text (owner, 2026-12-15, the audit's 2.14)
            for n in ("CGood::refl_AddAttributes", "CBlobby::refl_Hash", "CDeep::refl_Hash", "CGood::refl_Name"):
                self.assertEqual(why(n, rf.DEPTH), ("reflection-declared", []), n)
                self.assertEqual(why(n)[0], "reflection-open", n)
            for n in ("CGood::refl_Key", "CPadded::refl_Hash", "CChild::refl_Hash", "CGood::refl_GetClass"):
                self.assertEqual(why(n, rf.DEPTH)[0], "reflection-open", n)   # one step: its class, bases, names
            self.assertEqual(why("CGood::refl_Equals"), ("reflection-declared", []))
            self.assertEqual(why("CGood::refl_AddAttributes")[1], [(2, "unk_0x0", "Attributes")])
            self.assertEqual(why("CGood::refl_Hash"), ("reflection-declared", []))
            self.assertEqual(why("CBlobby::refl_Hash")[1], [(2, "asm(", "CBlob")])
            self.assertEqual(why("CBlobby::refl_AddFields")[1][0], (2, "asm(", "CBlob"))
            # a member's type's members, through a base: CDeep, its base, the base's Holder, Holder's Entry
            self.assertEqual(why("CDeep::refl_Hash")[1], [(3, "unk_0x0", "Entry")])
            # a reached type brings its constructors and destructor (in its block or in a header), at its step;
            # what they name is one step on
            self.assertEqual(why("CBuilt::refl_Hash")[1], [(2, "asm(", "g_registry")])
            self.assertEqual(why("CGood::refl_Name")[1], [(2, "asm(", "g_names")])
            # an inline function the text names brings its body, at the step of its declaration
            # (and the global it names, one step on)
            self.assertEqual(why("CGood::refl_Key")[1], [(1, "g_unk_7100000300", "None"),
                                                         (2, "g_unk_7100000300", "g_unk_7100000300")])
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
            self.assertEqual(why("CBlobby::refl_Hash", 1)[0], "reflection-declared")
            self.assertEqual(why("CDeep::refl_Hash", 2)[0], "reflection-declared")
            # the first placeholder is enough to decide, and is one of the nearest
            self.assertEqual(rf.classify(SOURCE, "CDeep::refl_Hash", src, headers, None, first=True)[1],
                             [(3, "unk_0x0", "Entry")])
            self.assertEqual(why("CPadded::refl_Hash", 0)[0], "reflection-declared")
            self.assertEqual(why("CGood::refl_Raw", 0)[0], "reflection-open")
            self.assertEqual(why("CGood::refl_Invoke")[1], ["DREAD_REFLECTED_FUNCTION_OF"])
            by_address = SOURCE.replace("InvokeGetSpeed", "fn_7100000050")   # an invoker nothing names (2026-12-23)
            self.assertEqual(rf.classify(by_address, "CGood::refl_Invoke", src, rf.Headers(Path(d)))[0], "reflection-open")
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

    def test_definitions_with_a_body(self):
        defs = rf.definitions(
            "struct A : B {\npublic:\n    A() : n(0) { f(); }\n    ~A() { g(); }\n    int Get() const { return n; }\n"
            "    void Decl();\n    int n;\n};\ninline void A::Decl() { h(); }\ntemplate <class T>\n"
            "B::B(T* t) : A(), v{1, 2} {}\ninline int Free(int x) { if (x) { return x; } return 0; }\n"
            "namespace ns {\ninline int Inner() { return 1; }\n}\n"
            "__attribute__((always_inline)) inline base::C& base::C::None() { return g_unk_7100000001; }\n"
            "#define BODY() void Macro() { m(); }\n")
        self.assertEqual([(n, o) for n, o, _ in defs], [("A", "A"), ("~A", "A"), ("Get", "A"), ("Decl", "A"),
                                                        ("B", "B"), ("Free", ""), ("Inner", ""), ("None", "C")])
        self.assertIn("n(0)", defs[0][2])   # a constructor's initializers are its text
        self.assertIn("f()", defs[0][2])
        self.assertIn("return 0", defs[5][2])

    def test_data_members(self):
        got = rf.members(
            "struct S : B {\npublic:\n    S();\n    virtual ~S();\n    static S& None();\n"
            "    bool operator==(const S& o) const;\n    template <class T>\n    void Add(const T& value);\n"
            "    u32 count = 0;\n    IAllocator* allocator = GetDefault();\n    void (*fn)(int);\n"
            "    union {\n        s32 refs;\n    };\n    int Get() const { return count; }\n    u8 unk_0x0[4];\n"
            "    static_assert(sizeof(T) == 4, \"\");\n    friend class F;\n    enum E : u8 { X, Y };\n};")
        self.assertEqual([n for n, _, _ in got], ["count", "allocator", "fn", "refs", "unk_0x0"])
        # a value brings its statement (its type); a pointer only its initializer (the pointee is not part of it)
        self.assertEqual([b.strip() for _, _, b in got], ["u32 count = 0", "GetDefault()", "", "s32 refs",
                                                          "u8 unk_0x0[4]"])
        self.assertEqual([b for _, _, b in rf.members("struct S {\n    Entry* const e;\n    Holder& h;\n"
                                                      "    Value v{1};\n};")], ["", "", "Value v{1}"])

    def test_a_definition_s_own_names(self):
        self.assertEqual(rf.own_names(
            "inline T* Find(const char* str, u64 length, Pool& pool) : base(str) {\n"
            "    if (StringPool* p = g_pool) { u32 n = 0; Entry e{1}; for (u32 i = n; i < count; ++i) {} }\n"
            "    return data; x = y; delete q; a->b; }"),
            {"str", "length", "pool", "p", "n", "e", "i"})

    def test_placeholders(self):
        code = rf.strip('fn_7100123456(); UnkThing t; p->field_0x18; g_unk_7101d47108; p->vf_0x48(); u8 pad_0x40[8]; '
                        'a.attrs_0x70; void f() asm("fn_7100000001"); x = *(u32*)((char*)p + 0x10); '
                        '// fn_7100000002\nconst char* s = "g_unk_7100000003"; UnkNoArg(); m_count = 0x10;')
        self.assertEqual(rf.open_tokens(code), ["fn_7100123456", "UnkThing", "field_0x18", "g_unk_7101d47108", "vf_0x48",
                                                "pad_0x40", "attrs_0x70", "asm(", "(char*)p+0x10"])

    def test_placeholders_in_any_case(self):
        code = rf.strip("#define UNK_GROW_ATTR\nUNK_GROW_ATTR T& At(u32 i); Unk_flag x; FN_7100123456(); "
                        "u32 Unknown; UNKNOWN_LIMIT; UnkNoArg(); int unknown; MAX_UNK;")
        self.assertEqual(rf.open_tokens(code), ["UNK_GROW_ATTR", "UNK_GROW_ATTR", "Unk_flag", "FN_7100123456"])

    def test_steering_forms(self):
        code = rf.strip('volatile u32 n; asm volatile("" ::: "memory"); if (x) {} else {} '
                        "__attribute__((always_inline)) void f(); __attribute__((noinline)) void g(); "
                        "[[gnu::always_inline]] void h(); __attribute__((aligned(8))) u8 b[8]; "
                        "__builtin_memcpy(p, q, 4); for (;;) {} reinterpret_cast<u64*>(p);")
        self.assertEqual(rf.open_tokens(code), ["volatile", "asmvolatile(", "if(x){}", "else{}",
                                                "__attribute__((always_inline))", "__attribute__((noinline))",
                                                "[[gnu::always_inline]]"])

    def test_a_union_that_wraps_a_member_steers(self):
        code = rf.strip("struct Entry {\n    char* copy;\n    union {\n        s32 ref_count;\n    };\n"
                        "    union { u64 key; const u64* key_ref; };\n    union { f32 f; u32 bits; };\n};\n"
                        "union Raw { void* object; u64 raw; };\n")
        self.assertEqual(rf.open_tokens(code), ["union", "union"])

    def test_a_steering_form_in_reach_opens_a_function(self):
        with tempfile.TemporaryDirectory() as d:
            root = Path(d)
            (root / "include").mkdir()
            (root / "src" / "reflection").mkdir(parents=True)
            (root / "include" / "Vec.h").write_text(
                "#ifndef UNK_GROW_ATTR\n#define UNK_GROW_ATTR\n#endif\n"
                "template <class T> struct Vec { T* data; UNK_GROW_ATTR T& GrowAt(u32 i) { return data[i]; } };\n"
                "struct Name { __attribute__((always_inline)) Name(int) {} int id; };\n", encoding="utf-8")
            (root / "include" / "C.h").write_text(
                '#include "Vec.h"\nstruct CHolder { Vec<int> list; static void refl_A(); };\n'
                "struct CNamed { Name name; static void refl_A(); };\n"
                "struct CClean { int n; static void refl_A(); };\n", encoding="utf-8")
            src = root / "src" / "reflection" / "C.cpp"
            text = ('#include "C.h"\nDREAD_REFLECTED_DECLARED_CLASS(CHolder, X)\nDREAD_REFLECTED_DECLARED_CLASS(CNamed, X)\n'
                    "DREAD_REFLECTED_DECLARED_CLASS(CClean, X)\nvoid CHolder::refl_A() { CHolder h; }\n"
                    "void CNamed::refl_A() { CNamed c; }\nvoid CClean::refl_A() { CClean c; }\n")
            src.write_text(text, encoding="utf-8")
            headers = rf.Headers(root)
            # at the full reach (--why and --census still follow it): the forms are in the members' types, a step
            # beyond the rule's (DEPTH 1), which keeps the three declared
            fam = {n: rf.classify(text, f"void {n}::refl_A()", src, headers, None)
                   for n in ("CHolder", "CNamed", "CClean")}
            rule = {n: rf.classify(text, f"void {n}::refl_A()", src, headers)[0] for n in ("CHolder", "CNamed", "CClean")}
        self.assertEqual(set(rule.values()), {"reflection-declared"})
        self.assertEqual(fam["CHolder"][0], "reflection-open")
        self.assertIn("UNK_GROW_ATTR", [t for _, t, _ in fam["CHolder"][1]])
        self.assertEqual(fam["CNamed"][0], "reflection-open")
        self.assertIn("__attribute__((always_inline))", [t for _, t, _ in fam["CNamed"][1]])
        self.assertEqual(fam["CClean"], ("reflection-declared", []))

    def test_an_alias_in_a_reached_block_leads_to_its_type(self):
        # the read of 2026-12-06: a `using Value = ...` inside a member's type named a type with a placeholder
        self.assertEqual(rf.aliases("struct S {\n    using Value = Id;\n    typedef Other Name;\n"
                                    "    typedef Thing Arr[2];\n    int Get() { using Local = Hidden; return 0; }\n"
                                    "    struct In { using Deep = Inner; };\n    u32 n;\n};"),
                         [("Value", "using Value = Id"), ("Name", "typedef Other Name"),
                          ("Arr", "typedef Thing Arr[2]"), ("Deep", "using Deep = Inner")])
        with tempfile.TemporaryDirectory() as d:
            root = Path(d)
            (root / "include").mkdir()
            (root / "src" / "reflection").mkdir(parents=True)
            (root / "include" / "Ids.h").write_text(
                "struct UnkSource;\nstruct Id { int id; UnkSource* source; };\n"
                "struct Table { using Value = Id; Value* values; u32 count; };\n"
                "struct Named { typedef Id Value; Value* values; };\n"
                "struct Plain { using Count = u32; Count n; };\n", encoding="utf-8")
            (root / "include" / "C.h").write_text(
                '#include "Ids.h"\nstruct CUsing { Table table; static void refl_A(); };\n'
                "struct CTypedef { Named named; static void refl_A(); };\n"
                "struct CPlain { Plain plain; static void refl_A(); };\n", encoding="utf-8")
            src = root / "src" / "reflection" / "C.cpp"
            text = ('#include "C.h"\nDREAD_REFLECTED_DECLARED_CLASS(CUsing, X)\nDREAD_REFLECTED_DECLARED_CLASS(CTypedef, X)\n'
                    "DREAD_REFLECTED_DECLARED_CLASS(CPlain, X)\nvoid CUsing::refl_A() {}\n"
                    "void CTypedef::refl_A() {}\nvoid CPlain::refl_A() {}\n")
            src.write_text(text, encoding="utf-8")
            headers = rf.Headers(root)
            # at the full reach: the alias is in a member's type, a step beyond the rule's (DEPTH 1)
            fam = {n: rf.classify(text, f"void {n}::refl_A()", src, headers, None)
                   for n in ("CUsing", "CTypedef", "CPlain")}
        self.assertEqual(fam["CUsing"][0], "reflection-open")
        self.assertIn("UnkSource", [t for _, t, _ in fam["CUsing"][1]])
        self.assertEqual(fam["CTypedef"][0], "reflection-open")
        self.assertEqual(fam["CPlain"], ("reflection-declared", []))


def classified_in(headers: dict[str, str], bodies: dict[str, str], depth=None) -> dict[str, tuple[str, list]]:
    """Each class of `bodies` (class name -> the body of its refl_A) classified, in a made-up tree: the headers, and
    a source that includes them all and defines each refl_A, with each class declared by a header of its own. At the
    full reach by default (`depth` None, which --why and --census follow): the lookups are what is tested."""
    with tempfile.TemporaryDirectory() as d:
        root = Path(d)
        (root / "src" / "reflection").mkdir(parents=True)
        for rel, text in headers.items():
            (root / "include" / rel).parent.mkdir(parents=True, exist_ok=True)
            (root / "include" / rel).write_text(text, encoding="utf-8")
        src = root / "src" / "reflection" / "C.cpp"
        text = "".join(f'#include "{rel}"\n' for rel in headers)
        text += "".join(f"DREAD_REFLECTED_DECLARED_CLASS({c}, X)\n" for c in bodies)
        text += "".join(f"void {c}::refl_A(base::reflection::CClass* cls) {{\n{b}\n}}\n" for c, b in bodies.items())
        src.write_text(text, encoding="utf-8")
        h = rf.Headers(root)
        return {c: rf.classify(text, f"void {c}::refl_A(base::reflection::CClass*)", src, h, depth) for c in bodies}


class Lookups(unittest.TestCase):
    """A name a function's text names is looked up for what it means: a qualified name by its qualifier, a member
    access through the object's declared type, a bare name in the function's own class and then at namespace
    scope. Where the text does not decide, every declaration of the name still charges, marked by bare name (brief
    O; the survey of the open pool found functions held by another class's member of the same name)."""

    TRAITS = """\
struct Desc { static constexpr bool (*equals)(const void*, const void*) = nullptr; static int Make() { return 0; } };
template <class T>
struct Traits {
    static constexpr auto equals = T::equals;
};
extern int g_made asm("g_unk_7100000800");
struct OtherDesc { static constexpr int (*equals)() = nullptr; static int Make(); };
inline int OtherDesc::Make() { return g_made; }
"""

    def test_a_qualified_name_means_its_qualifier_s_member(self):
        fam = classified_in({"T.h": self.TRAITS + "struct CQual { static void refl_A(); };\n"
                                                  "struct COther { static void refl_A(); };\n"},
                            {"CQual": "Use(Traits<Desc>::equals); Use(Desc::Make());",
                             "COther": "Use(OtherDesc::Make());"})   # the charge must stay: that Make is labelled
        self.assertEqual(fam["CQual"], ("reflection-declared", []))
        self.assertEqual(fam["COther"][0], "reflection-open")
        self.assertEqual(fam["COther"][1][0][1:], ("asm(", "g_made"))   # its body names a labelled global

    def test_a_member_access_goes_through_the_object_s_declared_type(self):
        headers = {"V.h": """\
extern int g_taken asm("g_unk_7100000700");
template <class T>
struct Vec {
    T* data;
    Vec(Vec&& other) : data(other.data) { other.data = nullptr; }
    int Size() const { return 0; }
};
struct Holder { int Size() const; };
inline int Holder::Size() const { return g_taken; }
struct CVecUser { Vec<int> list; static void refl_A(); };
struct CHolderUser { static void refl_A(); };
struct CUnknown { static void refl_A(); };
"""}
        fam = classified_in(headers, {
            "CVecUser": "Vec<int>* v = &list; Use(v->Size());",
            "CHolderUser": "Holder& h = Get(); Use(h.Size());",   # the charge must stay: Holder's Size is labelled
            "CUnknown": "Use(Get().Size());",                    # the text does not show the object's type
        })
        self.assertEqual(fam["CVecUser"], ("reflection-declared", []))
        self.assertEqual(fam["CHolderUser"][0], "reflection-open")
        self.assertEqual(fam["CHolderUser"][1][0][1:], ("asm(", "g_taken"))
        self.assertEqual(fam["CUnknown"][0], "reflection-open")
        self.assertEqual(fam["CUnknown"][1][0][1:], ("asm(", "g_taken" + rf.BARE))   # the mark goes on with what it brings

    def test_a_bare_name_means_its_own_class_s_member_then_a_namespace_s(self):
        headers = {"B.h": """\
struct UnkPart;
namespace game {
void Reset(int n);
struct CBare {
    static void refl_A();
    static int Count();
};
struct CStranger { static UnkPart* Count(); };
struct CFree { static void refl_A(); };
struct CMember { static void refl_A(); };
struct CNowhere { static void refl_A(); };
struct CLabelled { static void refl_A(); };
UnkPart* Make();
void Reset(int n, int m) asm("fn_7100000900");
struct CDistant { static UnkPart* Lost(); };
}
"""}
        fam = classified_in(headers, {
            "game::CBare": "Use(Count());",      # its own class's Count, not CStranger's
            "game::CMember": "Use(Count());",    # not its class's: no namespace one either, so any (by bare name)
            "game::CFree": "Use(Make());",       # the charge must stay: the namespace's own Make returns an Unk
            "game::CNowhere": "Use(Lost());",    # only another class has one: the text does not decide
            "game::CLabelled": "Reset(1, 2);",   # the charge must stay: an overload of the namespace has a label
        })
        self.assertEqual(fam["game::CBare"], ("reflection-declared", []))
        self.assertEqual(fam["game::CMember"][1][0][1:], ("UnkPart", "Count" + rf.BARE))
        self.assertEqual(fam["game::CFree"][1][0][1:], ("UnkPart", "Make"))
        self.assertEqual(fam["game::CNowhere"][1][0][1:], ("UnkPart", "Lost" + rf.BARE))
        self.assertEqual(fam["game::CLabelled"][0], "reflection-open")
        self.assertIn(("asm(", "Reset"), [w[1:] for w in fam["game::CLabelled"][1]])

    def test_a_specialization_is_the_one_its_arguments_name(self):
        headers = {"O.h": """\
struct CType { int kind; };
struct EMode { int v; };
struct EOther { int v; };
template <class T>
struct TypeObject { static CType object; };
template <> CType TypeObject<EOther>::object asm("g_unk_7100000a00");
struct CPrimary { static void refl_A(); };
struct CSpecial { static void refl_A(); };
struct CParam { static void refl_A(); };
"""}
        fam = classified_in(headers, {
            "CPrimary": "Use(&TypeObject<EMode>::object);",
            "CSpecial": "Use(&TypeObject<EOther>::object);",   # the charge must stay: that one has a label
            "CParam": "Use(&TypeObject<Q>::object);",          # Q is no type the text shows: unsure, so charged
        })
        self.assertEqual(fam["CPrimary"], ("reflection-declared", []))
        self.assertEqual(fam["CSpecial"][1][0][1:], ("asm(", "object"))
        self.assertEqual(fam["CParam"][1][0][1:], ("asm(", "object" + rf.BARE))

    def test_a_function_s_own_names_name_nothing_outside_it(self):
        headers = {"P.h": "struct UnkThing;\nstruct Other { UnkThing* item; };\n"
                          "struct COwn { static void refl_A(); };\nstruct CUses { static void refl_A(); };\n"}
        fam = classified_in(headers, {"COwn": "int item = 0; Use(item);",
                                      "CUses": "Use(item);"})   # not its own: Other::item, by bare name
        self.assertEqual(fam["COwn"], ("reflection-declared", []))
        self.assertEqual(fam["CUses"][1][0][1:], ("UnkThing", "item" + rf.BARE))

    def test_a_class_template_s_members_belong_to_it(self):
        # a class template's inline constructor is its class's (it used to belong to none): a temporary runs it
        headers = {"K.h": """\
extern int g_count asm("g_unk_7100000b00");
template <class T>
struct Counted {
    Counted() { ++g_count; }
    T value;
};
struct CCounted { static void refl_A(); };
"""}
        fam = classified_in(headers, {"CCounted": "Counted<int> c;"})
        self.assertEqual(fam["CCounted"][0], "reflection-open")
        self.assertEqual(fam["CCounted"][1][0][1:], ("asm(", "g_count"))
        self.assertEqual([(n, o) for n, o, _ in rf.definitions(headers["K.h"])], [("Counted", "Counted")])

    def test_how_a_text_names_each_name(self):
        u = rf.uses("Traits<Desc>::equals; ::Free(); this->n; Vec<int>* v; v->data; f().x; ns::A::B b; plain;")
        self.assertEqual(u["equals"], {("qualified", "Traits<Desc>")})
        self.assertEqual(u["Free"], {("qualified", "")})
        self.assertEqual(u["n"], {("member", "this")})
        self.assertEqual(u["data"], {("member", "Vec")})
        self.assertEqual(u["x"], {("member", "")})
        self.assertEqual(u["B"], {("qualified", "A")})
        self.assertEqual(u["plain"], {("bare", "")})
        decls = rf.scoped_declarations("namespace a::b {\nstruct S { int m; enum E { One, Two }; };\n}\n"
                                       "template <> T X<Y>::z asm(\"g\");\n")[0]
        self.assertEqual(decls["m"][0][2], (("ns", "b"), ("class", "S")))
        self.assertEqual(decls["S"][0][2], (("ns", "b"),))
        self.assertEqual(decls["z"][0][2], (("class", "X<Y>"),))
        self.assertEqual(rf.member_of(decls["Two"][0][2]), "S")   # an unscoped enumerator is its class's


class UntypedPointee(unittest.TestCase):
    """reflection-untyped-pointee: a class in the function's class reach holds a pointer whose pointee's class is
    not known yet, read from the rows tools/gen_classes.py writes the headers from."""

    ROWS = [
        {"class": "game::CHolder", "offset": "0x10", "type": "void*", "name": "thing", "init": "", "source": "s",
         "note": "Pointee's class not known yet: something"},
        {"class": "game::CHost", "offset": "0x18", "type": "base::FixedVector<void*, 3>", "name": "things",
         "init": "", "source": "s", "note": "pointee's class not known yet: some things"},
        {"class": "game::CErased", "offset": "0x10", "type": "void*", "name": "context", "init": "", "source": "s",
         "note": "Untyped by design: a callback's context"},
    ]
    PARENTS = {"game::CHolder": "base::CRoot", "game::CDerived": "game::CHolder", "game::CHost": "base::CRoot",
               "game::CHost::CTunableHost": "base::CTunable", "game::CErased": "base::CRoot", "base::CRoot": "",
               "base::CTunable": "", "game::CPlainNested": ""}

    def data(self):
        import gen_classes
        return self.PARENTS, gen_classes.untyped_pointees(gen_classes.extra_from_rows(self.ROWS, []))

    def held(self, cls, recorded=None, kind=False):
        with mock.patch.object(rf, "class_data", self.data), \
                mock.patch.object(rf, "recorded_pointees", lambda: recorded or {}):
            return rf.untyped_in_reach(cls, recorded=kind)

    def test_a_recorded_pointee_does_not_count_and_an_unrecorded_one_still_does(self):
        rows = {"game::CHolder": frozenset({"thing"})}
        self.assertEqual(self.held("game::CDerived", rows), [])
        self.assertEqual(self.held("game::CDerived", rows, kind=True), ["game::CHolder::thing"])
        self.assertEqual(self.held("game::CHost::CTunableHost", rows), ["game::CHost::things"])   # no row
        self.assertEqual(self.held("game::CHolder", {"game::CHost": frozenset({"thing"})}),   # another class's row
                         ["game::CHolder::thing"])

    def test_classify_with_and_without_a_row(self):
        with tempfile.TemporaryDirectory() as d:
            src = tree(Path(d))
            headers = rf.Headers(Path(d))
            with mock.patch.object(rf, "class_data", lambda: ({"CGood": "CPlain"}, {"CPlain": ["target"]})):
                with mock.patch.object(rf, "recorded_pointees", lambda: {"CPlain": frozenset({"target"})}):
                    documented: list = []
                    recorded = rf.classify(SOURCE, "CGood::refl_Equals", src, headers, documented=documented)
                with mock.patch.object(rf, "recorded_pointees", lambda: {"CPlain": frozenset({"other"})}):
                    unrecorded = rf.classify(SOURCE, "CGood::refl_Equals", src, headers)
        self.assertEqual(recorded, ("reflection-declared", []))
        self.assertIn((0, "CPlain::target (pointee)", "its class reach"), documented)
        self.assertEqual(unrecorded, ("reflection-untyped-pointee",
                                      ["CPlain::target: the pointee's class is not known yet"]))

    def test_the_generator_s_rows_give_the_unknown_kind_only(self):
        self.assertEqual(self.data()[1], {"game::CHolder": ["thing"], "game::CHost": ["things"]})

    def test_a_class_with_one_its_derived_class_and_a_nested_tunable_whose_host_has_one(self):
        self.assertEqual(self.held("game::CHolder"), ["game::CHolder::thing"])
        self.assertEqual(self.held("game::CDerived"), ["game::CHolder::thing"])          # through its base
        self.assertEqual(self.held("game::CHost::CTunableHost"), ["game::CHost::things"])  # through its host
        self.assertEqual(rf.class_reach("game::CHost::CTunableHost", self.PARENTS),
                         ["game::CHost::CTunableHost", "base::CTunable", "game::CHost", "base::CRoot"])

    def test_an_erasure_by_design_stays_declared(self):
        self.assertEqual(self.held("game::CErased"), [])
        self.assertEqual(self.held("game::CPlainNested"), [])   # `game` is a namespace, not a class

    def test_classify_and_why(self):
        with tempfile.TemporaryDirectory() as d:
            src = tree(Path(d))
            headers = rf.Headers(Path(d))
            with mock.patch.object(rf, "class_data", lambda: ({"CGood": "CPlain"}, {"CPlain": ["target"]})):
                derived = rf.classify(SOURCE, "CGood::refl_Equals", src, headers)
                still_open = rf.classify(SOURCE, "CGood::refl_Raw", src, headers)[0]
            with mock.patch.object(rf, "class_data", lambda: ({"CGood": "CPlain"}, {})):
                plain = rf.classify(SOURCE, "CGood::refl_Equals", src, headers)
        self.assertEqual(derived, ("reflection-untyped-pointee",
                                   ["CPlain::target: the pointee's class is not known yet"]))
        self.assertEqual(still_open, "reflection-open")   # a placeholder decides first
        self.assertEqual(plain, ("reflection-declared", []))

    def test_an_untyped_member_must_say_its_kind(self):
        import gen_classes
        bad = [{**self.ROWS[0], "note": "something"}]
        with self.assertRaises(gen_classes.LayoutError):
            gen_classes.extra_from_rows(bad, [])
        wrong = [{**self.ROWS[0], "type": "u8*"}]
        with self.assertRaises(gen_classes.LayoutError):
            gen_classes.extra_from_rows(wrong, [])


class DocumentedUnknown(unittest.TestCase):
    """A member data/documented_unknowns.csv lists for its class does not open a function (owner, 2026-12-05); the
    same name on another class still does. The table is made up here."""

    def test_a_documented_member_does_not_block(self):
        from unittest import mock
        with tempfile.TemporaryDirectory() as d:
            root = Path(d)
            (root / "include").mkdir()
            (root / "src" / "reflection").mkdir(parents=True)
            (root / "include" / "C.h").write_text(
                "struct CFunc {\n    virtual bool vf_0x20() const;\n    bool inherited;\n"
                "    // Documented unknown: set nowhere.\n    bool unk_0xb1;\n};\n"
                "struct COther { bool unk_0xb1; };\n"
                "struct CHolder { CFunc f; static void refl_A(); };\n"
                "struct CMixed { CFunc f; COther o; static void refl_A(); };\n", encoding="utf-8")
            src = root / "src" / "reflection" / "C.cpp"
            text = ('#include "C.h"\nDREAD_REFLECTED_DECLARED_CLASS(CHolder, X)\n'
                    "DREAD_REFLECTED_DECLARED_CLASS(CMixed, X)\n"
                    "void CHolder::refl_A() { CHolder h; }\nvoid CMixed::refl_A() { CMixed m; }\n")
            src.write_text(text, encoding="utf-8")
            table = {"CFunc": frozenset({"unk_0xb1", "vf_0x20"})}
            # at the full reach (a member's type, a step beyond the rule's DEPTH 1), as --why and --census follow it
            with mock.patch.object(rf.du, "_DEFAULT", table):
                docs = {"CHolder": [], "CMixed": []}
                fam = {n: rf.classify(text, f"void {n}::refl_A()", src, rf.Headers(root), None, documented=docs[n])
                       for n in docs}
            without = {n: rf.classify(text, f"void {n}::refl_A()", src, rf.Headers(root), None)[0] for n in docs}
        self.assertEqual(fam["CHolder"], ("reflection-declared", []))
        self.assertEqual(sorted({t for _, t, _ in docs["CHolder"]}), ["CFunc::unk_0xb1", "CFunc::vf_0x20"])
        self.assertEqual(fam["CMixed"][0], "reflection-open")
        self.assertEqual([t for _, t, _ in fam["CMixed"][1]], ["unk_0xb1"])   # COther's, not CFunc's
        self.assertEqual(without, {"CHolder": "reflection-open", "CMixed": "reflection-open"})   # no row, no tier

    def test_a_member_named_by_its_offset_does_not_block(self):
        """`field_0x<offset>` alone leaves the function in reflection-declared (KNOWN_MEMBER); a second kind doesn't."""
        with tempfile.TemporaryDirectory() as d:
            root = Path(d)
            (root / "include").mkdir()
            (root / "src" / "reflection").mkdir(parents=True)
            (root / "include" / "C.h").write_text(
                "struct CA { bool field_0x10; static void refl_A(); };\n"
                "struct CB { bool field_0x10; u8 pad_0x11[7]; static void refl_A(); };\n", encoding="utf-8")
            src = root / "src" / "reflection" / "C.cpp"
            text = '#include "C.h"\n' + "".join(f"DREAD_REFLECTED_DECLARED_CLASS({c}, X)\nvoid {c}::refl_A() {{}}\n"
                                                for c in ("CA", "CB"))
            src.write_text(text, encoding="utf-8")
            fam = {c: rf.classify(text, f"void {c}::refl_A()", src, rf.Headers(root), first=True) for c in ("CA", "CB")}
        self.assertEqual(fam["CA"], ("reflection-declared", []))
        self.assertEqual((fam["CB"][0], [t for _, t, _ in fam["CB"][1]]), ("reflection-open", ["pad_0x11"]))

    def test_the_block_is_judged_in_its_file(self):
        """The rule runs on the whole header, so a block of the listed name in another namespace ties nothing,
        though its own text is the same as the listed class's."""
        from unittest import mock
        with tempfile.TemporaryDirectory() as d:
            root = Path(d)
            (root / "include").mkdir()
            (root / "src" / "reflection").mkdir(parents=True)
            (root / "include" / "C.h").write_text(
                "namespace game {\nstruct CFunc {\n    bool unk_0xb1;\n};\n}\n"
                "struct CHolder { game::CFunc f; static void refl_A(); };\n", encoding="utf-8")
            src = root / "src" / "reflection" / "C.cpp"
            text = ('#include "C.h"\nDREAD_REFLECTED_DECLARED_CLASS(CHolder, X)\n'
                    "void CHolder::refl_A() { CHolder h; }\n")
            src.write_text(text, encoding="utf-8")
            with mock.patch.object(rf.du, "_DEFAULT", {"base::CFunc": frozenset({"unk_0xb1"})}):   # full reach
                fam = rf.classify(text, "void CHolder::refl_A()", src, rf.Headers(root), None)
            with mock.patch.object(rf.du, "_DEFAULT", {"game::CFunc": frozenset({"unk_0xb1"})}):
                ok = rf.classify(text, "void CHolder::refl_A()", src, rf.Headers(root), None)
        self.assertEqual(fam[0], "reflection-open")
        self.assertEqual([t for _, t, _ in fam[1]], ["unk_0xb1"])
        self.assertEqual(ok, ("reflection-declared", []))

    def test_a_piece_in_two_files_is_judged_the_same_whichever_comes_first(self):   # round 3, item D
        from unittest import mock
        block = "struct CFunc {\n    bool field_0xb1;\n};\n"
        with tempfile.TemporaryDirectory() as d:
            root = Path(d)
            (root / "include").mkdir()
            (root / "include" / "a.h").write_text("namespace ns {\n" + block + "}\n", encoding="utf-8")
            (root / "include" / "b.h").write_text("namespace game {\n" + block + "}\n", encoding="utf-8")
            got = []
            with mock.patch.object(rf.du, "_DEFAULT", {"ns::CFunc": frozenset({"field_0xb1"})}):
                for order in (("a.h",), ("a.h", "b.h"), ("b.h", "a.h")):
                    h = rf.Headers(root)
                    facts = []
                    for name in order:
                        h.parsed(root / "include" / name)
                        piece = next(p for _, is_type, p in h.decls["CFunc"] if is_type)
                        facts.append(h.facts(piece))
                    got.append(facts)
                (root / "include" / "b.h").unlink()
                alone = rf.Headers(root)
                alone.parsed(root / "include" / "a.h")
                tied = alone.facts(next(p for _, t, p in alone.decls["CFunc"] if t))
        for facts in got:
            for f in facts:
                self.assertEqual((f[0], f[2]), (["field_0xb1"], []))   # the game:: copy refuses for both
        self.assertEqual((tied[0], tied[2]), ([], ["ns::CFunc::field_0xb1"]))

    @whole_tree
    def test_the_real_header_s_three_members(self):   # round 3, item E: a positive tie through the real path
        h = rf.Headers()
        path = (h.root / "include" / "base" / "reflection" / "ReflectedAttributes.h").resolve()
        h.parsed(path)
        documented = set()
        for name in ("CVariable", "CFunction"):
            for p, is_type, piece in h.decls.get(name, ()):
                if is_type and p == path:
                    documented.update(h.facts(piece)[2])
        self.assertEqual(documented, {"base::reflection::CVariable::field_0xa9",
                                      "base::reflection::CFunction::field_0xb1",
                                      "base::reflection::CFunction::vf_0x20"})

    def test_the_census_line(self):
        rows = [(None, 1, "a", "reflection-declared", [], ["CFunc::vf_0x20"]),
                (None, 2, "b", "reflection-open", [(1, "UnkX", "")], ["CFunc::field_0xb1"]),
                (None, 3, "c", "reflection-declared", [], [])]
        line = rf.census_documented(rows, {1: 8, 2: 16, 3: 4})
        self.assertIn("2 functions, 1 reflection-declared (8 bytes) and 1 reflection-open (16 bytes)", line)
        self.assertIn("Members: CFunc::field_0xb1, CFunc::vf_0x20.", line)
        self.assertIn("No function reaches a documented unknown", rf.census_documented(rows[2:], {}))
        self.assertIn("No function reaches a recorded unknown pointee", line)

    def test_the_census_line_keeps_pointees_apart(self):
        rows = [(None, 1, "a", "reflection-declared", [], ["CFunc::vf_0x20", "CHolder::thing" + rf.POINTEE]),
                (None, 2, "b", "reflection-declared", [], ["CHolder::thing" + rf.POINTEE])]
        line = rf.census_documented(rows, {1: 8, 2: 16})
        self.assertIn("Documented unknowns in reach (data/documented_unknowns.csv; not placeholders): 1 functions, "
                      "1 reflection-declared (8 bytes)", line)
        self.assertIn("Members: CFunc::vf_0x20.", line)
        self.assertIn("Recorded unknown pointees in reach (data/documented_unknowns.csv; not placeholders): 2 functions, "
                      "2 reflection-declared (24 bytes)", line)
        self.assertIn("Members: CHolder::thing.", line)


SEED_SCRIPT = r'''
import json, sys, tempfile
from pathlib import Path
sys.path.insert(0, sys.argv[1])
import refl_families as rf
names = ["Alpha", "Bravo", "Charlie", "Delta", "Echo", "Foxtrot", "Golf", "Hotel", "India", "Juliet"]
with tempfile.TemporaryDirectory() as d:
    root = Path(d)
    (root / "include").mkdir()
    (root / "src" / "reflection").mkdir(parents=True)
    head = "".join(f"struct T{n} {{ u8 unk_0x0[8]; }};\nextern T{n} g{n};\n" for n in names)
    (root / "include" / "all.h").write_text(head)
    body = " ".join(f"Use(g{n});" for n in names)
    raw = ('#include "all.h"\nclass CMany { static void refl_Hash(); };\n'
           'void CMany::refl_Hash() { ' + body + ' }\n'
           'DREAD_REFLECTED_DECLARED_CLASS(CMany, CBase);\n')
    src = root / "src" / "reflection" / "CMany.cpp"
    src.write_text(raw)
    print(json.dumps(rf.classify(raw, "CMany::refl_Hash", src, rf.Headers(root), None, True)))
'''


class Deterministic(unittest.TestCase):
    """The placeholder a function is first for (the census counts a function under that one) is a function of the
    tree, not of the interpreter's hash seed: a text that names several declarations with placeholders."""

    def run_with(self, seed: str) -> str:
        env = dict(os.environ, PYTHONHASHSEED=seed)
        return subprocess.run([sys.executable, "-c", SEED_SCRIPT, str(Path(rf.__file__).parent)], env=env,
                              capture_output=True, text=True, check=True).stdout

    def test_the_first_placeholder_does_not_depend_on_the_hash_seed(self):
        outs = {seed: self.run_with(seed) for seed in "01234567"}
        self.assertIn("reflection-open", outs["0"])
        self.assertEqual(len(set(outs.values())), 1, outs)


class Counted(unittest.TestCase):
    """names_report over the made-up tree: a directory read as sub-families counts by their reads alone, each read
    while its key is the sub-family's key (owner, 2026-12-15). reflection-declared, which the reads here are of, counts
    by the script checks instead (COUNTED_BY_CHECKS; owner, 2026-12-28): only the test of that leaves it so."""

    def setUp(self):
        from unittest import mock
        p = mock.patch.object(progress, "COUNTED_BY_CHECKS", frozenset())
        p.start()
        self.addCleanup(p.stop)

    def report(self, rows: list[tuple], edit=None, steered: str | None = None) -> dict:
        """`rows`: (family, date, verdict, failed, key), key "now" for the family's key in the tree, "" for none, or
        any other text; `edit`, a change made to the source after the keys of the rows are taken."""
        import family_read
        with tempfile.TemporaryDirectory() as d:
            root = Path(d)
            src = tree(root)
            reads = root / "family_reads.csv"
            names = list(NAMES)
            table = [{"address": f"{0x100 + i:x}", "size": "8", "name": n} for i, n in enumerate(names)]
            qa = {0x100 + i: ("match_generated", False) for i in range(len(names))}
            qa[0x100 + names.index("CGood::refl_Copy")] = ("unproven", False)   # not matching: in no figure
            if steered:
                qa[0x100 + names.index(steered)] = ("match_generated", True)
            progress._CACHE_OBJECTS["made"] = [(Path("reflection/Made.o.diff.json"),
                                                [{"address": 0x100 + i, "name": n} for i, n in enumerate(names)])]
            old = progress.ROOT
            progress.ROOT = root
            try:
                keys = progress.split_keys(progress.split_classes("made"))
                lines = []
                for family, date, verdict, failed, key in rows:
                    key = keys.get(family, "") if key == "now" else key
                    seed = family_read.derive_seed(family, key) if key else 1
                    lines.append(f"{family},src/reflection/*.cpp,abc,{date},20,{verdict},reader,n,{failed},{seed},{key}")
                reads.write_text(",".join(progress.FAMILY_COLUMNS) + "\n" + "".join(ln + "\n" for ln in lines),
                                 encoding="utf-8")
                if edit:
                    src.write_text(edit(SOURCE), encoding="utf-8")
                return progress.names_report("made", table, qa, reads)
            finally:
                progress.ROOT = old
                del progress._CACHE_OBJECTS["made"]

    def test_every_matching_function_is_in_one_sub_family_row(self):
        n = self.report([])
        subs = n["subfamilies"]["reflection"]
        self.assertEqual(list(subs), list(rf.SUBFAMILIES))
        self.assertEqual({s: v["functions"] for s, v in subs.items()},
                         {"reflection-declared": 10, "reflection-open": 7, "reflection-untyped-pointee": 0,
                          "reflection-functions": 1, "reflection-undeclared": 2, "reflection-other": 3})
        self.assertEqual(sum(v["functions"] for v in subs.values()), n["generated"]["reflection"]["matching"]["functions"])
        self.assertEqual({v["state"] for v in subs.values()}, {"not read"})
        self.assertEqual(n["read_passed"]["functions"], 0)
        self.assertEqual(n["generated"]["reflection"]["clean"]["functions"], 0)

    def test_class_descriptions_count_by_the_checks(self):
        """With no read, and with a failed one: a matching function of theirs counts unless it has a steering form."""
        from unittest import mock
        with mock.patch.object(progress, "COUNTED_BY_CHECKS", frozenset({"reflection-declared"})):
            for reads in ([], [("reflection-declared", "2026-12-16", "fail", 1, "now")]):
                n = self.report(reads, steered="CGood::refl_Hash")
                self.assertEqual(n["by_checks"], {"functions": 9, "bytes": 72})
                self.assertEqual(n["by_checks_steered"]["functions"], 1)
                self.assertEqual(n["read_passed"]["functions"], 0)
                self.assertEqual(n["subfamilies"]["reflection"]["reflection-declared"]["state"], "checks")
                self.assertEqual(progress.headline({"complete": {"functions": 1, "bytes": 8}}, n),
                                 {"functions": 10, "bytes": 80})

    def test_a_sub_family_s_passing_read_counts_its_functions_only(self):
        # one clean read of 20 is enough (owner, 2026-12-15)
        n = self.report([("reflection-declared", "2026-12-16", "pass", 0, "now")])
        self.assertEqual(n["read_passed"], {"functions": 10, "bytes": 80})
        self.assertEqual(n["subfamilies"]["reflection"]["reflection-declared"]["state"], "passed")
        self.assertEqual(n["subfamilies"]["reflection"]["reflection-open"]["state"], "not read")
        q = {k: {"functions": 0, "bytes": 0} for k in progress.QUALITIES}
        self.assertEqual(progress.headline(q, n), {"functions": 10, "bytes": 80})

    def test_untyped_pointee_never_counts_whatever_a_row_says(self):
        # #1167: the sub-family is uncounted by rule, not only for want of a read
        n = self.report([("reflection-untyped-pointee", "2026-12-16", "pass", 0, "x" * 64)])
        sub = n["subfamilies"]["reflection"]["reflection-untyped-pointee"]
        self.assertEqual(sub["state"], "not read")
        self.assertIn("pointees", sub["detail"])
        self.assertIn("not counted (", progress.read_state(sub))
        self.assertNotIn("reflection-untyped-pointee", n["read_passed_families"])
        self.assertEqual(n["read_passed"]["functions"], 0)

    def test_history_counts_nothing(self):
        for family in ("reflection", "refl"):   # a read of the whole directory, by any name
            n = self.report([(family, "2026-11-28", "pass", 0, "")])
            self.assertEqual(n["read_passed"]["functions"], 0, family)
            self.assertEqual(n["read_history"], [family])
            self.assertEqual(n["read_failed"], {})
            self.assertEqual(n["read_stale"], {})
        # a sub-family's read before reads were keyed: shown, not counted
        n = self.report([("reflection-declared", "2026-12-15", "pass", 0, "")])
        self.assertEqual(n["read_passed"]["functions"], 0)
        self.assertEqual(n["read_stale"]["reflection-declared"]["functions"], 10)
        self.assertIn("read before reads were keyed", n["subfamilies"]["reflection"]["reflection-declared"]["detail"])
        # and a whole-directory row does not take a sub-family read's place, nor the other way round
        n = self.report([("reflection-declared", "2026-12-16", "pass", 0, "now"),
                         ("reflection", "2026-12-17", "fail", 3, "")])
        self.assertEqual(n["read_passed"]["functions"], 10)

    def test_a_failed_read_or_one_of_another_key_does_not_count(self):
        n = self.report([("reflection-declared", "2026-12-16", "fail", 3, "now")])
        self.assertEqual(n["read_passed"]["functions"], 0)
        self.assertEqual(n["read_failed"]["reflection-declared"]["functions"], 10)
        self.assertEqual(n["subfamilies"]["reflection"]["reflection-declared"]["state"], "failed")
        n = self.report([("reflection-declared", "2026-12-16", "pass", 0, "e" * 64)])
        self.assertEqual(n["read_passed"]["functions"], 0)
        self.assertEqual(n["read_stale"]["reflection-declared"]["functions"], 10)
        self.assertEqual(n["subfamilies"]["reflection"]["reflection-declared"]["state"], "changed")

    def test_a_read_lapses_when_its_family_s_text_changes_and_no_other_s(self):
        rows = [("reflection-declared", "2026-12-16", "pass", 0, "now"),
                ("reflection-open", "2026-12-16", "pass", 0, "now")]
        # a comment directly above a declared function's definition is its own text
        n = self.report(rows, lambda s: s.replace("bool CGood::refl_Equals",
                                                  "// equal by value\nbool CGood::refl_Equals", 1))
        subs = n["subfamilies"]["reflection"]
        self.assertEqual((subs["reflection-declared"]["state"], subs["reflection-open"]["state"]), ("changed", "passed"))
        # a blank line elsewhere in the file is no function's own text
        n = self.report(rows, lambda s: s.replace("\n\n", "\n\n\n", 1))
        subs = n["subfamilies"]["reflection"]
        self.assertEqual((subs["reflection-declared"]["state"], subs["reflection-open"]["state"]), ("passed", "passed"))

    def test_the_table_has_a_row_per_sub_family_with_its_read(self):
        n = self.report([("reflection-declared", "2026-12-16", "pass", 0, "now"),
                         ("reflection-open", "2026-12-16", "fail", 2, "now"),
                         ("reflection", "2026-11-24", "fail", 12, "")])
        q = {k: {"functions": 0, "bytes": 0} for k in progress.QUALITIES}
        out = io.StringIO()
        with contextlib.redirect_stdout(out):
            progress.print_names(n, q, {"bytes": 800, "functions": 100})
        text = out.getvalue()
        self.assertIn("sub-family `reflection-declared` (class declared to its source, no function registration, no "
                      "placeholder in reach but field_0x<offset> members; matching): read and passed (2026-12-16: 0 of 20 failed), counted | 10 | "
                      "0.00 MB | 10.00% |", text)
        self.assertIn("sub-family `reflection-open`", text)
        self.assertIn("read and failed (2026-12-16: 2 of 20 failed), not counted until its text or membership changes "
                      "and a new read passes | 7 |", text)
        self.assertIn("matching): not read, not counted | 3 |", text)
        self.assertNotIn("Generated `src/reflection/`, clean, not yet read", text)
        self.assertIn("are history (`reflection`)", text)

    def test_the_sub_families_are_split_by_the_rule(self):
        self.assertEqual(set(progress.SPLIT), {rf.DIR})
        self.assertEqual(set(progress.subfamilies()), set(rf.SUBFAMILIES))


class Keys(unittest.TestCase):
    """family_keys and text_hash: what a read's key is made of."""

    def test_own_text_with_its_comments(self):
        with tempfile.TemporaryDirectory() as d:
            src = tree(Path(d))
            headers = rf.Headers(Path(d))
            h = lambda raw, n="CGood::refl_Equals": rf.text_hash(raw, n, src, headers)  # noqa: E731
            base = h(SOURCE)
            self.assertRegex(base, r"^[0-9a-f]{64}$")
            self.assertEqual(h(SOURCE.replace("\n\n", "\n\n\n", 1)), base)
            self.assertNotEqual(h(SOURCE.replace("bool CGood::refl_Equals", "// x\nbool CGood::refl_Equals", 1)),
                                base)
            self.assertNotEqual(h(SOURCE, "CGood::refl_Hash"), base)
            # a function whose class macro is not found: its whole file
            self.assertEqual(h(SOURCE, "CMissing::refl_Equals"), h(SOURCE, "CMissing::refl_Hash"))

    def test_the_headers_in_reach_comments_included(self):
        # the review of #1276: a false comment, or a member renamed or retyped to another real-looking name, in the
        # class's block or a base's moves no function to another sub-family; it must still change the key
        with tempfile.TemporaryDirectory() as d:
            root = Path(d)
            src = tree(root)

            def h(name: str = "CGood::refl_Equals") -> str:
                return rf.text_hash(SOURCE, name, src, rf.Headers(root))

            def edited(rel: str, old: str, new: str, name: str = "CGood::refl_Equals") -> str:
                p = root / rel
                text = p.read_text(encoding="utf-8")
                self.assertIn(old, text)
                p.write_text(text.replace(old, new, 1), encoding="utf-8")
                try:
                    self.assertEqual(rf.classify(SOURCE, name, src, rf.Headers(root))[0], NAMES[name])   # no move
                    return h(name)
                finally:
                    p.write_text(text, encoding="utf-8")
            base = h()
            good, shared = "include/reflected/CGood.h", "include/shared.h"
            changes = {"a note on a member of its class": (good, "    f32 fSpeed;", "    f32 fSpeed;  // a false note"),
                       "a comment directly above its class": (good, "class CGood", "// a false comment\nclass CGood"),
                       "a comment inside its class's block": (good, "public:\n    static bool",
                                                              "public:\n    // x\n    static bool"),
                       "a base's member renamed": (good, "u32 nCount;", "u32 nTotal;"),
                       "a base's member retyped": (good, "u32 nCount;", "s64 nCount;")}
            for what, (rel, old, new) in changes.items():
                self.assertNotEqual(edited(rel, old, new), base, what)
            # out of reach: a member's type (one step further), a declaration the text does not name, the file's
            # own comment above its first include
            self.assertEqual(edited("include/math/CVec.h", "f32 x, y;", "f32 x, y;  // the axes"), base)
            self.assertEqual(edited(shared, "struct ClassDescription {", "// a note\nstruct ClassDescription {"), base)
            self.assertEqual(edited(good, '#include "reflected/CBase.h"', '// a header\n#include "reflected/CBase.h"'),
                             base)
            # what the text names is in reach: a member type it names, a macro it uses (its comment above too)
            copy = h("CGood::refl_Copy")
            self.assertNotEqual(edited("include/math/CVec.h", "f32 x, y;", "f32 x, y;  // the axes",
                                       "CGood::refl_Copy"), copy)
            fields = h("CGood::refl_AddFields")
            self.assertNotEqual(edited(shared, "#define DREAD_REFLECTED_FIELD(",
                                       "// a note\n#define DREAD_REFLECTED_FIELD(", "CGood::refl_AddFields"), fields)

    def test_classify_s_reach_serves_the_hash_unchanged(self):
        # classes() hands classify's pieces to text_hash for the sub-families reach decides: the same hash as its own
        with tempfile.TemporaryDirectory() as d:
            root = Path(d)
            src = tree(root)
            shared, alone = rf.Headers(root), rf.Headers(root)
            for name in NAMES:
                pieces: list = []
                fam = rf.classify(SOURCE, name, src, shared, first=True, pieces=pieces)[0]
                self.assertEqual(fam, NAMES[name], name)
                got = rf.text_hash(SOURCE, name, src, shared, pieces if fam in rf.REACH_DECIDES else None)
                self.assertEqual(got, rf.text_hash(SOURCE, name, src, alone), name)

    def test_family_keys(self):
        rows = [("src/reflection/a.cpp", 0x20, "B::refl_Hash", "reflection-declared", "2" * 64),
                ("src/reflection/a.cpp", 0x10, "A::refl_Hash", "reflection-declared", "1" * 64),
                ("src/reflection/b.cpp", 0x30, "C::refl_Hash", "reflection-open", "3" * 64)]
        keys = rf.family_keys(rows)
        self.assertEqual(sorted(keys), ["reflection-declared", "reflection-open"])
        self.assertEqual(rf.family_keys(list(reversed(rows))), keys)   # the order rows come in does not matter
        for i, change in ((0, (None, None, None, None, "4" * 64)), (0, (None, None, "B::refl_Equals", None, None)),
                          (0, ("src/reflection/c.cpp", None, None, None, None)), (0, (None, 0x21, None, None, None))):
            changed = list(rows)
            changed[i] = tuple(c if n is None else n for c, n in zip(rows[i], change))
            self.assertNotEqual(rf.family_keys(changed)["reflection-declared"], keys["reflection-declared"], change)
            self.assertEqual(rf.family_keys(changed)["reflection-open"], keys["reflection-open"])


if __name__ == "__main__":
    unittest.main()
