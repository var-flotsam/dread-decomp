"""tools/refl_attrs.py's value rendering, statement forms and parse() on hand-written event
sequences (events() is replaced, so no code is disassembled and no game data is read)."""

import struct
import unittest
from unittest import mock

from tools.tests import _path  # noqa: F401
import refl_attrs as ra
from refl_attrs import Event

ADDR = 0x7100AB0000
KEY = 0x7100AAAA00
BOOL_T = 0x710000D228
U32_T = 0x7100005178


def bl(target: int, **regs) -> Event:
    return Event("bl", target=target, regs=regs)


def val(*value) -> Event:
    return Event("value", value=tuple(value))


def run_parse(evs: list[Event], class_getters: set[int] = frozenset()):
    with mock.patch.object(ra, "events", return_value=evs):
        return ra.parse(None, ADDR, set(class_getters))


def bits(f: float) -> int:
    return struct.unpack("<I", struct.pack("<f", f))[0]


class Literals(unittest.TestCase):
    def test_c_string_escapes(self):
        self.assertEqual(ra.c_string('a"b\\c'), r'"a\"b\\c"')
        self.assertEqual(ra.c_string("\né"), r'"\012\303\251"')

    def test_f32_shortest_round_trip(self):
        for f in (1.0, 0.1, -2.5, 1e-45, 3.4028234663852886e38, 0.0):
            lit = ra.f32_literal(bits(f))
            self.assertTrue(lit.endswith("f"), lit)
            self.assertEqual(bits(float(lit[:-1])), bits(f), lit)
        self.assertEqual(ra.f32_literal(bits(0.1)), "0.1f")
        self.assertEqual(ra.f32_literal(0x80000000), "-0.0f")

    def test_f32_not_finite(self):
        self.assertIsNone(ra.f32_literal(0x7F800000))
        self.assertIsNone(ra.f32_literal(0x7FC00000))

    def test_signed(self):
        self.assertEqual(ra.signed(0xFF, 1), -1)
        self.assertEqual(ra.signed(0x7F, 1), 127)
        self.assertEqual(ra.signed(0xFFFFFFFE, 4), -2)
        self.assertEqual(ra.signed(0x1_0000_0005, 4), 5)


class IndexExpr(unittest.TestCase):
    def test_forms(self):
        self.assertEqual(ra.index_expr(("imm", 2**64 - 1)), "-1")
        self.assertEqual(ra.index_expr(("count", -3)), "cls->m_functions.size() - 3")
        self.assertIsNone(ra.index_expr(("count", 0)))
        self.assertIsNone(ra.index_expr(("imm", 4)))
        self.assertIsNone(ra.index_expr(None))


class ValueExpr(unittest.TestCase):
    def test_scalars(self):
        self.assertEqual(ra.value_expr("bool", [("imm", 1, 1)]), "true")
        self.assertEqual(ra.value_expr("bool", [("imm", 0, 1)]), "false")
        self.assertIsNone(ra.value_expr("bool", [("imm", 2, 1)]))
        self.assertEqual(ra.value_expr("u32", [("imm", 0x1F, 4)]), "0x1fu")
        self.assertEqual(ra.value_expr("s32", [("imm", 0xFFFFFFFF, 4)]), "-1")
        self.assertEqual(ra.value_expr("f32", [("imm", bits(0.5), 4)]), "0.5f")
        self.assertEqual(ra.value_expr("f32", [("fimm", 2.0, 4)]), "2.0f")

    def test_strings_and_ids(self):
        self.assertEqual(ra.value_expr("const char*", [("str", "abc", 8)]), '"abc"')
        self.assertEqual(ra.value_expr("base::global::CStrId", [("global", 0x7101000010, 8)]),
                         "CStrId(g_unk_7101000010)")
        self.assertEqual(ra.value_expr("base::global::CStrId", [("gfield", (0x7101000020, 0x18), 8)]),
                         "CStrId(*g_unk_7101000020[3])")
        # a resource type's first file extension, read as the type's member (issue #1169)
        self.assertEqual(ra.value_expr("base::global::CStrId",
                                       [("gfield", (0x7101000020, ra.RES_TYPE_EXTENSIONS), 8)]),
                         "CStrId(g_unk_7101000020.extensions[0])")
        self.assertEqual(ra.value_expr("base::global::CName", [("imm", 0x1234, 8)]),
                         "base::global::CName(base::global::PrecomputedHash{}, 0x1234u)")
        self.assertEqual(ra.value_expr("base::global::CFilePathStrId", [("global", ra.GLOBAL_CFP, 8)]),
                         "base::global::CFilePathStrId(base::global::CFilePathStrId::Empty())")
        self.assertIsNone(ra.value_expr("base::global::CFilePathStrId", [("global", 0x7101000000, 8)]))

    def test_vectors(self):
        xy = bits(1.0) | (bits(2.0) << 32)
        self.assertEqual(ra.value_expr("base::math::CVector2D", [("imm", xy, 8)]),
                         "base::math::CVector2D{1.0f, 2.0f}")
        self.assertEqual(ra.value_expr("base::math::CVector3D", [("imm", xy, 8), ("imm", bits(3.0), 4)]),
                         "base::math::CVector3D{1.0f, 2.0f, 3.0f}")
        zw = bits(3.0) | (bits(-4.0) << 32)
        self.assertEqual(ra.value_expr("base::math::CVector4D", [("imm", xy, 8), ("imm", zw, 8)]),
                         "base::math::CVector4D{1.0f, 2.0f, 3.0f, -4.0f}")
        self.assertIsNone(ra.value_expr("base::math::CVector3D", [("imm", xy, 8)]))

    def test_ambiguous_stores(self):
        self.assertIsNone(ra.value_expr("u32", [("imm", 1, 4), ("imm", 2, 4)]))
        self.assertIsNone(ra.value_expr("u32", [("imm", 1, 8)]))


