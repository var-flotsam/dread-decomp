"""tools/name_prefix_check.py: the evidence that `Class_Method` is a method of Class. Made-up classes; no game data."""

import unittest

from tools.tests import _path  # noqa: F401
import name_prefix_check as npc

TYPES = [
    {"type": "CBase", "kind": "class", "parent": "", "size": "0x40"},
    {"type": "game::CMid", "kind": "class", "parent": "CBase", "size": "0x80"},
    {"type": "CLeaf", "kind": "class", "parent": "game::CMid", "size": "0x100"},
    {"type": "CCharClassLeaf", "kind": "class", "parent": "CBase", "size": "0x58"},
    {"type": "COther", "kind": "class", "parent": "CBase", "size": "0x60"},
    {"type": "CCamera_Shake", "kind": "class", "parent": "CBase", "size": "0x60"},
    {"type": "CStateA::CParams", "kind": "class", "parent": "CBase", "size": "0x50"},
    {"type": "CStateB::CParams", "kind": "class", "parent": "CBase", "size": "0x50"},
    {"type": "base::CVector<CLeaf>", "kind": "", "parent": "", "size": ""},
    {"type": "CLeaf*", "kind": "pointer", "parent": "", "size": ""},
]


def classes():
    return npc.load_classes(TYPES, ["nn::atk::SoundPlayer"])


def slots(tables):
    return [{"table": t, "slot": i, "function": f, "family": 0} for t, fns in tables.items() for i, f in enumerate(fns)]


def context(tables=None, fn_class=None, files=None, wanted=(), views=None, units=None, callers=None, generated=None):
    cl = classes()
    units = units or {}
    return npc.Context(cl, npc.subclass_counts(cl), npc.Tables(slots(tables or {}), fn_class or {}),
                       npc.Sources(files or {}, set(wanted)), views or {}, lambda a: units.get(a), callers or {},
                       generated or {})


class Names(unittest.TestCase):
    def test_classes_are_keyed_by_their_last_component(self):
        cl = classes()
        self.assertEqual((cl["CMid"].size, cl["CMid"].parent), (0x80, "CBase"))
        self.assertIn("SoundPlayer", cl)
        self.assertNotIn("CLeaf*", cl)
        self.assertFalse(any("<" in c for c in cl))

    def test_a_last_component_two_classes_share_is_ambiguous(self):
        c = classes()["CParams"]
        self.assertEqual((c.count, c.size, c.parent), (2, None, None))

    def test_the_longest_class_is_the_prefix(self):
        cl = classes()
        self.assertEqual(npc.split_name("CCamera_Shake_Start", cl), ("CCamera_Shake", "Start"))
        self.assertEqual(npc.split_name("CLeaf_Update", cl), ("CLeaf", "Update"))
        self.assertEqual(npc.split_name("game::CMid::Update", cl), ("CMid", "Update"))
        self.assertIsNone(npc.split_name("ComputeHash", cl))
        self.assertIsNone(npc.split_name("Unknown_Update", cl))
        self.assertIsNone(npc.split_name("CLeaf", cl))

    def test_ancestors_and_subclass_counts(self):
        cl = classes()
        self.assertEqual(npc.ancestors("CLeaf", cl), ["CMid", "CBase"])
        self.assertEqual(npc.subclass_counts(cl)["CMid"], 1)
        self.assertEqual(npc.subclass_counts(cl)["CBase"], 5)

    def test_container_words(self):
        self.assertEqual(npc.container_flags("ReserveStageArray"), ["container-verb"])
        self.assertEqual(npc.container_flags("DestroyEntryList"), ["container-ctor"])
        self.assertEqual(npc.container_flags("ClearedFlag"), [])           # Cleared is not Clear
        self.assertEqual(npc.container_flags("InitMapping"), [])           # Mapping is not Map
        self.assertEqual(npc.container_flags("UpdateTimers"), [])


