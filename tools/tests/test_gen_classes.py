"""tools/gen_classes.py and the declared-class pass of tools/gen_reflection.py, on made-up tables (no game data)."""

import unittest

from tools.tests import _path  # noqa: F401
from tools.tests._whole_tree import whole_tree
import gen_classes as gc
import gen_reflection as gr

TYPES = {
    "base::core::CRoot": {"type": "base::core::CRoot", "kind": "class", "parent": "", "size": "0x10"},
    "CMid": {"type": "CMid", "kind": "class", "parent": "base::core::CRoot", "size": "0x20"},
    "CLeaf": {"type": "CLeaf", "kind": "class", "parent": "CMid", "size": "0x28"},
}
FIELDS = {
    "CMid": [(0x10, "sName", "base::global::CStrId"), (0x18, "fTime", "float")],
    "CLeaf": [(0x1c, "bOn", "bool"), (0x20, "iCount", "int")],
}

BLOCK = """// CLeaf
namespace CLeaf {
void refl_AddAttributes(CClass*) {}
void refl_AddFields(CClass* cls) {
    DREAD_REFLECTED_FIELD(bool, "bOn", 0x1c, (DefaultValue, false));
    DREAD_REFLECTED_FIELD(s32, "iCount", 0x20, (DefaultValue, 0));
}
s32 refl_Hash() { return -1; }
const base::reflection::CType& refl_TypeOf(const void* obj) { return ClassOf(obj); }
void refl_Construct(void* obj);
void refl_Destroy(void* obj) { Destroy(obj); }
struct refl_Description : ClassDescription {
    static constexpr u64 size = 0x28;
    static constexpr auto hash = &refl_Hash;
};
}  // namespace CLeaf
DREAD_REFLECTED_CLASS(CLeaf, CMid);
"""


class ClassLines(unittest.TestCase):
    def test_tail_padding_reuse(self):
        # CMid is 0x20 bytes, but CLeaf's first member is at 0x1c: CMid's data ends there.
        self.assertEqual(gc.data_size("CMid", TYPES, FIELDS), 0x1C)
        lines, includes = gc.class_lines("CMid", TYPES, FIELDS)
        self.assertIn("class CMid : public base::core::CRoot {", lines)
        self.assertIn("    base::global::CStrId sName;  // 0x10", lines)
        self.assertIn("    f32 fTime;  // 0x18", lines)
        self.assertNotIn("pad_0x1c", " ".join(lines))
        self.assertIn('static_assert(sizeof(CMid) == 0x20, "CMid size");', lines)
        self.assertIn('static_assert(offsetof(CMid, fTime) == 0x18, "CMid::fTime");', lines)
        self.assertEqual(lines[-1], "#pragma GCC diagnostic pop")
        self.assertEqual(includes, {"base/global/CStrId.h"})

    def test_root_has_virtual_table_and_namespace(self):
        lines, _ = gc.class_lines("base::core::CRoot", TYPES, FIELDS)
        self.assertEqual(lines[0], "namespace base::core {")
        self.assertNotIn("#pragma GCC diagnostic push", lines)  # no offsetof, no pragma
        self.assertIn("    virtual ~CRoot();", lines)
        self.assertIn("    u8 pad_0x8[0x8];", lines)

    def test_gap_and_unknown_type(self):
        lines, _ = gc.class_lines("CLeaf", TYPES, FIELDS)
        self.assertIn("    bool bOn;  // 0x1c", lines)
        # alignment padding (bool to int) and a leaf's tail padding are the compiler's, not members
        self.assertNotIn("pad_0x1d", " ".join(lines))
        self.assertNotIn("pad_0x24", " ".join(lines))
        gap = {**FIELDS, "CLeaf": [(0x1c, "bOn", "bool"), (0x24, "iCount", "int")]}
        self.assertIn("    u8 pad_0x1d[0x7];", gc.class_lines("CLeaf", TYPES, gap)[0])
        bad = {**FIELDS, "CLeaf": [(0x1c, "tList", "base::global::CRntVector<int>")]}
        with self.assertRaises(gc.LayoutError):
            gc.class_lines("CLeaf", TYPES, bad)

    def test_base_gap_that_alignment_explains(self):
        # CBase's bool ends at 0x11; CKid's float starts at 0x14, where its alignment puts it after 0x11 anyway.
        types = {
            "CBase": {"type": "CBase", "kind": "class", "parent": "", "size": "0x18"},
            "CKid": {"type": "CKid", "kind": "class", "parent": "CBase", "size": "0x18"},
            "CEmpty": {"type": "CEmpty", "kind": "class", "parent": "CBase", "size": "0x18"},
        }
        fields = {"CBase": [(0x10, "bNegate", "bool")], "CKid": [(0x14, "fMax", "float")]}
        self.assertNotIn("pad_0x11", " ".join(gc.class_lines("CBase", types, fields)[0]))
        # A bool at 0x14 would go to 0x11 without the padding: it stays.
        bool_kid = {**fields, "CKid": [(0x14, "bOn", "bool")]}
        self.assertIn("    u8 pad_0x11[0x3];", gc.class_lines("CBase", types, bool_kid)[0])
        # A class with no members passes the question on to its own derived classes.
        deeper = {**types, "CGrand": {"type": "CGrand", "kind": "class", "parent": "CEmpty", "size": "0x18"}}
        self.assertNotIn("pad_0x11", " ".join(gc.class_lines(
            "CBase", deeper, {**fields, "CGrand": [(0x14, "fMin", "float")]})[0]))
        self.assertIn("    u8 pad_0x11[0x3];", gc.class_lines(
            "CBase", deeper, {**fields, "CGrand": [(0x14, "bOn", "bool")]})[0])
        # A class with no members that is larger than its base declares its own padding at the base's size,
        # aligned so that it does not start at 0x11: the base needs none. (The base's size for a derived class is
        # 0x14 here, where CKid starts inside its reflected 0x18.)
        larger = {**types, "CEmpty": {**types["CEmpty"], "size": "0x20"}}
        self.assertNotIn("pad_0x11", " ".join(gc.class_lines("CBase", larger, fields)[0]))
        self.assertIn("    alignas(4) u8 pad_0x14[0xc];", gc.class_lines("CEmpty", larger, fields)[0])
        # So does a class whose first member starts past where its alignment puts it (a leading array).
        later = {**fields, "CKid": [(0x1c, "fMax", "float")]}
        self.assertNotIn("pad_0x11", " ".join(gc.class_lines("CBase", types, later)[0]))
        self.assertIn("    alignas(8) u8 pad_0x18[0x4];", gc.class_lines("CKid", {**types, "CKid": {
            **types["CKid"], "size": "0x20"}}, later)[0])
        # A class whose first member's type is not spelled has no declaration: it does not hold the padding.
        unspelled = {**fields, "CKid": [(0x18, "tList", "base::global::CRntVector<int>")]}
        self.assertNotIn("pad_0x11", " ".join(gc.class_lines("CBase", types, unspelled)[0]))

    def test_include_path(self):
        self.assertEqual(gc.include_of("base::core::CRoot"), "reflected/base/core/CRoot.h")

    def test_key_function_and_reflection_members(self):
        # every class but a root declares its destructor out of line: the key function
        self.assertIn("    ~CMid() override;", gc.class_lines("CMid", TYPES, FIELDS)[0])
        self.assertNotIn("    ~CRoot() override;", gc.class_lines("base::core::CRoot", TYPES, FIELDS)[0])
        lines = gc.class_lines("CMid", TYPES, FIELDS, refl={"CMid": {"refl_GetClass", "refl_Hash"}})[0]
        self.assertIn("    static s32 refl_Hash();", lines)
        self.assertNotIn("    static void refl_Construct(void* obj);", lines)
        self.assertIn("    struct refl_Description;", lines)
        self.assertIn("    static void refl_Construct(void* obj);", gc.class_lines("CMid", TYPES, FIELDS)[0])

    def test_size_must_be_the_reflected_one(self):
        # a base whose subclass starts inside it, with nothing to pad it out to its reflected size
        types = {**TYPES, "CMid": {**TYPES["CMid"], "size": "0x28"}}
        with self.assertRaises(gc.LayoutError):
            gc.class_lines("CMid", types, {**FIELDS, "CLeaf": [(0x18, "bOn", "bool")]})