FN_STMT = ["    if (CFunction* fn = AddReflectedFunction(cls, CStrId(\"Get\", true))) {",
           "        fn->name.ReleaseAndTake(base::global::CStrId(\"Get\", true));", "    }"]


class Statements(unittest.TestCase):
    SRC = "\n".join(["void fn_7100ab0000(CClass* cls) {", "    a();", *FN_STMT, "    b();", "}"])

    def test_statements_group_bodies(self):
        st = ra.statements(self.SRC)
        self.assertEqual([s[0] for s in st], ["    a();", FN_STMT[0], "    b();"])
        self.assertEqual(st[1], FN_STMT)
        self.assertTrue(ra.is_function_statement(st[1]))
        self.assertFalse(ra.is_function_statement(st[0]))

    def test_lambda_forms(self):
        alts = ra.alternatives(self.SRC)
        self.assertEqual(len(alts), 1)  # one function statement: the run and per-statement forms agree
        lines = alts[0].split("\n")
        self.assertEqual(lines[2], "    [&] {")
        self.assertEqual(lines[3], "    " + FN_STMT[0])
        self.assertEqual(lines[-3], "    }();")

    def test_typed_add_alternative(self):
        src = "void fn_7100ab0000(CClass* cls) {\n    x->Add<u8>(fn_7100aaaa00(), fn_7100bbbb00(), 3);\n}"
        self.assertEqual(ra.alternatives(src),
                         ["void fn_7100ab0000(CClass* cls) {\n"
                          "    x->AddTyped<u8, &fn_7100bbbb00>(fn_7100aaaa00(), 3);\n}"])

    def test_no_alternatives(self):
        self.assertEqual(ra.alternatives("void f(CClass* cls) {\n    a();\n}"), [])


