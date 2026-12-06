"""tools/gen_fields.py: members read from a generated reflection source, their type names, a class's layout.

Made-up sources; no game data.
"""

import unittest
from unittest import mock

from tools.tests import _path  # noqa: F401
import gen_fields

SOURCE = '''// Generated
void fn_7100000100(CClass* cls) {
    TypeAttributes(cls)->Add<const char*>(fn_7100007e80(), "A node");
}
void fn_7100000200(CClass* cls) {
    CVariable* field0 = AddReflectedField(cls, CStrId("eKind", true), &g_unk_7101d00010, 0x10, -1, -1);
    field0->attrs.Add<s32>(fn_7100075240(), &g_unk_7101d00010, 0);
    CVariable* field1 = AddReflectedField(cls, CStrId("fWeight", true), fn_7100000abc(), 0x14, -1, -1);
    CVariable* field2 = AddReflectedField(cls, CStrId("pOwner", true), fn_7100000def(), 8, -1, -1);
}
void fn_7100000300(base::reflection::CClass*) {}
DREAD_REFL_CLASS_GETTER(7100000400, 7100000500, "game::CNode", 7100000600, 7100000100, 7100000200);
DREAD_REFL_ROOT_CLASS_GETTER(7100000700, 7100000800, "game::CBase", 7100000100, 7100000300);
'''
TYPE_SOURCE = '''template <>
struct base::reflection::PrimitiveTypeDescription<UnkRefl_fn_7100000abc> {
    static constexpr const char* name = "float";
};
template <>
struct base::reflection::PointerTypeGetter<UnkRefl_fn_7100000def> {
    static constexpr const char* name = "game::CBase*";
    using Init = UnkRefl_fn_7100000fff;
};
'''