class SourceText(unittest.TestCase):
    def test_a_definition_is_told_from_a_declaration_and_a_call(self):
        code = "void CLeaf_Run(View* self);\nvoid g() { CLeaf_Run(nullptr); }\nvoid CLeaf_Run(View* self, int n) { self->x = n; }\n"
        params, body = npc.find_definition(code, "CLeaf_Run")
        self.assertEqual(params, "View* self, int n")
        self.assertIn("self->x = n", body)
        self.assertIsNone(npc.find_definition("void CLeaf_Run(View* self);\n", "CLeaf_Run"))
        self.assertIsNone(npc.find_definition("void XCLeaf_Run(View* self) {}\n", "CLeaf_Run"))

    def test_the_first_parameter(self):
        self.assertEqual(npc.first_param("const struct View* self, int n"), ("View", True, "self"))
        self.assertEqual(npc.first_param("game::CMid& mid"), ("game::CMid", True, "mid"))
        self.assertEqual(npc.first_param("Map<int, View>* m, u32 k"), ("Map", True, "m"))
        self.assertEqual(npc.first_param("u32 id"), ("u32", False, "id"))
        self.assertEqual(npc.first_param("UnkNoArg"), ("UnkNoArg", False, ""))
        self.assertIsNone(npc.first_param(""))
        self.assertIsNone(npc.first_param("void"))

    def test_a_view_extends_as_far_as_its_text_shows(self):
        self.assertEqual(npc.struct_extent("u8 pad_0x0[0x634];\n f32 field_0x634;\n f32 field_0x638;"), 0x639)
        self.assertEqual(npc.struct_extent("void* source;\n u8 pad_0x8[0xcc];\n f32 rate;  // 0xdc\n"), 0xdd)
        self.assertEqual(npc.struct_extent("u8 pad_0x10[16];"), 0x20)
        self.assertEqual(npc.struct_extent("int count; /* 0x18 */ int cap;"), 0x19)
        self.assertEqual(npc.struct_extent("int hash;  // the name's hash, 0x1234 when empty\n"), None)
        self.assertIsNone(npc.struct_extent(""))

    def test_comments_are_blanked_in_place(self):
        text = "int a; // struct X {\nint /* y */ b;\n"
        code = npc.strip_comments(text)
        self.assertEqual(len(code), len(text))
        self.assertNotIn("struct", code)
        self.assertEqual(code.index("b;"), text.index("b;"))

    def test_sources_join_the_definition_with_its_view(self):
        files = {
            "include/game/View.h": "struct SharedView {\n    u8 pad_0x0[0x90];\n    int field_0x90;\n};\n"
                                   "struct Sized { int a; };\nstatic_assert(sizeof(Sized) == 0x48, \"Sized\");\n",
            "src/game/a.cpp": "struct LocalView {\n    u8 pad_0x0[0x20];\n    int n;  // 0x20\n};\n"
                              "void CLeaf_Local(LocalView* self) { self->n = 0; }\n"
                              "void CLeaf_Shared(SharedView* self) {}\n"
                              "void CLeaf_Sized(Sized* self) {}\n"
                              "void CLeaf_Raw(Opaque* self) { self->field_0x1f8 = 1; }\n"
                              "void CLeaf_Free() {}\n",
        }
        wanted = {"CLeaf_Local", "CLeaf_Shared", "CLeaf_Sized", "CLeaf_Raw", "CLeaf_Free", "CLeaf_Missing"}
        d = npc.Sources(files, wanted).definitions
        self.assertEqual((d["CLeaf_Local"].param_type, d["CLeaf_Local"].extent), ("LocalView", 0x21))
        self.assertEqual(d["CLeaf_Shared"].extent, 0x91)
        self.assertEqual(d["CLeaf_Sized"].extent, 0x48)
        self.assertEqual(d["CLeaf_Raw"].extent, 0x1f9)
        self.assertIsNone(d["CLeaf_Free"].param_type)
        self.assertNotIn("CLeaf_Missing", d)