class Parse(unittest.TestCase):
    def test_class_attribute(self):
        decls, src = run_parse([bl(ra.GET_ATTRS), bl(KEY), val("imm", 1, 1), bl(BOOL_T), bl(ra.ADD_ATTR)])
        self.assertEqual(decls, [f"const base::reflection::AttributeKey& fn_{KEY:x}();"])
        self.assertEqual(src, f"void fn_{ADDR:x}(CClass* cls) {{\n"
                              f"    TypeAttributes(cls)->Add<bool>(fn_{KEY:x}(), true);\n}}")

    def test_field_with_attribute(self):
        evs = [bl(ra.CSTRID_CTOR, **{"1": ("str", "speed"), "2": ("imm", 1)}),
               bl(U32_T),
               bl(ra.ADD_FIELD, **{"3": ("imm", 0x18), "4": ("imm", 2**64 - 1), "5": ("imm", 2**64 - 1)}),
               bl(ra.CSTRID_RELEASE),
               bl(KEY), val("imm", 7, 4), bl(U32_T), bl(ra.ADD_ATTR)]
        decls, src = run_parse(evs)
        self.assertEqual(src.split("\n")[1:-1], [
            '    CVariable* field0 = AddReflectedField(cls, CStrId("speed", true), fn_7100005178(), 0x18, -1, -1);',
            f"    field0->attrs.Add<u32>(fn_{KEY:x}(), 0x7u);"])
        # the field's value-type getter is declared too (no header declares it by address)
        self.assertEqual(decls, ["const base::reflection::CType* fn_7100005178();",
                                 f"const base::reflection::AttributeKey& fn_{KEY:x}();"])

    def test_field_named_by_collection_key(self):
        for addr, name in ((0x7101D5A450, "KeyFieldName"), (0x7101D5A458, "ElementFieldName"), (0x7101000010, None)):
            evs = [val("global", addr, 8), bl(U32_T),
                   bl(ra.ADD_FIELD, **{"3": ("imm", 0x18), "4": ("imm", 2**64 - 1), "5": ("imm", 2**64 - 1)})]
            decls, src = run_parse(evs)
            expr = f"base::reflection::{name}()" if name else f"g_unk_{addr:x}"
            self.assertIn(f"AddReflectedField(cls, {expr}, fn_7100005178(), 0x18, -1, -1);", src)
            self.assertEqual(any("g_unk_" in d for d in decls), name is None)

    def test_field_typed_by_class_getter(self):
        getter = 0x7100CCCC00
        evs = [bl(ra.CSTRID_CTOR, **{"1": ("str", "obj"), "2": ("imm", 1)}), bl(getter),
               bl(ra.ADD_FIELD, **{"3": ("imm", 8), "4": ("imm", 2**64 - 1), "5": ("count", -2)})]
        decls, src = run_parse(evs, {getter})
        self.assertIn(f"const base::reflection::CClass* fn_{getter:x}();", decls)
        self.assertIn("cls->m_functions.size() - 2);", src)

    def test_run_once_prologue(self):
        g = 0x7101500000
        evs = [val("flagtest", g, 1), val("flagset", g, 1), val("nullcheck", 0, 8),
               bl(ra.GET_ATTRS), bl(KEY), val("imm", 0, 1), bl(BOOL_T), bl(ra.ADD_ATTR)]
        decls, src = run_parse(evs)
        self.assertIn(f"extern bool g_unk_{g:x};", decls)
        self.assertEqual(src.split("\n")[1:6], [f"    if (g_unk_{g:x})", "        return;",
                                                f"    g_unk_{g:x} = true;", "    if (!cls)", "        return;"])

    def test_enum_by_global_descriptor(self):
        desc = 0x7101600000
        evs = [bl(ra.GET_ATTRS), bl(KEY), val("imm", 0xFE, 1), val("reftype", desc, 8), bl(ra.ADD_ATTR)]
        decls, src = run_parse(evs)
        self.assertIn(f"extern base::reflection::CType g_unk_{desc:x};", decls)
        self.assertIn(f"Add<u8>(fn_{KEY:x}(), &g_unk_{desc:x}, -2);", src)

    def test_enum_kept_in_a_guarded_static(self):
        desc, none, all_ = 0x7101600000, 0x7101d57cc8, 0x7101d57cb8

        def evs(held, src=None):
            tail = [Event("ret"), bl(ra.GUARD_ACQUIRE)] + ([val("flagtest", src, 1)] if src else [])
            return [bl(ra.GET_ATTRS), bl(KEY), val("global", held, 4), val("reftype", desc, 8), bl(ra.ADD_ATTR), *tail]
        # the timeline layer sets by the functions that hold them (KNOWN_ENUM_STATICS)
        self.assertIn("s32(base::global::timeline::NoLayers().bits));", run_parse(evs(none))[1])
        self.assertIn("s32(base::global::timeline::AllLayers().bits));", run_parse(evs(all_, none))[1])
        # any other static through the templates
        other = 0x7101d50000
        self.assertIn(f"s32(base::reflection::refl_GetZeroValue<{other:#x}>()));", run_parse(evs(other))[1])
        self.assertIn(f"s32(base::reflection::refl_GetEnumNot8<{other:#x}, {none:#x}>()));",
                      run_parse(evs(other, none))[1])

    def test_tunable_registration(self):
        slot, obj, reg = 0x7101700000, 0x7101710000, 0x7100DDDD00
        evs = [bl(ra.ALLOC, **{"0": ("imm", 0x40), "1": ("imm", 8), "19": ("global", slot)}),
               bl(ra.TUNABLE_REGISTRY_CTOR),
               bl(reg, **{"1": ("ptr", obj), "2": ("str", "CTunableFoo")})]
        decls, src = run_parse(evs)
        self.assertIn(f"extern base::tunable::CTunableManager* g_unk_{slot:x};", decls)
        self.assertIn("extern base::tunable::CTunable g_unk_7101710000;", decls)
        self.assertIn("base::tunable::CTunable* fn_7100dddd00(base::tunable::CTunableManager* manager, "
                      "base::tunable::CTunable* tunable, const char* category);", decls)
        self.assertIn("        CTunableManager_Construct(manager);", src)
        self.assertIn('    fn_7100dddd00(manager, &g_unk_7101710000, "CTunableFoo");', src)
        self.assertIn("fn_71000839a0(0x40, 0x8)", src)

    def test_global_tunable_registry(self):
        obj, reg = 0x7101710000, 0x7100DDDD00
        evs = [bl(ra.ALLOC, **{"0": ("imm", 0x58), "1": ("imm", 0x3f), "19": ("global", ra.TUNABLE_REGISTRY)}),
               bl(ra.TUNABLE_REGISTRY_CTOR),
               bl(reg, **{"1": ("ptr", obj), "2": ("str", "CTunableFoo")})]
        decls, src = run_parse(evs)
        self.assertNotIn(f"extern base::tunable::CTunableManager* g_unk_{ra.TUNABLE_REGISTRY:x};", decls)
        self.assertIn('    fn_7100dddd00(base::tunable::TunableManager(), &g_unk_7101710000, "CTunableFoo");', src)
        self.assertNotIn("fn_71000839a0", src)

    def test_unknown_shapes(self):
        self.assertIsNone(run_parse([]))
        self.assertIsNone(run_parse([bl(0x7100EEEE00)]))  # a lone call that is no statement
        # The attribute's value does not fit its type: no candidate.
        self.assertIsNone(run_parse([bl(ra.GET_ATTRS), bl(KEY), val("imm", 5, 1), bl(BOOL_T), bl(ra.ADD_ATTR)]))
        # A broken prologue.
        self.assertIsNone(run_parse([val("flagtest", 1, 1), val("nullcheck", 0, 8), bl(ra.GET_ATTRS)]))

    def test_declarations_deduplicated(self):
        evs = [bl(ra.GET_ATTRS), bl(KEY), val("imm", 1, 1), bl(BOOL_T), bl(ra.ADD_ATTR),
               bl(ra.GET_ATTRS), bl(KEY), val("imm", 0, 1), bl(BOOL_T), bl(ra.ADD_ATTR)]
        decls, src = run_parse(evs)
        self.assertEqual(len(decls), 1)
        self.assertEqual(src.count("Add<bool>"), 2)