def member(cls, offset, typ, name, init="", note=""):
    return {"class": cls, "offset": offset, "type": typ, "name": name, "init": init, "source": "fn_7100000000",
            "note": note}


def method(cls, kind, declaration="", address="", definition=""):
    return {"class": cls, "kind": kind, "declaration": declaration, "address": address, "definition": definition,
            "source": "fn_7100000000"}


class ExtraTables(unittest.TestCase):
    def test_extra_members_fill_the_gap(self):
        extra = gc.Extra(members={"CLeaf": [member("CLeaf", "0x24", "f32", "field_0x24", note="a time")]})
        lines, _ = gc.class_lines("CLeaf", TYPES, FIELDS, extra)
        self.assertIn("    f32 field_0x24;  // 0x24: a time", lines)
        self.assertIn('static_assert(offsetof(CLeaf, field_0x24) == 0x24, "CLeaf::field_0x24");', lines)
        # a subclass's first extra member ends its base's data
        extra = gc.Extra(members={"CLeaf": [member("CLeaf", "0x18", "u32", "field_0x18")]})
        mid = {**FIELDS, "CMid": [(0x10, "sName", "base::global::CStrId")]}
        self.assertEqual(gc.data_size("CMid", TYPES, mid, extra), 0x18)

    def test_a_documented_unknown_has_its_note_above(self):
        note = "Documented unknown: nothing reads it"
        extra = gc.Extra(members={"CLeaf": [member("CLeaf", "0x24", "f32", "field_0x24", note=note)]})
        lines, _ = gc.class_lines("CLeaf", TYPES, FIELDS, extra)
        at = lines.index("    f32 field_0x24;  // 0x24")
        self.assertEqual(lines[at - 1], f"    // {note}")
        self.assertNotIn("field_0x24", " ".join(line for line in lines if line.startswith("static_assert")))

    def test_an_unknown_pointee_has_its_note_above(self):
        """A "Pointee's class not known yet" note goes directly above the member, where a `pointee` row of
        data/documented_unknowns.csv is checked against it; an erasure by design keeps its note after it."""
        types = {**TYPES, "CLeaf": {**TYPES["CLeaf"], "size": "0x38"}}
        note = "Pointee's class not known yet: the thing it was given"
        erased = "Untyped by design: a callback's context"
        extra = gc.Extra(members={"CLeaf": [member("CLeaf", "0x28", "void*", "thing", note=note),
                                            member("CLeaf", "0x30", "void*", "context", note=erased)]})
        lines, _ = gc.class_lines("CLeaf", types, FIELDS, extra)
        at = lines.index("    void* thing;  // 0x28")
        self.assertEqual(lines[at - 1], f"    // {note}")
        self.assertIn(f"    void* context;  // 0x30: {erased}", lines)
        self.assertIn('static_assert(offsetof(CLeaf, thing) == 0x28, "CLeaf::thing");', lines)

    def test_a_root_keeps_a_class_pointer(self):
        root = "base::core::CRoot"
        extra = gc.Extra(members={root: [member(root, "0x8", "const base::reflection::CClass*", "cls")]})
        lines, _ = gc.class_lines(root, TYPES, FIELDS, extra)
        self.assertIn("    const base::reflection::CClass* cls;  // 0x8", lines)
        self.assertFalse([line for line in lines if "pad_0x" in line])

    def test_a_derived_class_declares_its_own_dynamic_class(self):
        """A class data/functions/ names a refl_GetDynamicClass for overrides the root's; one without doesn't."""
        override = "    const base::reflection::CClass* refl_GetDynamicClass() const override;"
        lines, _ = gc.class_lines("CLeaf", TYPES, FIELDS, refl={"CLeaf": {"refl_GetClass", "refl_GetDynamicClass"}})
        self.assertIn(override, lines)
        lines, _ = gc.class_lines("CLeaf", TYPES, FIELDS, refl={"CLeaf": {"refl_GetClass"}})
        self.assertNotIn(override, lines)
        root, _ = gc.class_lines("base::core::CRoot", TYPES, FIELDS,
                                 refl={"base::core::CRoot": {"refl_GetDynamicClass"}})
        self.assertNotIn(override, root)
        self.assertIn("    virtual const base::reflection::CClass* refl_GetDynamicClass() const;", root)

    def test_a_pointer_to_a_forward_declared_type(self):
        root = "base::core::CRoot"
        extra = gc.Extra(members={root: [member(root, "0x8", "WeakHandle*", "weak_handle")]})
        lines, _ = gc.class_lines(root, TYPES, FIELDS, extra)
        self.assertIn("    WeakHandle* weak_handle;  // 0x8", lines)
        text = gc.header(root, TYPES, FIELDS, extra)
        self.assertIn("\nstruct WeakHandle;\n", text)
        self.assertNotIn('#include "struct', text)
        self.assertLess(text.index("struct WeakHandle;"), text.index("namespace base::core"))

    def test_a_pointer_to_a_type_in_a_namespace(self):
        root = "base::core::CRoot"
        spelling = "animtree::CAnimTreeElementDef*"
        extra = gc.Extra(members={root: [member(root, "0x8", spelling, "def")]})
        lines, _ = gc.class_lines(root, TYPES, FIELDS, extra)
        self.assertIn(f"    {spelling} def;  // 0x8", lines)
        text = gc.header(root, TYPES, FIELDS, extra)
        declaration = "namespace animtree { class CAnimTreeElementDef; }"
        self.assertIn(f"\n{declaration}\n", text)
        self.assertLess(text.index(declaration), text.index("namespace base::core {"))

    def test_opening_comment_names_pad_arrays_only_when_the_class_has_one(self):
        mention = "the pad_ arrays are members nothing describes yet"
        padded = {"CLeaf": [(0x1c, "bOn", "bool")]}  # 0x1d..0x28 is a gap
        self.assertTrue(gc.has_padding(gc.class_lines("CLeaf", TYPES, padded)[0]))
        self.assertIn(mention, gc.header("CLeaf", TYPES, padded))
        self.assertFalse(gc.has_padding(gc.class_lines("CLeaf", TYPES, FIELDS)[0]))
        text = gc.header("CLeaf", TYPES, FIELDS)
        self.assertNotIn("pad_", text)
        self.assertIn("regenerate rather than edit. The class's members\n// at their offsets.\n", text)
        self.assertTrue(gc.has_padding(["    alignas(4) u8 pad_0x14[0xc];"]))
        self.assertFalse(gc.has_padding(["    u8 pad_0x14[0xc];  // a comment", "    // u8 pad_0x14[0xc];"]))

    def test_opening_comment_names_members_only_when_the_class_has_some(self):
        types = {**TYPES, "CBare": {"type": "CBare", "kind": "class", "parent": "CMid", "size": "0x20"}}
        bare = gc.header("CBare", types, FIELDS)
        self.assertNotIn("at their offsets", bare)
        self.assertIn("// data/class_members.csv and data/class_methods.csv; regenerate rather than edit.\n#", bare)
        self.assertIn("The class's members\n// at their offsets.", gc.header("CLeaf", TYPES, FIELDS))

    def test_descriptor_line_says_its_traits_are_in_the_source(self):
        lines = gc.class_lines("CLeaf", TYPES, FIELDS)[0]
        self.assertNotIn("its descriptor's traits", " ".join(lines))
        self.assertIn("    // The reflection functions it has (src/reflection/) and its descriptor, whose traits are "
                      "defined there.", lines)

    def test_a_namespace_standing_for_an_undeclared_class_says_so(self):
        types = {**TYPES, "CHost::CTunable": {"type": "CHost::CTunable", "kind": "class", "parent": "CMid",
                                              "size": "0x20"},
                 "game::CHost::CInner": {"type": "game::CHost::CInner", "kind": "class", "parent": "CMid",
                                         "size": "0x20"}}
        lines = gc.class_lines("CHost::CTunable", types, FIELDS)[0]
        self.assertEqual(lines[:2], [f"// CHost {gc.CLASS_NAMESPACE_NOTE}", "namespace CHost {"])
        self.assertEqual(gc.class_lines("game::CHost::CInner", types, FIELDS)[0][:2],
                         [f"// CHost {gc.CLASS_NAMESPACE_NOTE}", "namespace game::CHost {"])
        # a namespace's own name (lower case, or GUI) and a declared host (class X::Y, no namespace) have no note
        self.assertEqual(gc.class_lines("base::core::CRoot", TYPES, FIELDS)[0][0], "namespace base::core {")
        self.assertFalse(gc.CLASS_NAME.fullmatch("GUI"))
        # an enum header's namespace, by the same rule
        values = {"behaviortree::SStatus::Enum": [("None", 0)], "base::EMode": [("Off", 0)], "EFree": [("A", 0)]}
        text = gc.enum_header("behaviortree::SStatus::Enum", "u32", values)
        self.assertIn(f"\n// SStatus {gc.CLASS_NAMESPACE_NOTE}\nnamespace behaviortree::SStatus {{\n", text)
        self.assertNotIn(gc.CLASS_NAMESPACE_NOTE, gc.enum_header("base::EMode", "u32", values))
        self.assertNotIn(gc.CLASS_NAMESPACE_NOTE, gc.enum_header("EFree", "u32", values))
        nested = {**TYPES, "CMid::CPart": {"type": "CMid::CPart", "kind": "class", "parent": "CMid", "size": "0x20"}}
        self.assertTrue(gc.class_lines("CMid::CPart", nested, FIELDS)[0][0].startswith("class CMid::CPart"))

    def test_init_row_and_overlaps(self):
        extra = gc.Extra(members={"CLeaf": [member("CLeaf", "0x1c", "bool", "bOn", init="true")]})
        self.assertIn("    bool bOn = true;  // 0x1c", gc.class_lines("CLeaf", TYPES, FIELDS, extra)[0])
        for row in (member("CLeaf", "0x1c", "bool", "field_0x1c"),       # another name at a reflected offset
                    member("CLeaf", "0x1c", "bool", "bOn"),              # a reflected member without init
                    member("CLeaf", "0x22", "u32", "field_0x22"),        # inside iCount
                    member("CLeaf", "0x24", "UnkType", "field_0x24")):   # a type it cannot spell
            with self.assertRaises(gc.LayoutError, msg=row):
                gc.class_lines("CLeaf", TYPES, FIELDS, gc.Extra(members={"CLeaf": [row]}))

    def test_methods(self):
        extra = gc.Extra(methods={
            "base::core::CRoot": [method("base::core::CRoot", "virtual 3", "virtual void vf_0x18()")],
            "CLeaf": [method("CLeaf", "vtable", address="0x7101000010"),
                      method("CLeaf", "ctor", "CLeaf()", definition="default"),
                      method("CLeaf", "plain", "void Reset()"),
                      method("CLeaf", "virtual 4", "virtual void vf_0x20()")]})
        root, _ = gc.class_lines("base::core::CRoot", TYPES, FIELDS, extra)
        self.assertEqual(root[root.index("    virtual ~CRoot();") + 1], "    virtual void vf_0x18();")
        lines, _ = gc.class_lines("CLeaf", TYPES, FIELDS, extra)
        self.assertIn("class CLeaf : public CMid {  // vtable g_unk_7101000010", lines)
        self.assertIn("    CLeaf();", lines)
        self.assertIn("    void Reset();", lines)
        self.assertIn("inline CLeaf::CLeaf() = default;", lines)
        self.assertIn("    virtual void vf_0x20();", lines)
        ctor = gc.Extra(methods={"CLeaf": [method("CLeaf", "ctor", "CLeaf()", address="0x7100005678")]})
        self.assertIn("    CLeaf();  // fn_7100005678", gc.class_lines("CLeaf", TYPES, FIELDS, ctor)[0])
        for rows in ([method("CLeaf", "virtual 4", "virtual void vf_0x20()")],  # slot 3 is the next free one
                     [method("CLeaf", "ctor", "CMid()")],
                     [method("CLeaf", "plain", "void f()", definition="default")],
                     [method("CLeaf", "plain", "void f()", address="0x7100001234")],  # no asm label
                     [method("CLeaf", "static", "static void f()", address="0x7100001234")],
                     [method("CLeaf", "vtable", address="0x7101000010"),
                      method("CLeaf", "vtable", address="0x7101000020")],
                     [method("CLeaf", "friend", "void f()")]):
            with self.assertRaises(gc.LayoutError, msg=rows):
                gc.class_lines("CLeaf", TYPES, FIELDS, gc.Extra(methods={"CLeaf": rows}))