class Members(unittest.TestCase):
    def test_members_of_each_class(self):
        self.assertEqual(gen_fields.members(SOURCE), [
            ("game::CNode", 0x10, "eKind", "&g_unk_7101d00010"),
            ("game::CNode", 0x14, "fWeight", "fn_7100000abc()"),
            ("game::CNode", 8, "pOwner", "fn_7100000def()"),
        ])

    def test_members_typed_by_template_argument(self):
        source = '''void fn_7100000200(CClass* cls) {
    CVariable* field0 = AddReflectedField(cls, CStrId("wpLink", true), &base::reflection::TypeObject<CGameLink<CActor>>::object, 0x10, -1, -1);
    CVariable* field1 = AddReflectedField(cls, CStrId("iMode", true), &base::reflection::PrimitiveType<int>::Get(), 0x18, -1, -1);
    CVariable* field2 = AddReflectedField(cls, CStrId("pDict", true), base::reflection::PointerType<base::global::CRntSmallDictionary<base::global::CStrId, CActor*>*>::Get(), 0xffffffff, 1, -1);
    CVariable* field3 = AddReflectedField(cls, CStrId("dictIds", true), &base::reflection::TypeObject<base::global::CRntSmallDictionary<base::global::CStrId, base::global::CStrId>>::object, 0x20, -1, -1);
}
DREAD_REFL_CLASS_GETTER(7100000400, 7100000500, "game::CNode", 7100000600, 7100000100, 7100000200);
'''
        found = gen_fields.members(source)
        self.assertEqual([(o, m) for _c, o, m, _e in found],
                         [(0x10, "wpLink"), (0x18, "iMode"), (0xffffffff, "pDict"), (0x20, "dictIds")])
        self.assertEqual([gen_fields.type_name(e, {}, {}) for _c, _o, _m, e in found],
                         ["CGameLink<CActor>", "int",
                          "base::global::CRntSmallDictionary<base::global::CStrId, CActor*>*",
                          "base::global::CRntSmallDictionary<base::global::CStrId, base::global::CStrId>"])

    def test_members_of_the_readable_form(self):
        source = '''namespace game::CNode {
void refl_AddFields(CClass* cls) {
    DREAD_REFLECTED_FIELD(f32, "fWeight", 0x14, (DefaultValue, 1.0f));
    DREAD_REFLECTED_CLASS_FIELD(game::CBase, "oBase", 0x18);
    DREAD_REFLECTED_PROPERTY(bool, "bOn", (DefaultValue, false));
    CVariable* field3 = AddReflectedField(cls, CStrId("eKind", true), &g_unk_7101d00010, 0x10, -1, -1);
}
}  // namespace game::CNode
'''
        self.assertEqual(gen_fields.members(source), [
            ("game::CNode", 0x10, "eKind", "&g_unk_7101d00010"),
            ("game::CNode", 0x14, "fWeight", "fn_710000abbc()"),
            ("game::CNode", 0x18, "oBase", "game::CBase"),
            ("game::CNode", 0xFFFFFFFF, "bOn", "fn_710000d228()"),
        ])

    def test_members_of_a_handwritten_function(self):
        source = '''void fn_7100000200(CClass* cls) {
    CVariable* field0 = AddReflectedField(cls, CStrId("fSpeed", true), base::reflection::ValueType<f32>(), 0x124, -1, -1);
    CVariable* field1 = AddReflectedField(cls, CStrId("bOn", true), fn_710000d228(), 0xffffffff, -1, -1);
    CVariable* field2 = AddReflectedField(cls, CStrId("eKind", true), &base::reflection::TypeObject<EKind>::object, 0x20, -1, -1);
    CVariable* field3 = AddReflectedField(cls, CStrId("x", true), base::reflection::ValueType<Unknown>(), 0x28, -1, -1);
}
void fn_7100000300(CClass* cls) {
    CVariable* field0 = AddReflectedField(cls, CStrId("sName", true), fn_7100000abc(), 0x10, -1, -1);
}
'''
        self.assertEqual(gen_fields.handwritten_members(source, {0x7100000200: "game::CNode"}), [
            ("game::CNode", 0x124, "fSpeed", "fn_710000abbc()"),
            ("game::CNode", 0xFFFFFFFF, "bOn", "fn_710000d228()"),
            ("game::CNode", 0x20, "eKind", "EKind"),
            ("game::CNode", 0x28, "x", "base::reflection::ValueType<Unknown>()"),
        ])

    def test_handwritten_macros_casts_and_type_objects(self):
        source = '''void fn_7100000200(CClass* cls) {
    DREAD_REFLECTED_FIELD(CStrId, "sName", 0x10, (DefaultValue, CStrId(base::global::CStrId::Empty())));
    CVariable* type = AddReflectedField(cls, CStrId("eType", true), reinterpret_cast<CType*>(&base::reflection::TypeObject<EKind>::object), 0x18, -1, -1);
    CVariable* path = AddReflectedField(cls, CStrId("sPath", true), base::reflection::ValueType<CFilePathStrId>(), 0x20, -1, -1);
    CVariable* link = AddReflectedField(cls, CStrId("wpLink", true),
                                        TypeOf(g_unk_7101d00010), 0x28, -1, -1);
}
'''
        self.assertEqual(sorted(gen_fields.handwritten_members(source, {0x7100000200: "game::CNode"})), [
            ("game::CNode", 0x10, "sName", "fn_7100009658()"),
            ("game::CNode", 0x18, "eType", "EKind"),
            ("game::CNode", 0x20, "sPath", "fn_710000ad9c()"),
            ("game::CNode", 0x28, "wpLink", "&g_unk_7101d00010"),
        ])

    def test_a_class_with_an_unspelled_member_is_held(self):
        rows = [("game::CNode", 0x10, "fSpeed", "f32"), ("game::CNode", 0xFFFFFFFF, "eMode", "EMode"),
                ("game::COther", 0x10, "fSpeed", "f32"), ("game::COther", 0x14, "eKind", "EKind")]
        # a property's type is not laid out; an unknown type at an offset holds the class back
        self.assertEqual(gen_fields.unspelled(rows, lambda e: e), {"game::COther"})

    def test_a_getter_then_object_type_is_the_getter(self):
        text = ("void fn_7100000400(CClass* cls) {\n"
                '    AddReflectedField(cls, CStrId("tConfig", true), (fn_7100db5c98(), &g_unk_7101e00010), 0x18, '
                "nullptr);\n"
                "}\n")
        self.assertEqual(gen_fields.handwritten_members(text, {0x7100000400: "game::CTunable"}),
                         [("game::CTunable", 0x18, "tConfig", "fn_7100db5c98()")])
        self.assertEqual(gen_fields.unread(text, {0x7100000400: "game::CTunable"}), set())

    def test_a_field_not_read_holds_the_class(self):
        text = ("void fn_7100000400(CClass* cls) {\n"
                '    AddReflectedField(cls, CStrId("fSpeed", true), fn_7100000abc(), 0x10, nullptr);\n'
                '    AddReflectedField(cls, CStrId("tOdd", true), MakeType(a, b), 0x18, nullptr);\n'
                "}\n")
        add_fields = {0x7100000400: "game::CNode"}
        self.assertEqual(len(gen_fields.handwritten_members(text, add_fields)), 1)
        self.assertEqual(gen_fields.unread(text, add_fields), {"game::CNode"})

    def test_type_names(self):
        getters = gen_fields.getter_names([{"type": "int", "getter": "0x7100000111"}, {"type": "x", "getter": ""}],
                                          [TYPE_SOURCE])
        self.assertEqual(getters, {0x7100000111: "int", 0x7100000abc: "float", 0x7100000def: "game::CBase*"})
        objects = {0x7101d00010: "game::EKind"}
        self.assertEqual([gen_fields.type_name(e, getters, objects) for e in
                          ("fn_7100000abc()", "&g_unk_7101d00010", "fn_7100000999()", "&g_unk_7101d00020")],
                         ["float", "game::EKind", "fn_7100000999()", "&g_unk_7101d00020"])

    def test_type_names_of_keyed_descriptions(self):
        source = ("template <>\n"
                  "struct base::reflection::PrimitiveTypeDescription<unsigned int> "
                  ": base::reflection::ValueOpsDescription<unsigned int> {\n"
                  '    static constexpr const char* name = "unsigned";\n};\n')
        with mock.patch.object(gen_fields, "keyed_getters", return_value={"unsigned int": 0x7100000222}):
            self.assertEqual(gen_fields.getter_names([], [source]), {0x7100000222: "unsigned"})

    def test_layout_includes_the_bases(self):
        rows = [{"class": "game::CNode", "offset": "0x10", "name": "eKind", "type": "game::EKind"},
                {"class": "game::CBase", "offset": "0x8", "name": "sName", "type": "base::global::CStrId"},
                {"class": "game::COther", "offset": "0x8", "name": "x", "type": "int"}]
        types = {"game::CNode": {"parent": "game::CBase"}, "game::CBase": {"parent": ""}}
        self.assertEqual(gen_fields.layout("game::CNode", rows, types), [
            (0x8, "sName", "base::global::CStrId", "game::CBase"),
            (0x10, "eKind", "game::EKind", "game::CNode"),
        ])