if __name__ == "__main__":
    unittest.main()


class ReadableFields(unittest.TestCase):
    REG = '    CVariable* field{n} = AddReflectedField(cls, CStrId("{name}", true), fn_{getter}(), {off}, -1, -1);'

    def test_one_line_per_field(self):
        lines = [
            self.REG.format(n=0, name="fSpeed", getter="710000abbc", off="0x510"),
            "    field0->attrs.Add<f32>(fn_7100075240(), 1.0f);",
            '    field0->attrs.Add<const char*>(fn_7100007e80(), "Speed");',
            self.REG.format(n=1, name="uCount", getter="7100005178", off="0x514"),
            "    field1->attrs.Add<u32>(fn_7100075240(), 0x2u);",
            self.REG.format(n=2, name="bOn", getter="710000d228", off="0x518"),
        ]
        self.assertEqual(ra.readable_fields(lines), [
            '    DREAD_REFLECTED_FIELD(f32, "fSpeed", 0x510, (DefaultValue, 1.0f), (Description, "Speed"));',
            '    DREAD_REFLECTED_FIELD(u32, "uCount", 0x514, (DefaultValue, u32(0x2u)));',
            '    DREAD_REFLECTED_FIELD(bool, "bOn", 0x518);',
        ])

    def test_enum_typed_key_and_properties(self):
        lines = [
            self.REG.format(n=0, name="fSpeed", getter="710000abbc", off="0x510"),
            "    field0->attrs.Add<s32>(fn_710000bf80(), &g_unk_7101d679f0, 0);",
            '    CVariable* field1 = AddReflectedField(cls, CStrId("fWidth", true), fn_710000abbc(), 0xffffffff, '
            'cls->m_functions.size() - 2, cls->m_functions.size() - 1);',
            "    field1->attrs.Add<f32>(fn_7100075240(), 0.0f);",
            '    CVariable* field2 = AddReflectedField(cls, CStrId("uKey", true), fn_7100005178(), 0xffffffff, '
            'cls->m_functions.size() - 1, -1);',
        ]
        self.assertEqual(ra.readable_fields(lines), [
            '    DREAD_REFLECTED_FIELD(f32, "fSpeed", 0x510, (Persistence, 0));',
            '    DREAD_REFLECTED_PROPERTY(f32, "fWidth", (DefaultValue, 0.0f));',
            '    DREAD_REFLECTED_READ_ONLY_PROPERTY(u32, "uKey");',
        ])

    def test_field_of_a_reflected_class(self):
        lines = [self.REG.format(n=0, name="oRail", getter="7100c837d4", off="0x30")]
        self.assertEqual(ra.readable_fields(lines, {0x7100C837D4: "SCameraRail"}),
                         ['    DREAD_REFLECTED_CLASS_FIELD(SCameraRail, "oRail", 0x30);'])
        self.assertEqual(ra.readable_fields(lines), lines)

    def test_field_of_a_named_type_object(self):
        reg = '    CVariable* field0 = AddReflectedField(cls, CStrId("eDir", true), &g_unk_7101d00010, 0x3b8, -1, -1);'
        lines = [reg, "    field0->attrs.Add<s32>(fn_7100075240(), &g_unk_7101d00010, 2);"]
        self.assertEqual(ra.readable_fields(lines, type_objects={0x7101D00010: "EDir"}),
                         ['    DREAD_REFLECTED_FIELD_OF("EDir", "eDir", 0x3b8, (DefaultValue, 2));'])
        untyped = [reg, "    field0->attrs.Add<s32>(fn_7100075240(), 2);"]
        self.assertEqual(ra.readable_fields(untyped, type_objects={0x7101D00010: "EDir"}), untyped)

    def test_type_object_names(self):
        src = '    CVariable* field0 = AddReflectedField(cls, CStrId("eDir", true), &g_unk_7101d00010, 0x3b8, -1, -1);'
        names = ra.type_object_names({"CA": src, "CB": src.replace("eDir", "eWay")},
                                     {("CA", "eDir"): "EDir", ("CB", "eWay"): "EDir"}, set())
        self.assertEqual(names, {0x7101D00010: "EDir"})
        self.assertEqual(ra.type_object_names({"CA": src}, {("CA", "eDir"): "EDir"}, {0x7101D00010}), {})
        self.assertIn('if (name == "EDir")', ra.type_objects_header(names))

    def test_unnamed_attribute_keeps_the_variable(self):
        lines = [
            self.REG.format(n=0, name="fSpeed", getter="710000abbc", off="0x510"),
            "    field0->attrs.Add<s32>(fn_710025daa0(), &g_unk_71727bc110, 0);",
        ]
        self.assertEqual(ra.readable_fields(lines), lines)