class TableErrors(unittest.TestCase):
    def assertTableError(self, members=(), methods=(), where=""):
        with self.assertRaises(gc.LayoutError) as e:
            gc.extra_from_rows(list(members), list(methods))
        self.assertIn(where, str(e.exception))

    def test_malformed_rows(self):
        self.assertTableError([member("CLeaf", "24", "f32", "field_0x24")], where="data/class_members.csv:2: offset")
        self.assertTableError([member("CLeaf", "0xzz", "f32", "field_0x24")], where="data/class_members.csv:2")
        short = member("CLeaf", "0x24", "f32", "field_0x24")
        short["note"] = None  # what csv.DictReader gives a short row
        self.assertTableError([member("CLeaf", "0x20", "f32", "field_0x20"), short],
                              where="data/class_members.csv:3: missing note")
        surplus = {**member("CLeaf", "0x24", "f32", "field_0x24"), None: ["surplus"]}
        self.assertTableError([surplus], where="data/class_members.csv:2: extra")
        self.assertTableError(methods=[method("CLeaf", "ctor", "CLeaf()", address="7100001234")],
                              where="data/class_methods.csv:2: address")
        no_kind = method("CLeaf", "ctor", "CLeaf()")
        del no_kind["kind"]
        self.assertTableError(methods=[no_kind], where="data/class_methods.csv:2: missing kind")

    def test_duplicates(self):
        self.assertTableError([member("CLeaf", "0x1c", "bool", "bOn", init="true"),
                               member("CLeaf", "0x1c", "bool", "bOn", init="false")],
                              where="data/class_members.csv:3: CLeaf at 0x1c already has a row "
                                    "(data/class_members.csv:2)")
        self.assertTableError(methods=[method("CLeaf", "vtable", address="0x7101000010"),
                                       method("CLeaf", "vtable", address="0x7101000020")],
                              where="data/class_methods.csv:3: CLeaf already has a vtable row")
        ok = gc.extra_from_rows([member("CLeaf", "0x1c", "bool", "bOn", init="true")],
                                [method("CLeaf", "vtable", address="0x7101000010")])
        self.assertIn("    bool bOn = true;  // 0x1c", gc.class_lines("CLeaf", TYPES, FIELDS, ok)[0])