def adrp(rd: int, page: int) -> int:
    """An adrp whose page the fake `page_of` below reads straight out of the word."""
    return 0x90000000 | rd | (page << 5)


def add(rd: int, rn: int, imm: int) -> int:
    return 0x91000000 | rd | (rn << 5) | (imm << 10)


def ldr(rd: int, rn: int, imm: int) -> int:
    return 0xF9400000 | rd | (rn << 5) | ((imm // 8) << 10)


BL = 0x94000000
NOP = 0xD503201F


class BuiltObjects(unittest.TestCase):
    STRINGS = {0x3010: "game::EKind", 0x3020: "ssv"}
    SLOTS = {0x5008: 0x9000}

    def run_words(self, words, wanted=frozenset({0x9000})):
        return gen_fields.names_built(words, 0x1000, set(wanted), lambda w, pc: ((w >> 5) & 0xFFFF) << 12,
                                      self.SLOTS.get, self.STRINGS.get)

    def test_name_then_object_through_the_got(self):
        words = [adrp(1, 3), add(1, 1, 0x10), BL,              # the name becomes a string id
                 adrp(8, 5), ldr(0, 8, 8), BL]                 # the object's constructor
        self.assertEqual(self.run_words(words), {0x9000: "game::EKind"})

    def test_object_by_adrp_add(self):
        words = [adrp(1, 3), add(1, 1, 0x10), BL, adrp(0, 9), add(0, 0, 0), BL]
        self.assertEqual(self.run_words(words), {0x9000: "game::EKind"})

    def test_first_call_names_it(self):
        words = [adrp(1, 3), add(1, 1, 0x10), BL, adrp(8, 5), ldr(0, 8, 8), BL,
                 adrp(1, 3), add(1, 1, 0x20), adrp(8, 5), ldr(0, 8, 8), BL]   # a later call with another string
        self.assertEqual(self.run_words(words), {0x9000: "game::EKind"})

    def test_a_far_string_is_not_the_name(self):
        words = [adrp(1, 3), add(1, 1, 0x10), BL] + [NOP] * 41 + [adrp(8, 5), ldr(0, 8, 8), BL]
        self.assertEqual(self.run_words(words), {})

    def test_an_object_not_asked_for(self):
        words = [adrp(1, 3), add(1, 1, 0x10), BL, adrp(8, 5), ldr(0, 8, 8), BL]
        self.assertEqual(self.run_words(words, wanted={0x7777}), {})

    def test_text_at(self):
        self.assertEqual(gen_fields.text_at(b"base::EType\0junk"), "base::EType")
        self.assertIsNone(gen_fields.text_at(b"ab\0"))           # too short to be a type's name
        self.assertIsNone(gen_fields.text_at(b"\x01\x02\x03\x04\0"))
        self.assertIsNone(gen_fields.text_at(None))


if __name__ == "__main__":
    unittest.main()