class Parameter(unittest.TestCase):
    def check(self, d, cls="CLeaf", views=None):
        return npc.param_evidence(d, cls, classes(), views or {})

    def test_typed_as_the_class_and_within_its_size(self):
        self.assertEqual(self.check(npc.Definition("a.cpp", "CLeaf", True, 0x90)), (True, []))
        self.assertEqual(self.check(npc.Definition("a.cpp", "CLeaf", True, None)), (True, []))

    def test_a_recorded_view_of_the_class_counts_as_the_class(self):
        self.assertEqual(self.check(npc.Definition("a.cpp", "UnkLeaf", True, 0x90), views={"UnkLeaf": "CLeaf"}), (True, []))
        self.assertEqual(self.check(npc.Definition("a.cpp", "UnkLeaf", True, 0x90), views={"UnkLeaf": "COther"}),
                         (False, ["typed-as:COther"]))

    def test_reaching_past_the_class_is_not_the_class(self):
        self.assertEqual(self.check(npc.Definition("a.cpp", "CLeaf", True, 0x3a9)), (False, ["exceeds-class-size(0x3a9>0x100)"]))
        self.assertEqual(self.check(npc.Definition("a.cpp", "View", True, 0x79), cls="CCharClassLeaf"),
                         (False, ["exceeds-class-size(0x79>0x58)"]))

    def test_another_class_is_named(self):
        self.assertEqual(self.check(npc.Definition("a.cpp", "CMid", True, 0x10)), (False, ["typed-as:CMid"]))

    def test_a_view_is_no_proof_but_is_placed(self):
        self.assertEqual(self.check(npc.Definition("a.cpp", "View", True, 0x90)), (False, ["view-in-own-range"]))
        self.assertEqual(self.check(npc.Definition("a.cpp", "View", True, 0x30)), (False, ["view-fits"]))
        self.assertEqual(self.check(npc.Definition("a.cpp", "View", True, None)), (False, ["view-unsized"]))

    def test_no_object_at_all(self):
        self.assertEqual(self.check(None), (False, ["no-definition"]))
        self.assertEqual(self.check(npc.Definition("a.cpp", None, False, None)), (False, ["no-class-param"]))
        self.assertEqual(self.check(npc.Definition("a.cpp", "u32", False, None)), (False, ["no-class-param"]))
        self.assertEqual(self.check(npc.Definition("a.cpp", "void", True, None)), (False, ["untyped-param"]))

    def test_an_ambiguous_class_is_never_shown_by_its_type(self):
        self.assertEqual(self.check(npc.Definition("a.cpp", "CParams", True, None), cls="CParams"), (False, []))


class VirtualTables(unittest.TestCase):
    def evidence(self, fn, cls, tables, fn_class):
        cl = classes()
        return npc.table_evidence(fn, cls, npc.Tables(slots(tables), fn_class), cl, npc.subclass_counts(cl))

    def test_a_neighbour_of_the_same_class_supports_it(self):
        tables = {0x1000: [1, 2, 3]}
        self.assertEqual(self.evidence(1, "CLeaf", tables, {1: ("CLeaf", False), 2: ("CLeaf", False)}), (True, []))

    def test_alone_in_its_table_it_is_only_in_a_table(self):
        self.assertEqual(self.evidence(1, "CLeaf", {0x1000: [1, 2, 3]}, {1: ("CLeaf", False)}), (False, ["in-table"]))

    def test_not_in_a_table(self):
        self.assertEqual(self.evidence(9, "CLeaf", {0x1000: [1, 2, 3]}, {}), (False, []))

    def test_an_inherited_base_function_beside_a_derived_one(self):
        # 1 is CMid's, inherited by CLeaf's table; 2 is CLeaf's override
        tables = {0x1000: [1, 5, 6], 0x2000: [1, 2, 7]}
        fn_class = {1: ("CMid", False), 2: ("CLeaf", False)}
        self.assertEqual(self.evidence(1, "CMid", tables, fn_class), (True, []))
        self.assertEqual(self.evidence(2, "CLeaf", tables, fn_class), (True, []))

    def test_a_derived_prefix_on_the_base_function(self):
        # 1 sits in both tables and is named for the leaf; 2, in the leaf's table only, is named for the base
        tables = {0x1000: [1, 5, 6], 0x2000: [1, 2, 7]}
        fn_class = {1: ("CLeaf", False), 2: ("CMid", False)}
        ok, flags = self.evidence(1, "CLeaf", tables, fn_class)
        self.assertFalse(ok)
        self.assertEqual(flags, ["in-table", "more-tables-than-subclasses(2>1)", "table-conflict:CMid"])

    def test_a_neighbour_of_an_unrelated_class_contradicts(self):
        tables = {0x1000: [1, 2, 3]}
        self.assertEqual(self.evidence(1, "CCharClassLeaf", tables, {1: ("CCharClassLeaf", False), 2: ("CLeaf", False)}),
                         (False, ["in-table", "table-conflict:CLeaf"]))

    def test_reflection_and_registration_tables_are_not_virtual_tables(self):
        tables = {0x1000: [1, 2, 3], 0x9000: list(range(100, 100 + npc.BIG_TABLE + 1)) + [4]}
        t = npc.Tables(slots(tables), {2: ("CLeaf", True), 1: ("CLeaf", False), 4: ("CLeaf", False)})
        self.assertEqual(t.virtual(1), set())
        self.assertEqual(t.virtual(4), set())
        self.assertTrue(t.registered(1, "CLeaf"))
        self.assertFalse(t.registered(1, "CMid"))