def spelling(name="Foo*", size="0x8", align="0x8", declaration="class Foo;", note="a note"):
    return {"spelling": name, "size": size, "align": align, "declaration": declaration, "note": note}


class MemberTypeSpellings(unittest.TestCase):
    def assertSpellingError(self, rows, where):
        with self.assertRaises(gc.LayoutError) as e:
            gc.spellings_from_rows(rows)
        self.assertIn(where, str(e.exception))

    def test_good_rows(self):
        out = gc.spellings_from_rows([spelling(), spelling("Bar", "0x28", "0x8", "game/Bar.h"),
                                      spelling("void*", "0x8", "0x1", "")])
        self.assertEqual(list(out), ["Foo*", "Bar", "void*"])
        self.assertEqual(out["Foo*"], ("Foo*", 8, 8, "class Foo;"))
        self.assertEqual(out["Bar"], ("Bar", 0x28, 8, "game/Bar.h"))
        self.assertEqual(out["void*"], ("void*", 8, 1, None))

    def test_file_is_loaded(self):
        for typ in ("CActor*", "behaviortree::CBehaviorTree*", "base::global::CRntVector<ComponentFunction>"):
            self.assertIn(typ, gc.SPELLINGS)
            self.assertEqual(gc.member_type(typ)[1:3], (8, 8) if typ.endswith("*") else (0x28, 8))
        self.assertEqual(gc.SPELLINGS["WeakHandle*"][3], "struct WeakHandle;")
        self.assertIsNone(gc.SPELLINGS["void*"][3])
        self.assertEqual(gc.SPELLINGS["u16"], ("u16", 2, 2, None))  # a built-in one stays in code
        self.assertEqual(gc.SPELLINGS["base::math::CVector3D"][1], 0xC)

    def test_bad_rows(self):
        where = "data/class_member_types.csv:3"
        self.assertSpellingError([spelling(), spelling("")], f"{where}: no spelling")
        self.assertSpellingError([spelling(), spelling(size="8")], f"{where}: Foo*: size '8' is not lowercase hex")
        self.assertSpellingError([spelling(), spelling(size="0x0")], f"{where}: Foo*: size must be positive")
        self.assertSpellingError([spelling(), spelling(align="0x0")], f"{where}: Foo*: align 0x0 is not a power")
        self.assertSpellingError([spelling(), spelling(align="0x6")], f"{where}: Foo*: align 0x6 is not a power")
        self.assertSpellingError([spelling(), spelling("Foo*")], f"{where}: Foo* already has a row "
                                                              "(data/class_member_types.csv:2)")
        self.assertSpellingError([spelling(), spelling("f32")], f"{where}: f32 is a built-in spelling")
        self.assertSpellingError([spelling(), spelling("u8")], f"{where}: u8 is a built-in spelling")
        short = spelling()
        short["note"] = None  # what csv.DictReader gives a short row
        self.assertSpellingError([spelling(), short], f"{where}: missing note")
        self.assertSpellingError([spelling(), {**spelling(), None: ["surplus"]}], f"{where}: extra")


@whole_tree   # (gen_classes.py --check over the repository's reflected headers)
class TrackedFilesOnly(unittest.TestCase):
    def test_check_runs_without_capstone(self):
        # CI's policy job runs `gen_classes.py --check` with no capstone and no game data.
        import subprocess
        import sys
        from pathlib import Path
        root = Path(gc.__file__).resolve().parent.parent
        code = ("import sys, runpy; sys.modules['capstone'] = None; sys.argv = ['gen_classes.py', '--check']; "
                "runpy.run_path('tools/gen_classes.py', run_name='__main__')")
        run = subprocess.run([sys.executable, "-c", code], cwd=root, capture_output=True, text=True)
        self.assertNotIn("capstone", run.stderr)
        self.assertNotIn("Traceback", run.stderr)