class ResultFlags(unittest.TestCase):
    def test_the_16_bit_store_is_two_bools(self):
        self.assertEqual(ra.result_flags(0x0), (False, False))
        self.assertEqual(ra.result_flags(0x1), (True, False))    # the byte at +0xb2
        self.assertEqual(ra.result_flags(0x100), (False, True))  # the byte at +0xb3
        self.assertEqual(ra.result_flags(0x101), (True, True))

    def test_other_values_are_not_flags(self):
        for value in (0x2, 0x200, 0x102, 0xFFFF, 0x10001):
            self.assertIsNone(ra.result_flags(value))
            self.assertIsNone(ra.result_statements(value, "    "))

    def test_statements_set_both_members_by_name(self):
        self.assertEqual(ra.result_statements(0x101, "    "),
                         ["    fn->returns_reference = true;", "    fn->returns_const = true;"])
        self.assertEqual(ra.result_statements(0x100, "        "),
                         ["        fn->returns_reference = false;", "        fn->returns_const = true;"])
        self.assertEqual(ra.result_statements(0, ""), ["fn->returns_reference = false;", "fn->returns_const = false;"])

    def test_every_pair_has_a_word(self):
        self.assertEqual({ra.RESULT_WORDS[ra.result_flags(v)] for v in (0x0, 0x1, 0x100, 0x101)},
                         {"ByValue", "ByReference", "ByConstValue", "ByConstReference"})
