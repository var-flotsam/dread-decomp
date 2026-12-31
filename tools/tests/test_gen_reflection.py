"""tools/gen_reflection.py: TU layout, emitted C++ and code-pattern recognition on hand-assembled
words in a fake module (no game data)."""

import struct
import unittest
from unittest import mock

from tools.tests import _path  # noqa: F401
import asmdiff
import gen_reflection as gr
import refl_attrs

BASE = 0x7100000000
GOT_SLOT = 0x7100004010
HELPER = 0x7100000400

RET = 0xD65F03C0
MOV_W0_WZR = 0x2A1F03E0
CMP_X0_X1 = 0xEB01001F
CSET_W0_EQ = 0x1A9F17E0


def words(*ws: int) -> bytes:
    return b"".join(struct.pack("<I", w) for w in ws)


def adrp(rd, pc, target):
    off = ((target >> 12) - (pc >> 12)) & 0x1FFFFF
    return 0x90000000 | ((off & 3) << 29) | ((off >> 2) << 5) | rd


def ldr(rt, rn, off):
    return 0xF9400000 | ((off // 8) << 10) | (rn << 5) | rt


def str_(rt, rn, off):
    return 0xF9000000 | ((off // 8) << 10) | (rn << 5) | rt


def add(rd, rn, imm):
    return 0x91000000 | (imm << 10) | (rn << 5) | rd


def bl(pc, target):
    return 0x94000000 | (((target - pc) >> 2) & 0x3FFFFFF)


class FakeImage:
    def __init__(self, pointers):
        self.ptrs = {a - BASE: t - BASE for a, t in pointers.items()}

    def pointer(self, a):
        return self.ptrs.get(a)


class FakeOriginal:
    def __init__(self, functions: dict[int, bytes], pointers=None):
        self.code = functions
        self.sizes = {a: len(c) for a, c in functions.items()}
        self.img = FakeImage(pointers or {})

    def function(self, address):
        return self.code[address]


def getter(address, guard, descriptor, **kw) -> gr.Getter:
    return gr.Getter(type="CFoo", address=address, guard=guard, descriptor=descriptor, **kw)


class Layout(unittest.TestCase):
    def block(self, gap: int, n: int = 3, guard: int = 0x7101000000):
        first = guard + 8 * n + gap
        return [getter(0x7100000010 + 0x40 * i, guard + 8 * i, first + gr.DESCRIPTOR_SIZE * i) for i in range(n)]

    def test_contiguous_descriptors(self):
        self.assertEqual(gr.layout_gap(self.block(0)), 0)
        self.assertEqual(gr.layout_gap(self.block(0x40)), 0x40)

    def test_misaligned_or_negative_gap(self):
        self.assertIsNone(gr.layout_gap(self.block(4)))
        self.assertIsNone(gr.layout_gap(self.block(-8)))

    def test_descriptors_out_of_order(self):
        b = self.block(0)
        b[1].descriptor, b[2].descriptor = b[2].descriptor, b[1].descriptor
        self.assertIsNone(gr.layout_gap(b))

    def test_padding_pieces_cover_the_gap(self):
        b = self.block(0)
        for gap in (0x8, 0x130, 0x138, 0x400):
            with self.subTest(gap=gap):
                lines = gr.padding_lines(b, gap)
                sizes = [int(ln.split("[")[1].rstrip("];"), 16) for ln in lines if ln.startswith("alignas(8) char")]
                self.assertEqual(sum(sizes), gap)
                self.assertTrue(all(0 < s <= 0x130 for s in sizes))
                self.assertIn("char unk_statics_anchor;", lines)
                self.assertIn(f"void refl_UnkStaticsUse_{b[0].address:x}(void** out) {{", lines)
                self.assertIn(f"    out[{len(sizes)}] = &unk_statics_anchor;", lines)


class GetterOk(unittest.TestCase):
    def test_cases(self):
        other = getter(0x7100000100, 0, 0)
        cases = [
            (getter(1, 0, 0, root=True), True),
            (getter(1, 0, 0, shape_ok=True, parent=0x7100000100), True),
            (getter(1, 0, 0, shape_ok=True), False),           # common shape needs a parent
            (getter(1, 0, 0, inline_name=True), True),
            (getter(1, 0, 0, inline_name=True, local_parent=True), False),
            (getter(1, 0, 0, local_parent=True, parent=0x7100000100), True),  # parent in the block
            (getter(1, 0, 0, local_parent=True, parent=0x7100000200), False),
        ]
        for g, ok in cases:
            with self.subTest(g=g):
                self.assertEqual(gr.getter_ok(g, [g, other]), ok)


class ConstructorLines(unittest.TestCase):
    def test_traits_and_instantiation(self):
        lines = gr.constructor_lines(0x7100000020, 0x50, True, {0x58: 0x7100000058, 0x28: 0x7100000028})
        self.assertEqual(lines[1], "struct base::reflection::ClassTraits<UnkRefl_fn_7100000020> {")
        self.assertIn("    static constexpr u64 size = 0x50;", lines)
        self.assertIn("    static constexpr bool abstract = true;", lines)
        self.assertIn("    static constexpr EqualsFn equals = &fn_7100000058;", lines)
        self.assertIn("    static constexpr SlotFn construct = &fn_7100000028;", lines)
        self.assertIn("    static constexpr HashFn hash = nullptr;", lines)
        self.assertEqual(sum(ln.startswith("    static constexpr ") and "Fn " in ln for ln in lines),
                         len(gr.TRAIT_SLOTS))
        self.assertTrue(lines[-1].endswith("UnkRefl_fn_7100000020*);"))


class FileName(unittest.TestCase):
    def test_sanitised_and_unique_ignoring_case(self):
        taken: set[str] = set()
        self.assertEqual(gr.file_name("base::core::CFoo", taken), "base_core_CFoo")
        self.assertEqual(gr.file_name("base::core::CFoo", taken), "base_core_CFoo_2")
        self.assertEqual(gr.file_name("BASE::core::cfoo", taken), "BASE_core_cfoo_3")
        self.assertEqual(taken, {"base_core_cfoo", "base_core_cfoo_2", "base_core_cfoo_3"})

    def test_template_and_empty_names(self):
        self.assertEqual(gr.file_name("CVector<CFoo*>", set()), "CVector_CFoo")
        self.assertEqual(gr.file_name("<>", set()), "unnamed")
        self.assertEqual(len(gr.file_name("C" * 200, set())), 80)


class Helpers(unittest.TestCase):
    def test_known_shapes(self):
        orig = FakeOriginal({HELPER: words(RET), HELPER + 0x10: words(MOV_W0_WZR, RET),
                             HELPER + 0x20: words(CMP_X0_X1, CSET_W0_EQ, RET)})
        self.assertEqual(gr.helper_definition(orig, 0x30, HELPER), "void fn_7100000400(void*, const void*) {}")
        self.assertEqual(gr.helper_definition(orig, 0x58, HELPER + 0x10),
                         "bool fn_7100000410(const void*, const void*) { return false; }")
        self.assertEqual(gr.helper_definition(orig, 0x58, HELPER + 0x20),
                         "bool fn_7100000420(const void* a, const void* b) { return a == b; }")

    def test_shape_depends_on_slot(self):
        orig = FakeOriginal({HELPER: words(RET)})
        self.assertIsNone(gr.helper_definition(orig, 0x58, HELPER))

    def test_template_braces_formatted(self):
        for (slot, _), src in gr.HELPER_SHAPES.items():
            with self.subTest(slot=slot):
                text = src.format(name="fn_7100000010")
                self.assertEqual(text.count("{"), text.count("}"))
                self.assertIn("fn_7100000010", text)


class IdTable(unittest.TestCase):
    """Default values that copy a slot of the game manager's id table: written as its member, and the header
    included only where one is read."""

    def test_slot_is_a_member(self):
        self.assertEqual(refl_attrs.id_table_slot(refl_attrs.ID_TABLE_CTOR, 0xd88),
                         "GameManagerIdTable().field_0xd88")

    def test_other_table_is_not_written(self):
        self.assertIsNone(refl_attrs.id_table_slot(refl_attrs.ID_TABLE_CTOR + 4, 0xd88))

    def test_slot_without_member_stops(self):
        with self.assertRaises(SystemExit):
            refl_attrs.id_table_slot(refl_attrs.ID_TABLE_CTOR, 0x8)

    def test_include_only_when_read(self):
        head = '#include "base/reflection/ReflectedAttributes.h"\n'
        use = head + "    x(CStrId(GameManagerIdTable().field_0xd88));\n"
        self.assertIn(refl_attrs.ID_TABLE_INCLUDE, gr.with_final_includes(use).split("\n"))
        self.assertEqual(gr.with_final_includes(head), head)
        self.assertEqual(gr.with_final_includes(head + "// GameManagerIdTable() in a comment\n"),
                         head + "// GameManagerIdTable() in a comment\n")


class ReadableForm(unittest.TestCase):
    """base/reflection/ReflectedClass.h: a class's functions in a namespace of its name, under role names."""

    def foo(self, **kw) -> gr.Getter:
        g = gr.Getter(type="game::CFoo", address=0x7100000010, init=0x7100000020, fn_0x70=HELPER,
                      fn_0xe0=HELPER + 0x40, parent=0x7100000100, **kw)
        g.traits = {0x58: HELPER + 0x20, 0x60: HELPER + 0x30, 0x28: HELPER + 0x50}
        return g

    def test_readable_types(self):
        self.assertTrue(gr.readable_type("CFoo::CTunableFoo"))
        self.assertTrue(gr.readable_type("game::CFoo"))
        self.assertFalse(gr.readable_type("base::reflection::CClass"))  # a class the headers define
        self.assertFalse(gr.readable_type("CVector<CFoo*>"))

    def test_role_names(self):
        names = gr.reflection_names(self.foo())
        self.assertEqual(names, {HELPER + 0x20: "game::CFoo::refl_Equals", HELPER + 0x30: "game::CFoo::refl_Hash",
                                 HELPER + 0x50: "game::CFoo::refl_Construct", HELPER: "game::CFoo::refl_AddAttributes",
                                 HELPER + 0x40: "game::CFoo::refl_AddFields"})
        self.assertEqual(gr.reflection_names(gr.Getter(type="CVector<CFoo*>", address=1)), {})

    def test_class_lines(self):
        mov_m1 = 0x12800000  # mov w0, #-1
        orig = FakeOriginal({HELPER: words(RET), HELPER + 0x20: words(CMP_X0_X1, CSET_W0_EQ, RET),
                             HELPER + 0x30: words(mov_m1, RET), HELPER + 0x40: words(RET, RET),
                             HELPER + 0x50: words(RET, RET)})
        fields = (["void fn_7100000999();"], "void fn_7100000440(CClass* cls) {\n    fn_7100000999();\n}")
        declared: set[str] = set()
        lines, helpers, attrs = gr.readable_class_lines(orig, self.foo(abstract=True), 0x50, {HELPER + 0x40: fields},
                                                        "DREAD_REFLECTED_CLASS", "game::CBar", declared)
        self.assertEqual(lines, [
            "// game::CFoo",
            "void fn_7100000999();",
            "namespace game::CFoo {",
            "void refl_AddAttributes(CClass*) {}",
            "bool refl_Equals(const void* a, const void* b) { return a == b; }",
            "s32 refl_Hash() { return -1; }",
            "void refl_AddFields(CClass* cls) {\n    fn_7100000999();\n}",
            "void refl_Construct(void* obj);",
            "struct refl_Description : ClassDescription {",
            "    static constexpr u64 size = 0x50;",
            "    static constexpr bool abstract = true;",
            "    static constexpr auto equals = &refl_Equals;",
            "    static constexpr auto hash = &refl_Hash;",
            "    static constexpr auto construct = &refl_Construct;",
            "};",
            "}  // namespace game::CFoo",
            "DREAD_REFLECTED_CLASS(game::CFoo, game::CBar);",
        ])
        self.assertEqual((helpers, attrs), (4, 1))
        self.assertEqual(declared, {"void fn_7100000999();"})

    def test_shapes_cover_helper_shapes(self):
        for shape in gr.HELPER_SHAPES.values():
            with self.subTest(shape=shape):
                text = gr.ROLE_SHAPES[shape].format(name="refl_Equals")
                self.assertEqual(text.count("{"), text.count("}"))

    def test_descriptor_constructor_alias(self):
        self.assertEqual(asmdiff.name_aliases("game::CFoo::refl_InitClass"),
                         ["base::reflection::CClass::CClass<game::CFoo::refl_Description>"])
        self.assertEqual(asmdiff.name_aliases("game::CFoo::refl_GetClass"), [])


class InitStores(unittest.TestCase):
    def test_got_values_stored_to_trait_slots(self):
        a = 0x7100000800
        code = words(adrp(8, a, GOT_SLOT), ldr(8, 8, GOT_SLOT & 0xFFF), str_(8, 19, 0x58),
                     str_(8, 19, 0x100),            # not a trait slot
                     bl(a + 16, 0x7100000010), str_(8, 19, 0x60),  # x8 unknown after the call
                     RET)
        orig = FakeOriginal({a: code}, {GOT_SLOT: 0x7100000500})
        self.assertEqual(gr.init_stores(orig, a), {0x58: 0x7100000500})

    def test_abstract_flag(self):
        and_w8 = 0x121E7508  # and w8, w8, #0xfffffffc
        orr_w8 = 0x32000108  # orr w8, w8, #1
        a = 0x7100000800
        self.assertTrue(gr.is_abstract(FakeOriginal({a: words(and_w8, orr_w8, RET)}), a))
        self.assertFalse(gr.is_abstract(FakeOriginal({a: words(and_w8, RET)}), a))
        self.assertFalse(gr.is_abstract(FakeOriginal({a: words(orr_w8, and_w8, RET)}), a))


class Scans(unittest.TestCase):
    def test_registration_functions(self):
        a, b, c = 0x7100000100, 0x7100000200, 0x7100000300
        orig = FakeOriginal({a: words(RET),
                             b: words(RET, bl(b + 4, refl_attrs.ADD_FIELD), RET),
                             c: words(bl(c, 0x7100000010), RET)})
        self.assertEqual(gr.registration_functions(orig), [b])

    def test_initialiser_candidates(self):
        hand = next(iter(gr.HAND_WRITTEN))
        a = 0x7100000100
        store = gr.STRH_B2_X19 | 8  # strh w8, [x19, #0xb2]
        orig = FakeOriginal({a: words(store, RET), a + 0x10: words(RET), hand: words(store, RET)})
        self.assertEqual(gr.initialiser_candidates(orig), [a])

    def test_shape_ignores_descriptor_offset(self):
        one = words(add(0, 19, 0x10), RET)
        two = words(add(0, 19, 0x148), RET)
        other = words(add(0, 20, 0x10), RET)
        self.assertEqual(gr.shape(one), gr.shape(two))
        self.assertNotEqual(gr.shape(one), gr.shape(other))




class TypesByType(unittest.TestCase):
    KEYED = {0x7100000100: ("Primitive", "float"), 0x7100000200: ("Primitive", "base::global::CStrId"),
             0x7100000300: ("Pointer", "a::CFoo*")}

    def test_calls_by_type(self):
        text = "\n".join(['#include "base/reflection/CClass.h"', "using base::global::CStrId;", "",
                          "const base::reflection::CType* fn_7100000100();",
                          "void f(CFunction* fn) {",
                          "    fn->return_type = fn_7100000100();",
                          "    fn->params.PushBack(fn_7100000200());",
                          "    fn->params.PushBack(fn_7100000300());",
                          "    fn->params.PushBack(fn_7100000400());",
                          "}"])
        out = gr.types_by_type(text, self.KEYED).split("\n")
        self.assertIn("    fn->return_type = &base::reflection::PrimitiveType<float>::Get();", out)
        self.assertIn("    fn->params.PushBack(&base::reflection::PrimitiveType<base::global::CStrId>::Get());", out)
        self.assertIn("    fn->params.PushBack(base::reflection::PointerType<a::CFoo*>::Get());", out)
        self.assertIn("    fn->params.PushBack(fn_7100000400());", out)  # not keyed
        self.assertNotIn("const base::reflection::CType* fn_7100000100();", out)
        ext = "extern template const base::reflection::CType& base::reflection::PrimitiveType<float>::Get();"
        self.assertEqual(out[:3], ['#include "base/reflection/CClass.h"', "using base::global::CStrId;",
                                   '#include "base/reflection/PrimitiveType.h"'])
        self.assertLess(out.index(ext), out.index("void f(CFunction* fn) {"))
        self.assertIn("namespace a { class CFoo; }", out)
        self.assertIn("namespace base::global { class CStrId; }", out)

    def test_declaration_kept_while_named_otherwise(self):
        text = "\n".join(["const base::reflection::CType* fn_7100000100();",
                          "void f() { g<&fn_7100000100>(fn_7100000100()); }"])
        out = gr.types_by_type(text, self.KEYED)
        self.assertIn("const base::reflection::CType* fn_7100000100();", out)
        self.assertIn("g<&fn_7100000100>(&base::reflection::PrimitiveType<float>::Get())", out)

    def test_a_getter_only_declared_loses_its_declaration(self):
        # the field macros wrote its uses by name: nothing calls it, so nothing about its type is added
        text = "\n".join(['#include "a.h"', "const base::reflection::CType* fn_7100000100();",
                          "const base::reflection::CType* fn_7100000400();",
                          'DREAD_REFLECTED_FIELD_OF("float", "fSpeed", 0x10);'])
        self.assertEqual(gr.types_by_type(text, self.KEYED),
                         "\n".join(['#include "a.h"', "const base::reflection::CType* fn_7100000400();",
                                    'DREAD_REFLECTED_FIELD_OF("float", "fSpeed", 0x10);']))

    def test_nothing_keyed_leaves_the_text(self):
        self.assertEqual(gr.types_by_type("int x = fn_7100000400();", self.KEYED), "int x = fn_7100000400();")


class AttributeKeysByName(unittest.TestCase):
    def test_keys_by_name(self):
        text = "\n".join(['#include "base/reflection/CClass.h"', "",
                          "const base::reflection::AttributeKey& fn_7100007e80();  // \"Description\"",
                          "void f(CClass* cls) {",
                          '    TypeAttributes(cls)->Add<const char*>(fn_7100007e80(), "Text");',
                          "    g(fn_7100000400());",
                          "}"])
        out = gr.attribute_keys_by_name(text, {0x7100007e80: "Description"}).split("\n")
        self.assertEqual(out[1], '#include "base/reflection/ReflectedFields.h"')
        self.assertIn('    TypeAttributes(cls)->Add<const char*>(base::reflection::attr::Description(), "Text");', out)
        self.assertIn("    g(fn_7100000400());", out)
        self.assertFalse(any("fn_7100007e80" in line for line in out))

    def test_the_header_names_its_keys(self):
        keys = gr.attribute_keys()
        self.assertEqual(keys.get(0x7100007e80), "Description")
        self.assertNotIn(0x710000bf80, keys)  # Persistence is a typed key, written with its enum


class LooseClassLines(unittest.TestCase):
    def test_namespace_form(self):
        saved = gr.role_helper
        gr.role_helper = lambda orig, slot, addr: "s32 refl_Hash() { return -1; }" if slot == 0x60 else None
        try:
            lines = gr.loose_class_lines(None, "CFoo::SBar", 0x28, True, {0x58: 0x30, 0x60: 0x10, 0x68: 0x20})
        finally:
            gr.role_helper = saved
        self.assertEqual(lines, [
            "// CFoo::SBar",
            "namespace CFoo::SBar {",
            "s32 refl_Hash() { return -1; }",
            "const base::reflection::CType& refl_TypeOf(const void* obj);",
            "bool refl_Equals(const void* a, const void* b);",
            "struct refl_Description : ClassDescription {",
            "    static constexpr u64 size = 0x28;",
            "    static constexpr bool abstract = true;",
            "    static constexpr auto equals = &refl_Equals;",
            "    static constexpr auto hash = &refl_Hash;",
            "    static constexpr auto type_of = &refl_TypeOf;",
            "};",
            "}  // namespace CFoo::SBar",
            "DREAD_REFLECTED_DESCRIPTOR(CFoo::SBar);",
        ])


    def test_member_form(self):
        """A base::reflection class whose header declares its reflection members gets their definitions."""
        self.assertEqual(gr.member_form_header("base::reflection::CVariable"), "base/reflection/ReflectedAttributes.h")
        self.assertIsNone(gr.member_form_header("base::reflection::CFunction"))
        self.assertTrue(gr.loose_readable("base::reflection::CVariable"))
        self.assertFalse(gr.loose_readable("base::reflection::CFunction"))
        saved = gr.role_helper
        gr.role_helper = lambda orig, slot, addr, name=None: f"s32 {name}() {{ return -1; }}" if slot == 0x60 else None
        try:
            lines = gr.loose_class_lines(None, "base::reflection::CVariable", 0xb0, False, {0x60: 0x10, 0x68: 0x20})
        finally:
            gr.role_helper = saved
        self.assertEqual(lines, [
            "// base::reflection::CVariable (its reflection functions are members, base/reflection/ReflectedAttributes.h)",
            "s32 base::reflection::CVariable::refl_Hash() { return -1; }",
            "struct base::reflection::CVariable::refl_Description : ClassDescription {",
            "    static constexpr u64 size = 0xb0;",
            "    static constexpr auto hash = &refl_Hash;",
            "    static constexpr auto type_of = &refl_TypeOf;",
            "};",
            "DREAD_REFLECTED_DESCRIPTOR(base::reflection::CVariable);",
        ])

class KeyValueClass(unittest.TestCase):
    def test_names(self):
        name = "base::reflection::CollectionTypeMapper<base::global::CRntSmallDictionary<base::global::CStrId,float>>" \
               "::TKeyElementConstIterator::value_type"
        self.assertEqual(gr.key_value_class(name)[0],
                         "base::reflection::ConstKeyElementValue<base::global::CRntSmallDictionary<base::global::CStrId, float>>")
        self.assertIsNone(gr.key_value_class(
            "base::reflection::CollectionTypeMapper<base::global::CArray<int,4>>::TKeyElementIterator::value_type"))
        self.assertIsNone(gr.key_value_class("CFoo::SBar"))


class TemplateValueNames(unittest.TestCase):
    def test_nested_member_types(self):
        name = "base::reflection::CollectionTypeMapper<base::global::CRntVector<GUI::CDisplayObjectTrack<float>::SKey>>" \
               "::TKeyElementIterator::value_type"
        cls, (_, decls, _) = gr.key_value_class(name)
        self.assertEqual(cls, "base::reflection::KeyElementValue<base::global::CRntVector<GUI::CDisplayObjectTrack<float>::SKey>>")
        self.assertIn("namespace GUI { template <class> class CDisplayObjectTrack { public: struct SKey; }; }", decls)

    def test_value_templates(self):
        self.assertEqual(gr.value_template_class("CGameLink<CActor>")[0], "CGameLink<CActor>")
        self.assertIsNone(gr.value_template_class("CActor"))
        self.assertEqual(gr.template_value_kind("CGameLink<CActor>"), "class_values")

    def test_value_members_are_not_types(self):
        self.assertIsNone(gr.key_value_class(
            "base::reflection::CollectionTypeMapper<base::global::CArray<CActorLayer, EnumClass<EActorLayer>::Count, EActorLayer>>"
            "::TKeyElementIterator::value_type"))


class TypeObjectsByType(unittest.TestCase):
    def test_rewrites_uses_and_declares(self):
        text = "\n".join(['#include "base/reflection/CClass.h"', "extern base::reflection::CType g_unk_7101d4d5d0;",
                          "void f() { use(&g_unk_7101d4d5d0); }"])
        out = gr.type_objects_by_type(text, {"g_unk_7101d4d5d0": ("enum", "base::animation::EBlendFunction")})
        self.assertNotIn("extern base::reflection::CType g_unk_7101d4d5d0;", out)
        self.assertIn("use(&base::reflection::TypeObject<base::animation::EBlendFunction>::object)", out)
        self.assertIn('template <> base::reflection::CType base::reflection::TypeObject<base::animation::EBlendFunction>::object '
                      'asm("g_unk_7101d4d5d0");', out)

    def test_other_declarations_stay(self):
        text = "extern u8 g_unk_7101d4d5d0[0x10];\nvoid f() { use(g_unk_7101d4d5d0); }"
        self.assertEqual(gr.type_objects_by_type(text, {"g_unk_7101d4d5d0": ("enum", "E")}), text)

    def test_layouts_keep_their_type_in_place(self):
        text = "\n".join(['#include "a.h"', "struct UnkEnumType;", "extern UnkEnumType g_unk_7101d4d5d0;",
                          "void f() { use(&g_unk_7101d4d5d0); }"])
        out = gr.type_objects_by_type(text, {"g_unk_7101d4d5d0": ("enum", "a::E")}, layouts=True).split("\n")
        self.assertEqual(out, ['#include "a.h"', '#include "base/reflection/TypeObject.h"', "struct UnkEnumType;",
                               "namespace a { enum class E : u32; }",
                               'template <> UnkEnumType base::reflection::TypeObject<a::E, UnkEnumType>::object '
                               'asm("g_unk_7101d4d5d0");',
                               "void f() { use(&base::reflection::TypeObject<a::E, UnkEnumType>::object); }"])

    def test_twice_is_once(self):
        text = "\n".join(['#include "a.h"', "extern UnkEnumType g_unk_7101d4d5d0;", "extern base::reflection::CType g_unk_7101d4d5e0;",
                          "void f() { use(&g_unk_7101d4d5d0, &g_unk_7101d4d5e0); }"])
        objects = {"g_unk_7101d4d5d0": ("enum", "a::E"), "g_unk_7101d4d5e0": ("enum", "a::F")}
        once = gr.type_objects_by_type(text, objects, layouts=True)
        self.assertEqual(gr.type_objects_by_type(once, objects, layouts=True), once)

    def test_layouts_drop_a_trailing_comment(self):
        text = "extern UnkReflType g_unk_7101d4d5d0;  // a::E\nvoid f() { use(&g_unk_7101d4d5d0); }"
        out = gr.type_objects_by_type(text, {"g_unk_7101d4d5d0": ("enum", "a::E")}, layouts=True)
        self.assertIn('template <> UnkReflType base::reflection::TypeObject<a::E, UnkReflType>::object asm("g_unk_7101d4d5d0");', out)
        self.assertNotIn("// a::E", out)

    def test_builtin_needs_no_declaration(self):
        text = "extern base::reflection::CType g_unk_7101d5af48;\nvoid f() { use(&g_unk_7101d5af48); }"
        out = gr.type_objects_by_type(text, {"g_unk_7101d5af48": ("builtin", "void")})
        self.assertEqual(out.split("\n"), ['#include "base/reflection/TypeObject.h"',
                                            'template <> base::reflection::CType base::reflection::TypeObject<void>::object '
                                            'asm("g_unk_7101d5af48");',
                                            "void f() { use(&base::reflection::TypeObject<void>::object); }"])

    def test_links_declared_once(self):
        text = ("extern base::reflection::CType g_unk_717269bb48;\nextern base::reflection::CType g_unk_71727b6270;\n"
                "void f() { use(&g_unk_717269bb48, &g_unk_71727b6270); }")
        out = gr.type_objects_by_type(text, {"g_unk_717269bb48": ("link", "CGameLink<CActor>"),
                                             "g_unk_71727b6270": ("link", "CGameLink<CEntity>")}).split("\n")
        self.assertEqual(out.count("template <class T> struct CGameLink;"), 1)
        self.assertIn("class CActor;", out)
        self.assertIn("class CEntity;", out)
        self.assertEqual(out[-1], "void f() { use(&base::reflection::TypeObject<CGameLink<CActor>>::object, "
                                  "&base::reflection::TypeObject<CGameLink<CEntity>>::object); }")

    def test_collection_declares_its_names(self):
        t = "base::global::CRntVector<base::global::CStrId>"
        text = "extern base::reflection::CType g_unk_7101d5c998;\nvoid f() { use(&g_unk_7101d5c998); }"
        out = gr.type_objects_by_type(text, {"g_unk_7101d5c998": ("collection", t)}).split("\n")
        self.assertIn("namespace base::global { class CStrId; }", out)
        self.assertIn("namespace base::global { template <class> class CRntVector; }", out)
        self.assertEqual(out[-1], f"void f() {{ use(&base::reflection::TypeObject<{t}>::object); }}")

    def test_built_declares_its_names(self):
        text = "extern base::reflection::CType g_unk_71726a07a0;\nvoid f() { use(&g_unk_71726a07a0); }"
        out = gr.type_objects_by_type(text, {"g_unk_71726a07a0": ("built", "CActorLayer")}).split("\n")
        self.assertIn("class CActorLayer;", out)
        self.assertEqual(out[-1], "void f() { use(&base::reflection::TypeObject<CActorLayer>::object); }")

    def test_one_colliding_built_name_keeps_only_its_address(self):
        text = ("extern base::reflection::CType g_unk_71726a07a0;\nextern base::reflection::CType g_unk_71726a07b0;\n"
                "void f() { use(&g_unk_71726a07a0); use(&g_unk_71726a07b0); }")
        built = {"g_unk_71726a07a0": ("built", "CActorLayer"), "g_unk_71726a07b0": ("built", "Bad")}
        tiers = [built, {}, {}]
        out = gr.type_objects_in_tiers(text, tiers, built, lambda t: "class Bad;" not in t)
        self.assertIn("TypeObject<CActorLayer>::object", out)
        self.assertIn("g_unk_71726a07b0", out)

    def test_widest_tier_wins_when_it_builds(self):
        text = "extern base::reflection::CType g_unk_71726a07a0;\nvoid f() { use(&g_unk_71726a07a0); }"
        built = {"g_unk_71726a07a0": ("built", "CActorLayer")}
        calls = []
        out = gr.type_objects_in_tiers(text, [built, {}, {}], built, lambda t: calls.append(t) or True)
        self.assertEqual(len(calls), 1)
        self.assertIn("TypeObject<CActorLayer>::object", out)

    def test_unnamed_type_objects_are_read_from_the_texts(self):
        texts = ["extern base::reflection::CType g_unk_7100000010;\nextern CType g_unk_7100000020;",
                 "extern base::reflection::CType g_unk_7100000030;"]
        with mock.patch("gen_fields.built_objects", return_value={0x7100000010: "A::B", 0x7100000020: "not a type!"}) as built:
            out = gr.built_type_objects("2.1.0", texts, {"g_unk_7100000030"})
        self.assertEqual(built.call_args[0][1], {0x7100000010, 0x7100000020})
        self.assertEqual(out, {"g_unk_7100000010": ("built", "A::B")})

    def test_layouts_off_leaves_them(self):
        text = "extern UnkEnumType g_unk_7101d4d5d0;\nvoid f() { use(&g_unk_7101d4d5d0); }"
        self.assertEqual(gr.type_objects_by_type(text, {"g_unk_7101d4d5d0": ("enum", "E")}), text)


class FunctionsInOneLine(unittest.TestCase):
    HEAD = ['    DREAD_REFLECTED_FUNCTION("_x_GetterFunction") {',
            '        fn->name.ReleaseAndTake(base::global::CStrId("_x_GetterFunction", true));',
            "        fn->return_type = &base::reflection::PointerType<A<B, C>>::Get();",
            "        fn->returns_reference = true;",
            "        fn->returns_const = true;",
            "        fn->invoker_data = nullptr;",
            "        fn->invoker = &fn_7101049fa8;"]

    def test_description_alone_is_one_line(self):
        out = gr.functions_in_one_line("\n".join(self.HEAD + ["    }", ""]))
        self.assertIn('    DREAD_REFLECTED_FUNCTION_OF("_x_GetterFunction", (&base::reflection::PointerType<A<B, C>>::Get()), '
                      "ByConstReference, fn_7101049fa8);", out)
        self.assertNotIn("returns_", out)

    def test_block_keeps_the_rest(self):
        out = gr.functions_in_one_line("\n".join(self.HEAD + ["        fn_7100601f24(fn);", "    }", ""]))
        self.assertIn('        DREAD_REFLECTED_FUNCTION_DESCRIPTION("_x_GetterFunction", '
                      "(&base::reflection::PointerType<A<B, C>>::Get()), ByConstReference, fn_7101049fa8);\n"
                      "        fn_7100601f24(fn);", out)

    def initialiser(self, reference: str, const: str) -> str:
        return "\n".join(["void fn_7100026684(CFunction* fn, const char* name) {",
                          "    fn->name.ReleaseAndTake(base::global::CStrId(name, true));",
                          "    fn->return_type = &g_unk_7101d5af48;",
                          f"    fn->returns_reference = {reference};", f"    fn->returns_const = {const};",
                          "    fn->invoker_data = nullptr;",
                          "    fn->invoker = &fn_7100027268;", "}", ""])

    def test_initialiser(self):
        self.assertIn("    DREAD_REFLECTED_FUNCTION_DESCRIPTION(name, &g_unk_7101d5af48, ByValue, fn_7100027268);",
                      gr.functions_in_one_line(self.initialiser("false", "false")))

    def test_each_pair_of_flags_has_its_word(self):
        for reference, const, word in (("false", "false", "ByValue"), ("true", "false", "ByReference"),
                                       ("false", "true", "ByConstValue"), ("true", "true", "ByConstReference")):
            self.assertIn(f"&g_unk_7101d5af48, {word}, fn_7100027268);",
                          gr.functions_in_one_line(self.initialiser(reference, const)))

    def test_a_flag_that_is_not_a_bool_is_left(self):
        # The registration macro takes a word for two bools; anything else stays as its statements.
        text = self.initialiser("2", "false")
        self.assertEqual(gr.functions_in_one_line(text), text)

    def test_the_header_defines_every_word(self):
        # The words the generator writes are the constants the macro's header declares, with the same flags.
        header = (gr.ROOT / "include" / "base" / "reflection" / "ReflectedFields.h").read_text(encoding="utf-8")
        for (reference, const), word in refl_attrs.RESULT_WORDS.items():
            self.assertIn(f"inline constexpr ResultPassing {word}{{{str(reference).lower()}, {str(const).lower()}}};",
                          header)


class TypedKeysByName(unittest.TestCase):
    def test_key_and_declaration(self):
        keys = {"fn_710000bf80": ("Persistence", "T<E>::object")}
        text = "const base::reflection::AttributeKey& fn_710000bf80();\nf->attrs.Add<s32>(fn_710000bf80(), &T<E>::object, 0);"
        out = gr.typed_keys_by_name(text, keys)
        self.assertIn("f->attrs.Add<s32>(base::reflection::attr::Persistence(), 0);", out)
        self.assertNotIn("fn_710000bf80", out)

    def test_declaration_goes_when_the_field_macros_named_the_key(self):
        # the one-line field form already wrote the use by name: only the address-named declaration is left
        keys = {"fn_710000bf80": ("Persistence", "T<E>::object")}
        decl = "const base::reflection::AttributeKey& fn_710000bf80();"
        use = '    DREAD_REFLECTED_FIELD(f32, "fA", 0x8, (Persistence, 0));'
        self.assertEqual(gr.typed_keys_by_name(chr(10).join([decl, use]), keys), use)

    def test_declaration_stays_while_something_names_the_getter(self):
        keys = {"fn_710000bf80": ("Persistence", "T<E>::object")}
        text = "const base::reflection::AttributeKey& fn_710000bf80();\ng(fn_710000bf80());"
        self.assertEqual(gr.typed_keys_by_name(text, keys), text)


class TypedAttributeKeys(unittest.TestCase):
    def test_header_names_map_to_the_getters_addresses(self):
        # ReflectedFields.h names a typed key's getter <Name>Key; the map is by its address
        keys = gr.typed_attribute_keys()
        self.assertEqual({fn: name for fn, (name, _) in keys.items()},
                         {f"fn_{a:x}": gr.refl_attrs.ATTRIBUTE_NAMES[a] for a in gr.refl_attrs.TYPED_KEYS})
        self.assertEqual(keys["fn_710000bf80"][0], "Persistence")
        self.assertEqual(keys["fn_71000923a0"][0], "EditorModeDataFlow")
        self.assertTrue(all(obj.startswith("g_type_") for _, obj in keys.values()))



class RegistryInclude(unittest.TestCase):
    def test_added_only_where_called(self):
        inc = '#include "base/tunable/CTunableManager.h"'
        calls = '#include "a.h"\nvoid f() { g(base::tunable::TunableManager()); }'
        self.assertEqual(gr.with_registry_include(calls).split(chr(10))[:2], ['#include "a.h"', inc])
        self.assertEqual(gr.with_registry_include(gr.with_registry_include(calls)).count(inc), 1)
        self.assertEqual(gr.with_registry_include('#include "a.h"\nvoid f();'), '#include "a.h"\nvoid f();')
        # the manager's own reflection functions are in a namespace of its name, which the class would clash with
        own = '#include "a.h"\nnamespace base::tunable::CTunableManager {\n}  // namespace base::tunable::CTunableManager'
        self.assertEqual(gr.with_registry_include(own), own)
        self.assertIn(inc, gr.with_registry_include('#include "a.h"\nvoid f(base::tunable::CTunableManager* manager);'))


class FormHeader(unittest.TestCase):
    """The opening comment says the form the file's classes have (declared, namespace or both)."""

    @staticmethod
    def file(*uses):
        return "\n".join(["// Generated by tools/gen_reflection.py from main; regenerate rather than edit.",
                          "// Reflection descriptors for one original translation unit (2 types):",
                          *gr.READABLE_HEADER, '#include "base/reflection/ReflectedClass.h"', "", *uses])

    def test_declared_files_say_static_members(self):
        text = self.file("DREAD_REFLECTED_DECLARED_CLASS(CA, CB);", "DREAD_REFLECTED_DECLARED_ROOT_CLASS(CC);")
        new = gr.with_form_header(text)
        self.assertEqual(new.split(chr(10))[2:2 + len(gr.DECLARED_HEADER)], gr.DECLARED_HEADER)
        self.assertNotIn("namespace of its name", new)
        self.assertIn("static members", new)
        # refl_GetDynamicClass, which every declared source defines, is virtual, and the comment says so
        self.assertIn("refl_GetDynamicClass, where the source defines it, is a\n// virtual member", new)
        # the slot it fills, not a base class the declared classes do not have
        self.assertIn("the class getter in slot 0 of the virtual table its root class declares", new)
        self.assertNotIn("ReflectedObject", new)

    def test_namespace_files_keep_the_namespace_comment(self):
        for use in ("DREAD_REFLECTED_CLASS(CA, CB);", "DREAD_REFLECTED_ROOT_CLASS(CA);",
                    "DREAD_REFLECTED_CLASS_INLINE_NAME(CA, CB)", "DREAD_REFLECTED_CLASS_WITH_DECLARED_PARENT(CA, CB);"):
            text = self.file(use)
            self.assertEqual(gr.with_form_header(text), text)
            self.assertIn("namespace of its name", text)

    def test_mixed_files_name_both_forms(self):
        text = self.file("DREAD_REFLECTED_DECLARED_CLASS(CA, CB);", "DREAD_REFLECTED_CLASS(CC, CB);")
        new = gr.with_form_header(text)
        self.assertEqual(new.split(chr(10))[2:2 + len(gr.MIXED_HEADER)], gr.MIXED_HEADER)
        self.assertIn("(static, but for a virtual refl_GetDynamicClass", new)
        self.assertIn("namespace of its name", new)
        self.assertNotIn("ReflectedObject", new)

    def test_other_headers_are_left_alone(self):
        text = "// Generated\n// something else\nDREAD_REFLECTED_DECLARED_CLASS(CA, CB);"
        self.assertEqual(gr.with_form_header(text), text)

    def test_idempotent(self):
        text = gr.with_form_header(self.file("DREAD_REFLECTED_DECLARED_CLASS(CA, CB);"))
        self.assertEqual(gr.with_form_header(text), text)


class EnumeratorDefaults(unittest.TestCase):
    """An enum field's default value is written as its enumerator where exactly one has that value."""

    ENUMS = {("CA", "eMode"): ("EMode", {0: "Off", 1: "On", 0x7FFFFFFF: "Invalid"}),
             ("CA", "eKind"): ("CA::EKind", {0: "None"})}

    @staticmethod
    def line(enum, member, value, cls="CA"):
        return (f'    DREAD_REFLECTED_FIELD_OF("{enum}", "{member}", offsetof({cls}, {member}), (DefaultValue, {value}), '
                f'(Description, "x"));')

    def test_the_enumerator_of_that_value(self):
        new = gr.with_enumerator_defaults(self.line("EMode", "eMode", 2147483647), self.ENUMS)
        self.assertEqual(new, self.line("EMode", "eMode", "EMode::Invalid"))
        self.assertEqual(gr.with_enumerator_defaults(self.line("CA::EKind", "eKind", 0), self.ENUMS),
                         self.line("CA::EKind", "eKind", "CA::EKind::None"))

    def test_otherwise_the_number_stays(self):
        for text in (self.line("EMode", "eMode", 5),              # no enumerator has the value
                     self.line("EMode", "eOther", 1),             # a member with no visible enumerators
                     self.line("EMode", "eMode", 1, cls="CB"),    # another class's member
                     self.line("EOther", "eMode", 1)):            # a type the member does not have
            self.assertEqual(gr.with_enumerator_defaults(text, self.ENUMS), text)
        other_key = '    DREAD_REFLECTED_FIELD_OF("EMode", "eMode", offsetof(CA, eMode), (MinValue, 1));'
        self.assertEqual(gr.with_enumerator_defaults(other_key, self.ENUMS), other_key)

    def test_a_class_in_a_namespace_named_in_its_own_function(self):
        enums = {("ns::CA", "eMode"): ("EMode", {1: "On"})}
        line = self.line("EMode", "eMode", 1)
        head = "void ns::CA::refl_AddFields(CClass* cls) {\n"
        self.assertEqual(gr.with_enumerator_defaults(head + line + "\n}", enums),
                         head + self.line("EMode", "eMode", "EMode::On") + "\n}")
        self.assertEqual(gr.with_enumerator_defaults(line, enums), line)  # outside any refl_AddFields
        other = "void ns::CB::refl_AddFields(CClass* cls) {\n" + line + "\n}"
        self.assertEqual(gr.with_enumerator_defaults(other, enums), other)  # another class's function

    def test_negative_values_are_their_32_bits(self):
        enums = {("CA", "eMode"): ("EMode", {0xFFFFFFFF: "Invalid"})}
        self.assertEqual(gr.with_enumerator_defaults(self.line("EMode", "eMode", -1), enums),
                         self.line("EMode", "eMode", "EMode::Invalid"))

    def test_a_shared_value_has_no_enumerator(self):
        values = {"EMode": [("A", 0), ("B", 0), ("C", 1)]}
        with mock.patch("gen_classes.enum_values", return_value=values), \
                mock.patch("gen_classes.tables", return_value=({}, {"CA": [(0x10, "eMode", "EMode")]})), \
                mock.patch.object(gr, "declared_chains", return_value=({"CA": "reflected/CA.h"}, {})), \
                mock.patch("gen_classes.declared_nested", return_value={}), \
                mock.patch("gen_classes.top_level_enums", return_value={"EMode": "s32"}):
            self.assertEqual(gr.enumerator_defaults(), {("CA", "eMode"): ("EMode", {1: "C"})})


class StrIdInlineInclude(unittest.TestCase):
    """base/global/StrIdInline.h goes only into the files that call a string-id constructor it defines."""

    def test_added_where_the_tag_is_built(self):
        inc = gr.STRID_INLINE_INCLUDE
        calls = '#include "a.h"\nauto v = CStrId(base::global::StrIdInline{}, "x", true);'
        self.assertEqual(gr.with_strid_inline_include(calls).split(chr(10))[:2], ['#include "a.h"', inc])
        self.assertEqual(gr.with_strid_inline_include(gr.with_strid_inline_include(calls)).count(inc), 1)

    def test_added_where_a_class_macro_inlines_the_name(self):
        for macro in ("DREAD_REFLECTED_CLASS_INLINE_NAME(base::file::CDeviceQueue, base::file::IDevice)",
                      'DREAD_REFL_ROOT_CLASS_GETTER_INLINE_NAME(7100000100, 7100000200, "X", 7100000300, 7100000400);'):
            self.assertIn(gr.STRID_INLINE_INCLUDE, gr.with_strid_inline_include('#include "a.h"\n' + macro))

    def test_not_added_elsewhere(self):
        for text in ('#include "a.h"\nDREAD_REFLECTED_CLASS(CActor, CObject)\nauto v = CStrId("x", true);',
                     '#include "a.h"\n// the name is inlined (base::global::StrIdInline) in DREAD_REFLECTED_CLASS_INLINE_NAME(T)'):
            self.assertEqual(gr.with_strid_inline_include(text), text)

    def test_the_final_pass_adds_both(self):
        text = '#include "a.h"\nvoid f() { g(base::tunable::TunableManager(), CStrId(base::global::StrIdInline{}, "", 0)); }'
        lines = gr.with_final_includes(text).split(chr(10))
        self.assertIn(gr.STRID_INLINE_INCLUDE, lines)
        self.assertIn('#include "base/tunable/CTunableManager.h"', lines)


class ResTypeInclude(unittest.TestCase):
    """base/UnkResType.h goes into the files whose default values read a resource type's extensions (one linker name,
    one type: the hand-written headers declare those globals as UnkResType; issue #1169)."""

    def test_added_where_a_resource_type_is_declared(self):
        text = '#include "a.h"\nextern const UnkResType g_unk_7101d676d8;\nauto v = CStrId(g_unk_7101d676d8.extensions[0]);'
        self.assertIn(refl_attrs.RES_TYPE_INCLUDE, gr.with_final_includes(text).split(chr(10)))

    def test_not_added_elsewhere(self):
        text = '#include "a.h"\nextern CStrId* g_unk_7101000020[];'
        self.assertEqual(gr.with_res_type_include(text), text)


class Baseline(unittest.TestCase):
    """A plain run fails when the committed sources do not compile, instead of rewriting the tree into fallback
    forms (the 1,911-file rewrite of issue #1169)."""

    def test_fails_when_a_committed_source_does_not_compile(self):
        failed = mock.Mock(returncode=1, stderr="error: x")
        with mock.patch.object(gr, "OUT", gr.ROOT / "src" / "reflection"), \
                mock.patch.object(gr.subprocess, "run", return_value=failed):
            with self.assertRaises(SystemExit):
                gr.baseline_compiles(sample=1)

    def test_passes_when_they_compile(self):
        ok = mock.Mock(returncode=0, stderr="")
        with mock.patch.object(gr.subprocess, "run", return_value=ok) as run:
            gr.baseline_compiles(sample=2)
        self.assertLessEqual(run.call_count, 2)


class WorktreeScratch(unittest.TestCase):
    """Generators compile trial sources in a scratch folder of the checkout's own (build/ is a shared junction)."""

    def test_two_checkouts_get_two_folders(self):
        from pathlib import Path
        from dread.paths import worktree_scratch
        a = worktree_scratch("reflection_ptrs", Path("C:/repos/one"))
        b = worktree_scratch("reflection_ptrs", Path("C:/repos/two"))
        self.assertNotEqual(a, b)
        self.assertEqual(a.parent, Path("C:/repos/one/build/reflection_ptrs"))
        self.assertEqual(a, worktree_scratch("reflection_ptrs", Path("C:/repos/one")))


class ClassStatics(unittest.TestCase):
    TEXT = "\n".join([
        "extern bool g_unk_7100000010;",
        "extern base::tunable::CTunable g_unk_7100000020;",
        "base::tunable::CTunable* fn_7100000030" + gr.TUNABLE_REGISTER_ARGS + ";",
        "namespace A::CTunableA {",
        "void refl_AddFields(CClass* cls) {",
        "    if (g_unk_7100000010)",
        "        return;",
        "    g_unk_7100000010 = true;",
        '    fn_7100000030(base::tunable::TunableManager(), &g_unk_7100000020, "A");',
        "}",
        "}  // namespace A::CTunableA"])

    NAMES = {0x7100000010: "A::CTunableA::fields_added", 0x7100000020: "g_tunable_a"}

    def test_named_in_the_class_namespace(self):
        out = gr.class_statics_by_name(self.TEXT, names=self.NAMES).split("\n")
        self.assertEqual(out[0], "namespace A::CTunableA { extern bool fields_added; }")
        self.assertEqual(out[1], "extern base::tunable::CTunable g_tunable_a;")
        self.assertEqual(out[2], "namespace A::CTunableA { base::tunable::CTunable* refl_RegisterTunable("
                                 "base::tunable::CTunableManager* manager, base::tunable::CTunable* tunable, "
                                 "const char* category); }")
        self.assertEqual(out[5:8], ["    if (fields_added)", "        return;", "    fields_added = true;"])
        self.assertEqual(out[8], '    refl_RegisterTunable(base::tunable::TunableManager(), &g_tunable_a, "A");')
        self.assertEqual(gr.class_statics_by_name("\n".join(out), names=self.NAMES), "\n".join(out))

    def test_what_the_map_does_not_name_or_another_class_uses_keeps_the_address(self):
        text = self.TEXT + "\nvoid f() { fn_7100000030(nullptr, nullptr, nullptr); }"
        out = gr.class_statics_by_name(text, names={0x7100000010: "B::fields_added"})
        self.assertEqual(out, text)


class LocalPointersByType(unittest.TestCase):
    SLOTS = ["construct", "copy_construct", "move_construct", "destroy", "copy_assign", "move_assign", "equals",
             "hash", "type_of", "get", "set", "increment"]

    def block(self, init: int, getter: int, name: str, first: int) -> list[str]:
        import gen_types
        body = ["    static constexpr u64 size = 0x8;", "    static constexpr bool owned = false;",
                *(f"    static constexpr SlotFn {s} = &fn_{first + 4 * i:x};" for i, s in enumerate(self.SLOTS)),
                "    static const CType* pointee() { return CFoo::refl_GetClass(); }"]
        return gen_types.emit(getter, name, init, body)

    def text(self, *blocks: list[str], include: bool = True) -> str:
        decls = [f"void fn_{0x7100001000 + 4 * i:x}();" for i in range(len(self.SLOTS))]
        head = ['#include "base/reflection/CPointerType.h"', *(['#include "reflected/CFoo.h"'] if include else []),
                "DREAD_REFLECTED_DECLARED_ROOT_CLASS(CFoo);"]
        return "\n".join(head + decls + [line for b in blocks for line in b]) + "\n"

    HEADERS = {"CFoo": "reflected/CFoo.h"}
    KEYED = {0x7100000200: ("CFoo*", "CFoo*")}

    def test_keyed_by_type_with_value_operations(self):
        text = self.text(self.block(0x7100000100, 0x7100000200, "CFoo*", 0x7100001000))
        out, done = gr.local_pointers_by_type(text, self.KEYED, self.HEADERS)
        self.assertEqual(done, {0x7100000200})
        self.assertNotIn("UnkRefl_fn_", out)
        self.assertIn("template const base::reflection::CType* base::reflection::PointerType<CFoo*>::Get();", out)
        self.assertIn("template base::reflection::CPointerType::CPointerType(const base::global::CStrId&, CFoo**, void*);",
                      out)
        self.assertIn("struct base::reflection::PointerTypeDescription<CFoo*> : "
                      "base::reflection::ValueOpsDescription<CFoo*> {", out)
        self.assertIn("const base::reflection::CType& base::reflection::ValueOps<CFoo*>::TypeOf(const void*) "
                      "{ return *base::reflection::PointerType<CFoo*>::Get(); }", out)
        self.assertIn('#include "base/reflection/ValueOps.h"', out)
        # the class is the file's own: no second declaration of it; the size comes from the type
        self.assertNotIn("class CFoo;", out)
        self.assertNotIn("size", out)
        # the nine value operations' slots and their declarations go; the pointer's own three stay by address
        self.assertNotIn("fn_7100001000", out)
        self.assertNotIn("fn_7100001020", out)
        self.assertIn("    static constexpr SlotFn get = &fn_7100001024;", out)
        self.assertIn("void fn_7100001024();", out)
        self.assertIn("    static const CType* pointee() { return CFoo::refl_GetClass(); }", out)

    def test_a_class_the_text_does_not_include_keeps_the_address_form(self):
        text = self.text(self.block(0x7100000100, 0x7100000200, "CFoo*", 0x7100001000), include=False)
        self.assertEqual(gr.local_pointers_by_type(text, self.KEYED, self.HEADERS), (text, set()))
        text = self.text(self.block(0x7100000100, 0x7100000200, "CFoo*", 0x7100001000))
        self.assertEqual(gr.local_pointers_by_type(text, self.KEYED, {}), (text, set()))

    def test_only_the_types_asked_for(self):
        text = self.text(self.block(0x7100000100, 0x7100000200, "CFoo*", 0x7100001000),
                         self.block(0x7100000300, 0x7100000400, "std::unique_ptr<CFoo>", 0x7100001000))
        out, done = gr.local_pointers_by_type(text, self.KEYED, self.HEADERS)
        self.assertEqual(done, {0x7100000200})
        self.assertIn("struct base::reflection::PointerTypeGetter<UnkRefl_fn_7100000400> {", out)
        # a slot the other type still names keeps its declaration
        self.assertIn("void fn_7100001000();", out)

    def test_element_iterator_includes_its_collection(self):
        name = "base::reflection::CollectionTypeMapper<base::global::CRntVector<CFoo>>::TElementIterator"
        text = self.text(self.block(0x7100000100, 0x7100000200, name, 0x7100001000))
        out, done = gr.local_pointers_by_type(text, {0x7100000200: (name, name)}, self.HEADERS)
        self.assertEqual(done, {0x7100000200})
        self.assertIn('#include "base/global/CRntVector.h"', out)
        self.assertIn('#include "base/reflection/CollectionTypeMapper.h"', out)
        self.assertNotIn("template <class> class CRntVector;", out)
        self.assertIn(f"template const base::reflection::CType* base::reflection::PointerType<{name}>::Get();", out)


STP_FRAME, MOV_FRAME, LDP_FRAME = 0xA9BF7BFD, 0x910003FD, 0xA8C17BFD


def dynamic_class(pc: int, getter: int, descriptor: int) -> bytes:
    """`return refl_GetClass();` in the getter's unit: the call, then the descriptor's address."""
    return words(STP_FRAME, MOV_FRAME, bl(pc + 8, getter), adrp(0, pc + 12, descriptor),
                 add(0, 0, descriptor & 0xFFF), LDP_FRAME, RET)


class HandWrittenGetter(unittest.TestCase):
    def block(self, name, dynamic=True):
        return (f"// {name}\nvoid {name}::refl_AddFields(CClass*) {{}}\n"
                f"bool {name}::refl_Equals(const void*, const void*) {{ return false; }}\n"
                f"struct {name}::refl_Description : ClassDescription {{\n    static constexpr u64 size = 8;\n}};\n"
                f"DREAD_REFLECTED_DECLARED_CLASS({name}, CBase);\n"
                + (f"const base::reflection::CClass* {name}::refl_GetDynamicClass() const {{ return refl_GetClass(); }}\n"
                   if dynamic else ""))

    PADDING = ("// Statics of this TU that aren't reconstructed: padding.\nnamespace {\nalignas(8) char unk_statics_0[0x20];\n"
               "}  // namespace\nvoid refl_UnkStaticsUse(void** out) {\n    out[0] = unk_statics_0;\n}\n")

    def test_only_its_description_and_getters_go(self):
        text = self.PADDING + self.block("CA") + self.block("ns::CB", False)
        out = gr.without_hand_written(text, {"CA"})
        self.assertEqual(out, self.PADDING + "// CA: its description and getters are in its unit's hand-written source\n"
                         "void CA::refl_AddFields(CClass*) {}\n"
                         "bool CA::refl_Equals(const void*, const void*) { return false; }\n" + self.block("ns::CB", False))
        self.assertEqual(gr.without_hand_written(text, {"B", "ns::C", "CBase"}), text)

    def test_the_padding_goes_with_the_last_getter(self):
        out = gr.without_hand_written(self.PADDING + self.block("CA") + self.block("ns::CB", False), {"CA", "ns::CB"})
        self.assertNotIn("unk_statics", out)
        self.assertNotIn("DREAD_REFLECTED_DECLARED_CLASS", out)
        self.assertEqual(out.count("refl_Equals("), 2)


class DynamicClass(unittest.TestCase):
    GETTER, OTHER_GETTER = 0x7100000100, 0x7100000200
    DESC, OTHER_DESC = 0x7101000138, 0x7101000270
    DESCRIPTORS = {GETTER: ("CFoo", DESC), OTHER_GETTER: ("CBar", OTHER_DESC)}

    def test_named_from_the_getter_it_calls(self):
        orig = FakeOriginal({0x7100000400: dynamic_class(0x7100000400, self.GETTER, self.DESC)})
        self.assertEqual(gr.dynamic_class_names(orig, self.DESCRIPTORS),
                         {0x7100000400: "CFoo::refl_GetDynamicClass"})

    def test_another_class_descriptor_or_an_unknown_callee_is_not(self):
        orig = FakeOriginal({0x7100000400: dynamic_class(0x7100000400, self.GETTER, self.OTHER_DESC),
                             0x7100000500: dynamic_class(0x7100000500, 0x7100000300, self.DESC)})
        self.assertEqual(gr.dynamic_class_names(orig, self.DESCRIPTORS), {})

    def test_two_candidates_name_neither_unless_one_is_named(self):
        """A class's refl_TypeOf can have the same code: one already named leaves the other."""
        orig = FakeOriginal({0x7100000400: dynamic_class(0x7100000400, self.GETTER, self.DESC),
                             0x7100000500: dynamic_class(0x7100000500, self.GETTER, self.DESC)})
        self.assertEqual(gr.dynamic_class_names(orig, self.DESCRIPTORS), {})
        self.assertEqual(gr.dynamic_class_names(orig, self.DESCRIPTORS, {0x7100000500}),
                         {0x7100000400: "CFoo::refl_GetDynamicClass"})

    def test_defined_after_a_declared_getter(self):
        text = ("DREAD_REFLECTED_DECLARED_CLASS(CFoo, CBase);\n"
                "DREAD_REFLECTED_DECLARED_ROOT_CLASS(CBase);\n"
                "DREAD_REFLECTED_CLASS(CBar, CBase);\n")
        out = gr.with_dynamic_class_overrides(text, frozenset({"CFoo", "CBar"}))
        self.assertEqual(out, "DREAD_REFLECTED_DECLARED_CLASS(CFoo, CBase);\n"
                              "const base::reflection::CClass* CFoo::refl_GetDynamicClass() const "
                              "{ return refl_GetClass(); }\n"
                              "DREAD_REFLECTED_DECLARED_ROOT_CLASS(CBase);\n"
                              "DREAD_REFLECTED_CLASS(CBar, CBase);\n")
        self.assertEqual(gr.with_dynamic_class_overrides(out, frozenset({"CFoo", "CBar"})), out)


if __name__ == "__main__":
    unittest.main()