class Selection(unittest.TestCase):
    def test_rule_and_scope(self):
        body = BLOCK.split("namespace CLeaf {\n", 1)[1].split("}  // namespace")[0]
        refl = ({"base::core::CRoot", "CMid"}, {"CLeaf": body})
        types = {**TYPES, "CLeaf::CInner": {"type": "CLeaf::CInner", "kind": "class", "parent": "", "size": "0x8"}}
        classes, errors = gc.selected(types, FIELDS, gc.NO_EXTRA, None, refl)
        self.assertEqual(classes, ["CLeaf", "CMid", "base::core::CRoot"])  # not the nested class: no source of it
        classes, errors = gc.selected(types, FIELDS, gc.NO_EXTRA, {"CMid", "CLeaf::CInner"}, refl)
        self.assertEqual(classes, ["CMid"])
        self.assertEqual(len(errors), 1)
        self.assertIn("CLeaf::CInner: its reflection source does not convert", errors[0])
        self.assertEqual(gc.declared(types, ["CLeaf"]), ["base::core::CRoot", "CMid", "CLeaf"])

    def test_units_that_open_a_declared_class_namespace(self):
        body = BLOCK.split("namespace CLeaf {\n", 1)[1].split("}  // namespace")[0]
        # CMid is in the declared form in its unit, but the unit also keeps a statics line in CMid's namespace
        units = [gc.Unit("CMid.cpp", {"CMid"}, {}, {"CMid"}),
                 gc.Unit("CLeaf.cpp", set(), {"CLeaf": "CMid"}, set())]
        refl = ({"base::core::CRoot", "CMid"}, {"CLeaf": body}, set(), units)
        self.assertEqual(gc.clashes({"base::core::CRoot", "CMid", "CLeaf"}, TYPES, units), {"CMid": "CMid.cpp"})
        why = {}
        classes, _ = gc.selected(TYPES, FIELDS, gc.NO_EXTRA, None, refl, why)
        self.assertEqual(classes, ["base::core::CRoot"])  # CMid and so CLeaf are left out
        self.assertIn("opens a namespace", why["CLeaf"])
        # a namespace-form subclass of a declared class takes the parent's getter from the class
        # (DREAD_REFLECTED_CLASS_WITH_DECLARED_PARENT): it opens no namespace of the parent's name
        units = [gc.Unit("CMid.cpp", set(), {"CMid": "base::core::CRoot", "CLeaf": "CMid"}, set())]
        self.assertEqual(gc.clashes({"base::core::CRoot", "CMid"}, TYPES, units), {})
        self.assertEqual(gc.clashes({"base::core::CRoot", "CMid", "CLeaf"}, TYPES, units), {})
        # a namespace-form class nested in the declared parent's name still opens the parent's namespace
        units = [gc.Unit("CMid.cpp", {"CMid"}, {"CMid::CInner": "CMid"}, set())]
        self.assertEqual(gc.clashes({"base::core::CRoot", "CMid"}, TYPES, units), {"CMid": "CMid.cpp"})
        # a type src/reflection/ names inside a class keeps the class out
        refl = ({"base::core::CRoot", "CMid"}, {"CLeaf": body}, {"CLeaf"}, [])
        self.assertEqual(gc.selected(TYPES, FIELDS, gc.NO_EXTRA, None, refl)[0], ["CMid", "base::core::CRoot"])

    def test_a_root_needs_its_virtual_table_shown(self):
        body = BLOCK.split("namespace CLeaf {\n", 1)[1].split("}  // namespace")[0]
        everyone = ["CLeaf", "CMid", "base::core::CRoot"]
        # CLeaf's block shows the getter in slot 0 and the destructor after it: the whole tree is declared
        refl = ({"base::core::CRoot", "CMid"}, {"CLeaf": body}, set(), [])
        self.assertEqual(gc.selected(TYPES, FIELDS, gc.NO_EXTRA, None, refl, destroys={"CLeaf"})[0], everyone)
        # declared-form lines show the same
        unit = gc.Unit("CMid.cpp", {"CMid"}, {}, set(), {"CMid": gc.slot_forms(
            "const base::reflection::CType& CMid::refl_TypeOf(const void* obj) "
            "{ return *static_cast<const CMid*>(obj)->refl_GetDynamicClass(); }")})
        self.assertEqual(unit.slots, {"CMid": {"getter"}})
        refl = ({"base::core::CRoot", "CMid", "CLeaf"}, {}, set(), [unit])
        self.assertEqual(gc.selected(TYPES, FIELDS, gc.NO_EXTRA, None, refl, destroys=set())[0], everyone)
        # a refl_Destroy the sources do not show (a lifted one, say) leaves the destructor's slot unproven
        why = {}
        self.assertEqual(gc.selected(TYPES, FIELDS, gc.NO_EXTRA, None, refl, why, destroys={"CLeaf"})[0], [])
        self.assertIn("virtual table", why["CLeaf"])
        # no getter shown, or the destructor first: left out
        refl = ({"base::core::CRoot", "CMid", "CLeaf"}, {}, set(), [])
        self.assertEqual(gc.selected(TYPES, FIELDS, gc.NO_EXTRA, None, refl, destroys=set())[0], [])
        first = body.replace("ClassOf(obj)", "ClassOfDestructorFirst(obj)")
        refl = ({"base::core::CRoot", "CMid"}, {"CLeaf": first}, set(), [])
        self.assertEqual(gc.selected(TYPES, FIELDS, gc.NO_EXTRA, None, refl, destroys=set())[0], [])

    def test_getters_of_declared_classes_are_left_out(self):
        import gen_class_getters
        text = gen_class_getters.render([(0x7100000010, "CMid"), (0x7100000020, "COther")], {"CMid"})
        self.assertNotIn("CMid", text)
        self.assertIn("fn_7100000020();  // COther::refl_GetClass", text)