class Classify(unittest.TestCase):
    def test_a_free_function_is_left_out(self):
        self.assertIsNone(npc.classify(1, "ComputeHash", context()))

    def test_the_unit_initialiser_of_the_class(self):
        ctx = context(units={1: (7, 1, ["CLeaf", "COther"]), 2: (8, 2, ["COther"])})
        row = npc.classify(1, "CLeaf_InitStatics", ctx)
        self.assertEqual((row.cls, row.evidence), ("CLeaf", "c"))
        row = npc.classify(2, "CLeaf_InitStatics", ctx)
        self.assertEqual(row.evidence, "d")
        self.assertIn("unit-init-not-class", row.flags)

    def test_called_only_by_the_class_generated_functions(self):
        ctx = context(callers={1: [50, 51], 2: [50, 60]}, generated={50: "CLeaf", 51: "CLeaf"})
        self.assertEqual(npc.classify(1, "CLeaf_RegisterFields", ctx).evidence, "c")
        self.assertEqual(npc.classify(2, "CLeaf_RegisterFields", ctx).evidence, "d")

    def test_evidence_adds_up_and_the_flags_stay(self):
        files = {"src/a.cpp": "void CLeaf_ResizeItems(CLeaf* self) {}\n"}
        ctx = context(tables={0x1000: [1, 2, 3]}, fn_class={1: ("CLeaf", False), 2: ("CLeaf", False)}, files=files,
                      wanted={"CLeaf_ResizeItems"}, units={1: (7, None, ["CLeaf"]), 40: (9, None, [])}, callers={1: [40]})
        row = npc.classify(1, "CLeaf_ResizeItems", ctx)
        self.assertEqual(row.evidence, "ab")
        self.assertEqual(row.flags, ["container-verb", "no-caller-in-unit(1)"])

    def test_a_container_named_for_the_unit_class(self):
        files = {"src/a.cpp": "struct Vec {\n    void* data;\n    u8 pad_0x8[0x380];\n};\n"
                              "void CCharClassLeaf_ReserveStageArray(Vec* self, u32 n) {}\n"}
        ctx = context(files=files, wanted={"CCharClassLeaf_ReserveStageArray"})
        row = npc.classify(1, "CCharClassLeaf_ReserveStageArray", ctx)
        self.assertEqual(row.evidence, "d")
        self.assertEqual(row.flags, ["container-verb", "exceeds-class-size(0x388>0x58)"])

    def test_the_shared_params_prefix_is_ambiguous(self):
        row = npc.classify(1, "CParams_Surface", context())
        self.assertEqual((row.cls, row.evidence, row.flags), ("CParams", "d", ["ambiguous-class(2)", "no-definition"]))


class Origins(unittest.TestCase):
    def test_the_commit_that_added_the_current_name(self):
        history = [("#1 a", {"0x10": "CLeaf_Old"}),
                   ("#2 b", {"0x10": "CLeaf_New", "0x20": "CMid_Run"}),
                   ("#3 c", {"0x10": "CLeaf_New", "0x20": "CMid_Run", "0x30": "CBase_Gone"}),
                   ("#4 d", {"0x10": "CLeaf_New", "0x20": "CMid_Run"})]
        current = {"0x10": "CLeaf_New", "0x20": "CMid_Run"}
        self.assertEqual(npc.origins(history, current), {"0x10": "#2 b", "0x20": "#2 b"})

    def test_a_name_taken_back_and_given_again_belongs_to_the_second_commit(self):
        history = [("#1 a", {"0x10": "CLeaf_Run"}), ("#2 b", {}), ("#3 c", {"0x10": "CLeaf_Run"})]
        self.assertEqual(npc.origins(history, {"0x10": "CLeaf_Run"}), {"0x10": "#3 c"})


if __name__ == "__main__":
    unittest.main()