class DeclaredClassPass(unittest.TestCase):
    INCLUDES = {"CLeaf": "reflected/CLeaf.h", "CMid": "reflected/CMid.h"}
    SIZES = {"CLeaf": 0x28}
    OFFSETS = {("CLeaf", "bOn"): 0x1C, ("CLeaf", "iCount"): 0x20}

    def convert(self, text, offsets=None):
        return gr.with_declared_classes('#include "base/reflection/ReflectedClass.h"\n' + text, self.INCLUDES,
                                        self.SIZES, self.OFFSETS if offsets is None else offsets)

    def test_block_as_members(self):
        out = self.convert(BLOCK)
        self.assertIn('#include "reflected/CLeaf.h"', out)
        self.assertNotIn("namespace CLeaf", out)
        self.assertNotIn("refl_Construct", out)  # its declaration is the class's
        self.assertIn('DREAD_REFLECTED_FIELD(bool, "bOn", offsetof(CLeaf, bOn), (DefaultValue, false));', out)
        self.assertIn("s32 CLeaf::refl_Hash() { return -1; }", out)
        self.assertIn("{ return *static_cast<const CLeaf*>(obj)->refl_GetDynamicClass(); }", out)
        self.assertIn("void CLeaf::refl_Destroy(void* obj) { static_cast<CLeaf*>(obj)->~CLeaf(); }", out)
        self.assertIn("struct CLeaf::refl_Description : ClassDescription {", out)
        self.assertIn("    static constexpr u64 size = sizeof(CLeaf);", out)
        self.assertIn('// CLeaf\n#pragma GCC diagnostic push\n#pragma GCC diagnostic ignored "-Winvalid-offsetof"\n', out)
        self.assertTrue(out.endswith("DREAD_REFLECTED_DECLARED_CLASS(CLeaf, CMid);\n#pragma GCC diagnostic pop\n"))
        self.assertEqual(gr.unconverted_classes([out], self.INCLUDES), ["CMid"])

    def test_a_deprecated_field_keeps_its_line(self):
        # a (DeprecatedVar, true) field registers the offset 0xffffffff and has no member: its line stays as it is
        line = '    DREAD_REFLECTED_FIELD(f32, "fOld", 0xffffffff, (DeprecatedVar, true), (EditorVisible, false));'
        text = BLOCK.replace('(DefaultValue, 0));\n', '(DefaultValue, 0));\n' + line + "\n")
        out = self.convert(text)
        self.assertNotIn("namespace CLeaf", out)
        self.assertIn(line + "\n", out)
        self.assertIn('DREAD_REFLECTED_FIELD(s32, "iCount", offsetof(CLeaf, iCount), (DefaultValue, 0));', out)
        # any other offset still has to be the member's
        self.assertIn("namespace CLeaf", self.convert(text.replace("0xffffffff", "0x24")))

    def test_kept_when_an_offset_disagrees_or_the_parent_is_not_declared(self):
        text = '#include "base/reflection/ReflectedClass.h"\n' + BLOCK
        self.assertEqual(gr.with_declared_classes(text, {"CLeaf": "reflected/CLeaf.h"}, self.SIZES, self.OFFSETS),
                         text)
        wrong = {("CLeaf", "bOn"): 0x1D, ("CLeaf", "iCount"): 0x20}
        self.assertEqual(self.convert(BLOCK, wrong), text)  # the unit does not include its parent's class

    def test_namespace_form_under_a_declared_parent_the_unit_includes(self):
        wrong = {("CLeaf", "bOn"): 0x1D, ("CLeaf", "iCount"): 0x20}
        plain = '#include "base/reflection/ReflectedClass.h"\n' + BLOCK
        # the parent's header is included: the parent's getter is the class's
        text = '#include "reflected/CMid.h"\n' + BLOCK
        out = self.convert(text, wrong)
        self.assertNotIn("reflected/CLeaf.h", out)
        self.assertIn("namespace CLeaf {\n", out)
        self.assertTrue(out.endswith("}  // namespace CLeaf\nDREAD_REFLECTED_CLASS_WITH_DECLARED_PARENT(CLeaf, CMid);\n"))
        self.assertEqual(out.replace("_WITH_DECLARED_PARENT", "").replace('#include "reflected/CMid.h"\n', ""), plain)
        # the pass is stable, and tools/gen_classes.py reads the block as it did
        self.assertEqual(gr.with_declared_classes(out, self.INCLUDES, self.SIZES, wrong), out)
        m = gc.CLASS_BLOCK.search(out)
        self.assertEqual((m.group(1), m.group(4)), ("CLeaf", "CMid"))
        # so is a class derived from the parent (another class of the unit, in the declared form)
        includes = {**self.INCLUDES, "CSide": "reflected/CSide.h"}
        text = '#include "base/reflection/ReflectedClass.h"\n#include "reflected/CSide.h"\n' + BLOCK
        out = gr.with_declared_classes(text, includes, self.SIZES, wrong, {"CSide": ["CSide", "CMid"]})
        self.assertTrue(out.endswith("DREAD_REFLECTED_CLASS_WITH_DECLARED_PARENT(CLeaf, CMid);\n"))
        self.assertEqual(gr.with_declared_classes(text, includes, self.SIZES, wrong, {"CSide": ["CSide"]}), text)

    def test_parent_header_as_the_unit_is_first_written(self):
        headers = {"CMid": "reflected/CMid.h", "base::core::CRoot": "reflected/base/core/CRoot.h"}
        bases = {"CMid": ["CMid", "base::core::CRoot"], "base::core::CRoot": ["base::core::CRoot"]}
        body = ["extern CMid g_unk_7100000020;", "namespace CLeaf {", "}  // namespace CLeaf",
                "DREAD_REFLECTED_CLASS(CLeaf, CMid);"]
        # a declared parent of another unit that the class's lines name as a type: its header, for
        # DREAD_REFLECTED_CLASS_WITH_DECLARED_PARENT
        self.assertEqual(gr.declared_parent_header("CMid", {"CLeaf"}, body, headers, bases), "reflected/CMid.h")
        # named by the getter's macro alone, or as a scope: the class is not visible, the namespace form stands
        self.assertIsNone(gr.declared_parent_header("CMid", {"CLeaf"}, body[1:], headers, bases))
        self.assertIsNone(gr.declared_parent_header(
            "CMid", {"CLeaf"}, ["x = CMid::refl_GetClass();", "y = base::CMid();", *body[1:]], headers, bases))
        # the parent, or a base of it, is a class of this unit (a namespace until the final pass): not yet
        self.assertIsNone(gr.declared_parent_header("CMid", {"CMid", "CLeaf"}, body, headers, bases))
        self.assertIsNone(gr.declared_parent_header("CMid", {"base::core::CRoot", "CLeaf"}, body, headers, bases))
        # a parent that is not declared
        self.assertIsNone(gr.declared_parent_header("COther", {"CLeaf"}, body, headers, bases))

    def test_unused_usings_of_the_namespace_form(self):
        text = ("using base::reflection::ClassOf;\nusing base::reflection::Destroy;\nusing base::reflection::CClass;\n"
                + self.convert(BLOCK))
        out = gr.without_unused_declared_usings(text)
        self.assertNotIn("using base::reflection::ClassOf;", out)
        self.assertNotIn("using base::reflection::Destroy;", out)
        self.assertIn("using base::reflection::CClass;", out)
        namespace_form = "using base::reflection::ClassOf;\n" + BLOCK
        self.assertEqual(gr.without_unused_declared_usings(namespace_form), namespace_form)

    def test_kept_for_destructor_first_tables(self):
        text = BLOCK.replace("ClassOf(obj)", "ClassOfDestructorFirst(obj)")
        self.assertIn("namespace CLeaf {", self.convert(text))


class NestedEnums(unittest.TestCase):
    """An enum nested in a reflected class (src/reflection_types/ describes it) is declared in the class's body."""
    ENUMS = {"CLeaf::EMode": "u32", "CLeaf::EKind": "s32", "COther::EMode": "u32"}

    def setUp(self):
        self._saved = list(gc._ENUMS)
        gc._ENUMS[:] = [self.ENUMS]

    def tearDown(self):
        gc._ENUMS[:] = self._saved

    def test_enum_description_and_underlying_type(self):
        text = ("struct base::reflection::EnumTypeDescription<CLeaf::EMode> : base::reflection::ValueOpsDescription"
                "<CLeaf::EMode> {\n    static const CType* underlying() { return fn_7100005178(); }\n")
        m = gc.ENUM_DESCRIPTION.search(text)
        self.assertEqual(m.groups(), ("CLeaf::EMode", "7100005178"))
        self.assertEqual(gc.UNDERLYING_GETTER.fullmatch("base::reflection::refl_GetType<unsigned int>").group(1),
                         "unsigned int")

    def test_declared_in_the_class(self):
        fields = {**FIELDS, "CLeaf": [(0x1c, "bOn", "bool"), (0x20, "eKind", "CLeaf::EKind")]}
        enums = gc.nested_enums("CLeaf", {"CLeaf": {"EMode"}}, fields)
        self.assertEqual(enums, {"EKind": "s32", "EMode": "u32"})
        # every reflected enum of its scope, whether or not a source or a field names it; a class is not an enum
        self.assertEqual(gc.nested_enums("CLeaf", {"CLeaf": {"CInner"}}, FIELDS), {"EKind": "s32", "EMode": "u32"})
        self.assertEqual(gc.nested_enums("CNone", {}, FIELDS), {})
        lines, _ = gc.class_lines("CLeaf", TYPES, fields, enums=enums)
        self.assertEqual(lines[1:5], ["public:", lines[2], lines[3], "    enum class EKind : s32;"])
        self.assertIn("    enum class EMode : u32;", lines)
        self.assertIn("    EKind eKind;  // 0x20", lines)  # spelled by its own name in its class
        # another class's nested enum is not spelled here
        with self.assertRaises(gc.LayoutError):
            gc.class_lines("CLeaf", TYPES, {**FIELDS, "CLeaf": [(0x20, "eMode", "COther::EMode")]})
        self.assertNotIn("enum class", " ".join(gc.class_lines("CLeaf", TYPES, FIELDS)[0]))

    def test_declared_with_registered_values(self):
        values = {"CLeaf::EKind": [("Pct", 0), ("Frame", 1), ("Invalid", 0x7FFFFFFF)],
                  "CLeaf::EMode": [("None", 0), ("All", 0xFFFFFFFF)]}
        enums = {"EKind": "s32", "EMode": "u32"}
        lines, _ = gc.class_lines("CLeaf", TYPES, FIELDS, enums=enums, values=values)
        at = lines.index("    enum class EKind : s32 {")
        self.assertEqual(lines[at:at + 9], ["    enum class EKind : s32 {", "        Pct = 0,", "        Frame = 1,",
                                            "        Invalid = 0x7fffffff,", "    };", "    enum class EMode : u32 {",
                                            "        None = 0,", "        All = 0xffffffff,", "    };"])
        self.assertTrue(lines[at - 1].endswith("is not given its values."))
        self.assertIn("data/reflection_enum_values.csv", " ".join(lines[2:at]))
        self.assertEqual(gc.NESTED_ENUM.findall("\n".join(lines)), ["EKind", "EMode"])
        # one without values stays opaque, and the comment says why
        lines, _ = gc.class_lines("CLeaf", TYPES, FIELDS, enums=enums, values={"CLeaf::EKind": values["CLeaf::EKind"]})
        self.assertIn("    enum class EMode : u32;", lines)
        self.assertIn("EMode has no values recorded there.", " ".join(lines))
        lines, _ = gc.class_lines("CLeaf", TYPES, FIELDS, enums=enums, values={**values, "CLeaf::EMode": [("a b", 0)]})
        self.assertIn("    enum class EMode : u32;", lines)
        self.assertIn("EMode has a registered name that cannot be an enumerator.", " ".join(lines))

    def test_enumerator_rule_and_values(self):
        for bad in (["class", "B"], ["A", "A"], ["__x", "B"], ["_Big", "B"], ["2nd", "B"], ["a-b", "B"]):
            with self.subTest(names=bad):
                self.assertIsNone(gc.enumerators("E", "u32", {"E": [(n, i) for i, n in enumerate(bad)]}))
        self.assertIsNone(gc.enumerators("E", "u32", {}))
        self.assertEqual(gc.value_text(0xFFFFFFFF, "s32"), "-1")
        self.assertEqual(gc.value_text(0xFFFFFFFF, "u32"), "0xffffffff")
        self.assertEqual(gc.value_text(0x80000000, "s32"), "-0x80000000")
        self.assertEqual(gc.value_text(0xFFFF, "u32"), "65535")

    def test_enum_header(self):
        text = gc.enum_header("a::b::EFoo", "u32", {"a::b::EFoo": [("FOO_A", 0), ("FOO_B", 2)]})
        self.assertIn('#include "types.h"\n\nnamespace a::b {\nenum class EFoo : u32 {\n    FOO_A = 0,\n    FOO_B = 2,\n'
                      '};\n}  // namespace a::b\n', text)
        self.assertTrue(all(len(line) <= 120 for line in text.split("\n")))
        self.assertIn('The reflected enum "a::b::EFoo"', text.replace("\n// ", " "))
        self.assertTrue(gc.enum_header("EFoo", "s32", {"EFoo": [("A", 0), ("B", 1)]}).endswith(
            '#include "types.h"\n\nenum class EFoo : s32 {\n    A = 0,\n    B = 1,\n};\n'))

    def test_rule_and_clashes(self):
        body = BLOCK.split("namespace CLeaf {\n", 1)[1].split("}  // namespace")[0]
        # src/reflection/ names CLeaf::EMode (an enum) and CLeaf::CInner (not one): only the enum is declarable
        refl = ({"base::core::CRoot", "CMid"}, {"CLeaf": body}, {"CLeaf": {"EMode"}}, [])
        self.assertIn("CLeaf", gc.selected(TYPES, FIELDS, gc.NO_EXTRA, None, refl, destroys=set())[0])
        why = {}
        refl = ({"base::core::CRoot", "CMid"}, {"CLeaf": body}, {"CLeaf": {"EMode", "CInner"}}, [])
        self.assertNotIn("CLeaf", gc.selected(TYPES, FIELDS, gc.NO_EXTRA, None, refl, why, destroys=set())[0])
        self.assertIn("names a type nested in it (CLeaf::CInner)", why["CLeaf"])
        # a unit that sees CLeaf may forward-declare an enum CLeaf's header declares (the line goes), no other
        unit = gc.Unit("CLeaf.cpp", set(), {"CLeaf": "CMid"}, set(), enums={("CLeaf", "EMode")})
        classes = {"base::core::CRoot", "CMid", "CLeaf"}
        self.assertEqual(gc.clashes(classes, TYPES, [unit], {"CLeaf": {"EMode": "u32"}}), {})
        self.assertEqual(gc.clashes(classes, TYPES, [unit], {}), {"CLeaf": "CLeaf.cpp"})

    def test_forward_declarations_read_from_a_unit(self):
        self.assertEqual(gc.ENUM_FORWARD.findall("namespace a::CFoo { enum class EBar : u32; }\nnamespace b { class C; }\n"),
                         [("a::CFoo", "EBar")])

    def test_forward_declarations_go_where_the_class_is_seen(self):
        text = ('#include "reflected/CLeaf.h"\nnamespace CLeaf { enum class EMode : u32; }\n'
                "namespace CLeaf { enum class EOther : u32; }\nnamespace COther { enum class EMode : u32; }\n")
        out = gr.without_nested_declarations(text, {"CLeaf": "reflected/CLeaf.h"}, {"CLeaf": ["CLeaf", "CMid"]},
                                             {"CLeaf": {"EMode"}, "COther": {"EMode"}})
        self.assertEqual(out, text.replace("namespace CLeaf { enum class EMode : u32; }\n", ""))
        # not seen: kept
        self.assertEqual(gr.without_nested_declarations(text, {"CMid": "reflected/CMid.h"}, {},
                                                        {"CLeaf": {"EMode"}}), text)


class FieldClasses(unittest.TestCase):
    """A reflected field of a class type takes the class's getter from the class once it is declared."""
    TEXT = ('#include "types.h"\n'
            "namespace CLeaf { const base::reflection::CClass* refl_GetClass(); }\n"
            "namespace COther { const base::reflection::CClass* refl_GetClass(); }\n"
            'DREAD_REFLECTED_CLASS_FIELD(CLeaf, "oLeaf", 0x10);\nDREAD_REFLECTED_CLASS_FIELD(COther, "oOther", 0x20);\n')

    def test_declared_field_class_getter_from_its_header(self):
        out = gr.with_declared_field_classes(self.TEXT, {"CLeaf": "reflected/CLeaf.h"})
        self.assertNotIn("namespace CLeaf {", out)
        self.assertIn('#include "types.h"\n#include "reflected/CLeaf.h"\n', out)
        self.assertIn("namespace COther { const base::reflection::CClass* refl_GetClass(); }", out)  # not declared
        self.assertEqual(gr.with_declared_field_classes(self.TEXT, {}), self.TEXT)

    def test_read_from_a_unit_and_clashes(self):
        self.assertEqual(set(gc.CLASS_FIELD.findall(self.TEXT)), {"CLeaf", "COther"})
        self.assertEqual(gc.FIELD_GETTER.findall(self.TEXT), ["CLeaf", "COther"])
        classes = {"base::core::CRoot", "CMid", "CLeaf"}
        # a declared field class is included: a namespace of its name elsewhere in the unit clashes with it
        unit = gc.Unit("u.cpp", set(), {}, {"CLeaf"}, fields={"CLeaf"})
        self.assertEqual(gc.clashes(classes, TYPES, [unit]), {"CLeaf": "u.cpp"})
        self.assertEqual(gc.clashes(classes, TYPES, [gc.Unit("u.cpp", set(), {}, set(), fields={"CLeaf"})]), {})
        # one that is not declared opens its namespace, which clashes where the unit sees a class of that name
        unit = gc.Unit("u.cpp", {"CLeaf"}, {}, set(), fields={"CMid"})
        self.assertEqual(gc.clashes(classes, TYPES, [unit]), {})
        self.assertEqual(gc.clashes({"base::core::CRoot", "CLeaf"}, TYPES, [unit]), {"CMid": "u.cpp"})


class NestedClasses(unittest.TestCase):
    """A reflected class nested in another (a CTunable* class in its host) is declared in its host's body and
    defined in a header of its own; its statics go to the unit's scope."""
    TYPES = {**TYPES, "CLeaf::CTunableLeaf": {"type": "CLeaf::CTunableLeaf", "kind": "class", "parent": "CMid",
                                              "size": "0x20"}}
    INNER = BLOCK.replace("CLeaf", "CLeaf::CTunableLeaf").replace("0x28", "0x20").replace(
        '    DREAD_REFLECTED_FIELD(bool, "bOn", 0x1c, (DefaultValue, false));\n'
        '    DREAD_REFLECTED_FIELD(s32, "iCount", 0x20, (DefaultValue, 0));\n', "")

    def body(self, block):
        return gc.CLASS_BLOCK.search(block).group(2)

    def test_deps_and_header(self):
        name = "CLeaf::CTunableLeaf"
        self.assertEqual(gc.host(name, self.TYPES), "CLeaf")
        self.assertIsNone(gc.host("CLeaf", self.TYPES))
        self.assertEqual(gc.deps(name, self.TYPES), [name, "CMid", "base::core::CRoot", "CLeaf"])
        self.assertEqual(gc.declared(self.TYPES, [name]), ["base::core::CRoot", "CMid", "CLeaf", name])
        self.assertEqual(gc.nested_classes("CLeaf", self.TYPES), ["CTunableLeaf"])
        self.assertEqual(gc.nested_classes("CLeaf", self.TYPES, ["CLeaf"]), [])
        lines, _ = gc.class_lines(name, self.TYPES, FIELDS)
        self.assertEqual(lines[0], "class CLeaf::CTunableLeaf : public CMid {")  # out of its host, no namespace
        self.assertIn('static_assert(sizeof(CLeaf::CTunableLeaf) == 0x20, "CLeaf::CTunableLeaf size");', lines)
        lines, _ = gc.class_lines("CLeaf", self.TYPES, FIELDS, nested=["CTunableLeaf"])
        self.assertEqual(lines[2:4], ["    // The reflected classes nested in it, each defined in a header of its own.",
                                      "    class CTunableLeaf;"])
        text = gc.header(name, self.TYPES, FIELDS)
        self.assertIn('#include "reflected/CLeaf.h"\n#include "reflected/CMid.h"\n', text)
        self.assertEqual(gc.include_of(name), "reflected/CLeaf/CTunableLeaf.h")

    def test_rule(self):
        blocks = {"CLeaf": self.body(BLOCK), "CLeaf::CTunableLeaf": self.body(self.INNER)}
        everyone = ["CLeaf", "CLeaf::CTunableLeaf", "CMid", "base::core::CRoot"]
        # the host names its nested class (src/reflection/): a reflected class, declared in it
        refl = ({"base::core::CRoot", "CMid"}, blocks, {"CLeaf": {"CTunableLeaf"}}, [])
        self.assertEqual(gc.selected(self.TYPES, FIELDS, gc.NO_EXTRA, None, refl, destroys=set())[0], everyone)
        # the nested class needs its host: a host that is left out takes it along
        why = {}
        refl = ({"base::core::CRoot", "CMid"}, blocks, {"CLeaf": {"CTunableLeaf", "SOther"}}, [])
        self.assertEqual(gc.selected(self.TYPES, FIELDS, gc.NO_EXTRA, None, refl, why, destroys=set())[0],
                         ["CMid", "base::core::CRoot"])
        self.assertIn("CLeaf: src/reflection/ names a type nested in it (CLeaf::SOther)", why["CLeaf::CTunableLeaf"])
        # a nested class that keeps the namespace form opens its host's namespace in a unit that sees the host
        units = [gc.Unit("CLeaf.cpp", set(), {"CLeaf": "CMid", "CLeaf::CTunableLeaf": "CMid"}, set())]
        self.assertEqual(gc.clashes({"base::core::CRoot", "CMid", "CLeaf"}, self.TYPES, units), {"CLeaf": "CLeaf.cpp"})
        self.assertEqual(gc.clashes(set(everyone), self.TYPES, units), {})
        # a class in a namespace of a reflected class's name (not nested in a reflected class) is left out
        types = {**self.TYPES, "CLeaf::ns::CDeep": {"type": "CLeaf::ns::CDeep", "kind": "class", "parent": "",
                                                   "size": "0x8"}}
        self.assertIn("nested in a namespace", *gc.own_problems("CLeaf::ns::CDeep", types, FIELDS, gc.NO_EXTRA,
                                                               set(), {}, {}, {}))

    def test_statics_open_the_namespace_only_in_the_namespace_form(self):
        text = ('namespace CLeaf::CTunableLeaf { extern bool refl_fields_added asm("g_unk_7100000010"); }\n'
                'namespace CLeaf::CTunableLeaf { base::tunable::CTunable* refl_RegisterTunable'
                + gr.TUNABLE_REGISTER_ARGS + ' asm("fn_7100000030"); }\nnamespace CLeaf::CTunableLeaf {\n')
        self.assertEqual(gc.STATICS_LINE.findall(text), ["CLeaf::CTunableLeaf"] * 2)
        unit = gc.Unit("CLeaf.cpp", {"CLeaf"}, {}, set(), statics={"CLeaf::CTunableLeaf"})
        everyone = {"CLeaf", "CLeaf::CTunableLeaf", "CMid", "base::core::CRoot"}
        self.assertEqual(gc.clashes(everyone, self.TYPES, [unit]), {})
        self.assertEqual(gc.clashes(everyone - {"CLeaf::CTunableLeaf"}, self.TYPES, [unit]), {"CLeaf": "CLeaf.cpp"})

    def test_statics_of_a_declared_class_at_the_unit_scope(self):
        text = "\n".join([
            "extern bool g_unk_7100000010;",
            "extern bool g_unk_7100000020;",
            "namespace A::CTunableA {",
            "void refl_AddFields(CClass* cls) {",
            "    if (g_unk_7100000010)",
            "        return;",
            "    g_unk_7100000010 = true;",
            "}",
            "}  // namespace A::CTunableA",
            "namespace B {",
            "void refl_AddFields(CClass* cls) {",
            "    if (g_unk_7100000020)",
            "        return;",
            "    g_unk_7100000020 = true;",
            "}",
            "}  // namespace B"])
        out = gr.class_statics_by_name(text, {"A::CTunableA"}).split("\n")
        self.assertEqual(out[0], 'extern bool refl_fields_added asm("g_unk_7100000010");')
        self.assertEqual(out[1], 'namespace B { extern bool refl_fields_added asm("g_unk_7100000020"); }')
        self.assertEqual(out[4], "    if (refl_fields_added)")
        # two declared classes' statics of one name in one unit: both keep their addresses
        out = gr.class_statics_by_name(text, {"A::CTunableA", "B"})
        self.assertEqual(out, text)


if __name__ == "__main__":
    unittest.main()
