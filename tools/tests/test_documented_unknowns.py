"""tools/dread/documented_unknowns.py and tools/documented_unknowns.py: the documented-unknown table, the rule that
ties a listed name to its class, and the check against the source (made-up classes and headers, no game data).
A missed tie costs nothing and a false one corrupts the figure, so most of these assert that nothing is tied."""
import contextlib
import io
import tempfile
import unittest
from pathlib import Path
from unittest import mock

from tools.tests import _path  # noqa: F401
from tools.tests._whole_tree import whole_tree
from dread import documented_unknowns as du
import documented_unknowns as tool

TABLE = {"ns::CVar": frozenset({"field_0xa9"}), "ns::CFunc": frozenset({"field_0xb1", "vf_0x20"})}
# Every member's variable uses acknowledged in src/a.cpp, so the rule itself is what these tests see.
USES = {(q, m): frozenset({"src/a.cpp"}) for q, ms in TABLE.items() for m in ms}


def found(code: str, path: str | None = "src/a.cpp", uses=None) -> list[str]:
    s = du.spans(du.strip(code), TABLE, path, USES if uses is None else uses)
    return [s[k] for k in sorted(s)]


class Ties(unittest.TestCase):
    def test_in_the_class_s_own_block(self):
        self.assertEqual(found("namespace ns {\nstruct CVar {\n    bool inherited;\n    bool field_0xa9;\n};\n"
                               "struct CFunc { virtual bool vf_0x20() const; bool field_0xb1; };\n}"),
                         ["ns::CVar::field_0xa9", "ns::CFunc::vf_0x20", "ns::CFunc::field_0xb1"])
        self.assertEqual(found("namespace ns { namespace inner {} }\nnamespace ns {\nstruct CVar { bool field_0xa9; };\n}"),
                         ["ns::CVar::field_0xa9"])

    def test_qualified_by_the_class(self):
        self.assertEqual(found("void f() { auto p = &ns::CFunc::vf_0x20; auto q = &::ns::CVar::field_0xa9; }"),
                         ["ns::CFunc::vf_0x20", "ns::CVar::field_0xa9"])
        self.assertEqual(found("namespace ns { void f() { auto p = &CFunc::vf_0x20; } }"), ["ns::CFunc::vf_0x20"])
        self.assertEqual(found("using namespace ns;\nvoid f() { auto p = &CFunc::vf_0x20; }"), ["ns::CFunc::vf_0x20"])

    def test_in_a_body_of_the_class_s_own_function(self):
        self.assertEqual(found("namespace ns {\nbool CFunc::vf_0x20() const { return field_0xb1 || this->field_0xb1; }\n}"),
                         ["ns::CFunc::vf_0x20", "ns::CFunc::field_0xb1", "ns::CFunc::field_0xb1"])

    def test_on_a_variable_the_function_declares_with_the_class(self):
        self.assertEqual(found("void f(ns::CVar* self) { self->field_0xa9 = false; }\n"
                               "using ns::CVar;\nvoid g() { CVar* path = Find(); path->field_0xa9 = true; "
                               "const ns::CFunc& fn = F(); fn.vf_0x20(); }"),
                         ["ns::CVar::field_0xa9", "ns::CVar::field_0xa9", "ns::CFunc::vf_0x20"])

    def test_the_nearest_declaration_in_scope_decides(self):
        self.assertEqual(found("void f(Foo* p) { { ns::CVar* p = G(); p->field_0xa9 = 1; } }"),
                         ["ns::CVar::field_0xa9"])
        self.assertEqual(found("void f(ns::CVar* p) { if (c) { Foo* p = G(); } p->field_0xa9 = 1; }"),
                         ["ns::CVar::field_0xa9"])
        self.assertEqual(found("void f(ns::CVar* p) { auto l = [](Foo* p) { return 0; }; p->field_0xa9 = 1; }"),
                         ["ns::CVar::field_0xa9"])
        self.assertEqual(found("void f(ns::CVar* p, int k) { g(k, p); x = *q; p->field_0xa9 = !p; }"),
                         ["ns::CVar::field_0xa9"])


class AnonymousNamespace(unittest.TestCase):
    """An anonymous namespace is a level of the qualified name (round 3, item C)."""

    def test_a_class_in_an_anonymous_namespace_is_another_class(self):
        self.assertEqual(found("namespace ns { namespace { struct CVar { bool field_0xa9; }; } }"), [])
        self.assertEqual(found("namespace ns { namespace { struct CVar { bool field_0xa9; }; } }\n"
                               "void f(ns::CVar* v) { v->field_0xa9 = 1; }"), [])   # the name is not plainly ns's
        s = du.Scopes(du.strip("namespace ns { namespace { struct CVar {}; } }"))
        self.assertEqual([s.full_name(i) for i, r in enumerate(s.regions) if r[2] == "type"], ["ns::(anonymous)::CVar"])

    def test_the_review_s_input(self):
        table = {"base::reflection::CVariable": frozenset({"field_0xa9"})}
        code = "namespace base { namespace reflection { namespace { struct CVariable { bool field_0xa9; }; } } }"
        self.assertEqual(du.spans(du.strip(code), table, "src/a.cpp",
                                  {("base::reflection::CVariable", "field_0xa9"): frozenset({"src/a.cpp"})}), {})


class PinnedUses(unittest.TestCase):
    """A use through a variable is tied only in a file the row's `uses` acknowledges (round 3, item A)."""

    CODE = "void f(ns::CVar* v) { v->field_0xa9 = 1; }\nnamespace ns { struct CVar { bool field_0xa9; }; }"

    def test_only_in_an_acknowledged_file(self):
        self.assertEqual(found(self.CODE), ["ns::CVar::field_0xa9", "ns::CVar::field_0xa9"])
        self.assertEqual(found(self.CODE, path="src/b.cpp"), ["ns::CVar::field_0xa9"])   # the declaration only
        self.assertEqual(found(self.CODE, path=None), ["ns::CVar::field_0xa9"])
        self.assertEqual(found(self.CODE, uses={}), ["ns::CVar::field_0xa9"])
        self.assertEqual(list(du.variable_ties(du.strip(self.CODE), TABLE).values()), ["ns::CVar::field_0xa9"])

    def files(self, files: dict[str, str], uses: str, check: bool = False) -> list[str]:
        with tree(HEADER, files) as d:
            if check:
                return du.problems([dict(ROW, uses=uses)], Path(d))
            return du.unlisted_uses([dict(ROW, uses=uses)], Path(d))

    def test_a_use_in_a_file_not_acknowledged_is_reported(self):
        files = {"src/a.cpp": "void f(ns::CVar* v) {\n    v->field_0xa9 = 1;\n}\n",
                 "src/b.cpp": "void g(Other* v) { v->field_0xa9 = 1; }\n"}
        got = self.files(files, "")
        self.assertEqual(len(got), 1, got)
        self.assertTrue(got[0].startswith("src/a.cpp:2: a use of ns::CVar::field_0xa9 through a variable"), got)
        self.assertEqual(self.files({"src/a.cpp": "void f(ns::CVar* v) { v->field_0xa9 = 1; }\n"}, "src/a.cpp"), [])
        # the 2026-12-15 friction audit, package 14: reported, never a --check failure
        self.assertEqual(self.files(files, "", check=True), [])

    def test_a_stale_acknowledgement_is_reported(self):
        files = {"src/a.cpp": "void f(Other* v) { v->field_0xa9 = 1; }\n"}
        got = self.files(files, "src/a.cpp src/gone.cpp")
        self.assertEqual(len(got), 2, got)
        self.assertTrue(all("stale" in g for g in got), got)
        self.assertTrue(any("lists src/a.cpp" in g for g in got) and any("lists src/gone.cpp" in g for g in got))
        self.assertEqual(self.files(files, "src/a.cpp src/gone.cpp", check=True), [])

    def test_the_column_s_form(self):
        self.assertIn("is not a source file", du.row_problems([dict(ROW, uses="orig/x.cpp")])[0])
        self.assertEqual(du.row_problems([dict(ROW, uses="src/a.cpp include/b.h")]), [])

    @whole_tree
    def test_the_real_uses(self):   # item E: the two acknowledged files tie through the real path
        import progress
        for rel, fn in (("src/game/CDaivoAIComponent/CDaivoAIComponent_Fields_l4ded68.cpp", "fn_71004ded68"),
                        ("src/game/UnkTU85/UnkTU85_Field_ovb0221.cpp", "fn_71000e6e4c")):
            code = progress.code_only((du.ROOT / rel).read_text(encoding="utf-8"))
            self.assertEqual(progress.documented_of(code, fn, rel), ["base::reflection::CVariable::field_0xa9"], rel)
            self.assertEqual(progress.documented_of(code, fn), [], rel)   # no file, no variable tie
            self.assertEqual(progress.documented_of(code, fn, "src/elsewhere.cpp"), [], rel)


class NoTie(unittest.TestCase):
    """The independent review's inputs (2026-12-05), each of which the first rule tied, and a few more."""

    def test_another_object_in_the_class_s_function(self):
        self.assertEqual(found("namespace ns { bool CFunc::Get(Other* o) const { return o->field_0xb1; } }"), [])

    def test_variable_rule_is_per_function(self):   # finding 1
        self.assertEqual(found("void f(ns::CVar* p) {}\nvoid g(Foo* p) { p->field_0xa9 = 1; }"), [])

    def test_a_shadowing_declaration_refuses(self):   # finding 1
        self.assertEqual(found("void f(ns::CVar* v) { { Foo* v = G(); v->field_0xa9 = 1; } }"), [])
        self.assertEqual(found("void f(ns::CVar* v) { auto* w = v; w->field_0xa9 = 1; }"), [])

    def test_a_variable_declared_nowhere_in_the_function(self):
        self.assertEqual(found("ns::CVar* g_v;\nvoid f() { g_v->field_0xa9 = 1; }"), [])

    def test_access_chains(self):   # finding 2
        self.assertEqual(found("void f(ns::CVar* path, A* a) { a->b->path->field_0xa9 = 1; a.path.field_0xa9 = 1; "
                               "X::path->field_0xa9 = 1; }"), [])

    def test_another_type_of_the_short_name(self):   # finding 3
        self.assertEqual(found("namespace game { struct CVar { bool field_0xa9; }; }"), [])
        self.assertEqual(found("void f() { Foo::CFunc* x = G(); x->field_0xb1 = 1; }"), [])
        self.assertEqual(found("using CFunc = Foo;\nvoid f(CFunc* x) { x->field_0xb1 = 1; }\n"
                               "namespace ns { struct CFunc { bool field_0xb1; }; }"), [])
        self.assertEqual(found("template <class CFunc> struct Foo { bool field_0xb1; };\n"
                               "namespace ns { struct CFunc { bool field_0xb1; }; }"), [])
        self.assertEqual(found("void f(CFunc* x) { x->field_0xb1 = 1; }"), [])   # nothing shows it is ns's

    def test_nested_and_local_types(self):   # finding 4
        self.assertEqual(found("namespace ns { struct CFunc { struct Inner { u8 field_0xb1; }; }; }"), [])
        self.assertEqual(found("namespace ns { void CFunc::f() { struct L { bool field_0xb1; }; } }"), [])

    def test_a_use_in_the_class_s_block_is_not_a_declaration(self):
        self.assertEqual(found("namespace ns { struct CVar { bool Get(Other* o) { return o->field_0xa9; } }; }"), [])
        # a use on a CVar the inline function declares is the variable rule's, and holds
        self.assertEqual(found("namespace ns { struct CVar { bool Get(CVar* o) { return o->field_0xa9; } }; }"),
                         ["ns::CVar::field_0xa9"])

    def test_not_a_definition(self):   # finding 5
        self.assertEqual(found("namespace ns { void g(int k) { switch (k) { case CFunc::Kind(1): { field_0xb1 = 1; } } } }"),
                         [])
        self.assertEqual(found("namespace ns { void g(bool c) { auto v = c ? CFunc::A(x) : Foo{ field_0xb1 }; } }"), [])
        self.assertEqual(found("namespace ns { bool CFunc::vf_0x20() const { bool field_0xb1 = 0; return field_0xb1; } }"),
                         ["ns::CFunc::vf_0x20"])   # the body declares the name itself

    def test_the_same_name_elsewhere(self):
        self.assertEqual(found("struct Other { bool field_0xa9; virtual void vf_0x20(); };\n"
                               "void f(Other* o, auto* p) { o->field_0xa9 = 1; p->field_0xa9 = 1; o->vf_0x20(); "
                               "ns::CVar::field_0xb1; }\nvoid g(ns::CVar* v) { v->field_0xb1 = 0; }"), [])

    def test_the_second_review_s_inputs(self):   # round 3, item B: scope and declarators the pattern cannot read
        table = {"base::reflection::CVariable": frozenset({"field_0xa9"})}
        uses = {("base::reflection::CVariable", "field_0xa9"): frozenset({"src/a.cpp"})}
        head = "namespace base { namespace reflection { struct CVariable { bool field_0xa9; }; } }\n" \
               "using base::reflection::CVariable;\n"
        for body in ("void f() { { CVariable* p = p0; } Foo *a, *p = get(); p->field_0xa9 = 1; }",
                     "void f() { { CVariable* p = x; } Holder<Foo<int>>* p = get(); p->field_0xa9 = 1; }",
                     "void f() { { CVariable* p = x; } for (auto& [k, p] : m) p->field_0xa9 = 1; }",
                     "void f() { { CVariable* p = x; } decltype(f) p = f; p->field_0xa9 = 1; }",
                     "void h(CVariable* p){ auto l = [](Holder<Foo<int>>* p){ return p->field_0xa9; }; }",
                     "struct S { Foo* p; void b(){ if (x) { CVariable* p = y; } p->field_0xa9 = 1; } };",
                     # and with the outer declaration in scope, the unreadable one still refuses
                     "void f(CVariable* p) { Foo *a, *p = get(); p->field_0xa9 = 1; }",
                     "void f(CVariable* p) { for (auto& [k, p] : m) p->field_0xa9 = 1; }",
                     "void f(CVariable* p) { decltype(f) p = f; p->field_0xa9 = 1; }",
                     "void f(CVariable* p) { Foo a, p; p->field_0xa9 = 1; }",
                     "void f(CVariable* p) { for (Foo* p : v) p->field_0xa9 = 1; }"):
            got = du.spans(du.strip(head + body), table, "src/a.cpp", uses)
            self.assertEqual([v for v in got.values()], ["base::reflection::CVariable::field_0xa9"], body)

    def test_comments_do_not_count(self):
        self.assertEqual(found("// ns::CVar* x; x->field_0xa9\nvoid f(Other* x) { x->field_0xa9 = 0; }"), [])

    def test_no_table_no_spans(self):
        self.assertEqual(du.spans("namespace ns { struct CVar { bool field_0xa9; }; }", {}), {})


class Overrides(unittest.TestCase):
    """An override of a listed slot in a class derived from the listed class is the same documented unknown
    (2026-12-05); anything short of that stays a placeholder."""

    BASE = "namespace ns { struct CFunc { virtual bool vf_0x20() const; bool field_0xb1; }; }\n"

    def ties(self, code: str, files: dict[str, str] | None = None) -> list[str]:
        if files is None:
            s = du.spans(du.strip(code), TABLE, "src/a.cpp", USES)
        else:
            with tree(None, files) as d:
                s = du.spans(du.strip(code), TABLE, "src/a.cpp", USES, du.Hierarchy(Path(d)))
        return [s[k] for k in sorted(s)]

    def test_a_direct_derived_class(self):
        self.assertEqual(self.ties(self.BASE + "namespace ns { struct D final : CFunc {\n"
                                   "    bool vf_0x20() const override;\n}; }"),
                         ["ns::CFunc::vf_0x20", "ns::CFunc::field_0xb1", "ns::CFunc::vf_0x20"])
        self.assertEqual(self.ties(self.BASE + "struct D : public ns::CFunc { bool vf_0x20() const override { return 0; } };"),
                         ["ns::CFunc::vf_0x20", "ns::CFunc::field_0xb1", "ns::CFunc::vf_0x20"])

    def test_through_a_two_step_base_chain(self):
        files = {"include/ns/B.h": "namespace ns { struct B : CFunc { int x; }; }\n"}
        code = "namespace ns { struct D : B { bool vf_0x20() const override; }; }"
        self.assertEqual(self.ties(code, files), ["ns::CFunc::vf_0x20"])
        self.assertEqual(self.ties(code), [])   # without the tree, B is not shown to derive from CFunc

    def test_the_same_name_in_an_unrelated_class(self):
        files = {"include/ns/Other.h": "namespace ns { struct Other { virtual bool vf_0x20() const; }; }\n",
                 "include/game/B.h": "namespace game { struct B : CFunc {}; }\n"}
        for code in ("namespace ns { struct D : Other { bool vf_0x20() const override; }; }",
                     "namespace ns { struct D { bool vf_0x20() const override; }; }",
                     "namespace ns { struct D : B { bool vf_0x20() const override; }; }",   # game::B is not ns's
                     "namespace game { struct CFunc { virtual void vf_0x20(); }; struct D : CFunc { void vf_0x20() override; }; }"):
            self.assertEqual(self.ties(code, files), [], code)

    def test_without_override_or_not_a_slot_override(self):
        for decl in ("virtual bool vf_0x20() const;", "bool vf_0x20() const;", "bool vf_0x20;",
                     "static bool vf_0x20() override;", "bool field_0xb1() const override;",
                     "struct In { bool vf_0x20() const override; };"):
            got = self.ties(self.BASE + "namespace ns { struct D : CFunc { " + decl + " }; }")
            self.assertEqual(got, ["ns::CFunc::vf_0x20", "ns::CFunc::field_0xb1"], decl)

    def test_refusals_on_the_chain(self):
        files = {"include/ns/B.h": "namespace ns { struct B : CFunc {}; }\n",
                 "include/ns/Other.h": "namespace ns { struct Other { virtual bool vf_0x20() const; }; }\n"}
        for code in ("namespace ns { struct D : CFunc, Other { bool vf_0x20() const override; }; }",   # two bases
                     "namespace ns { struct D : Holder<CFunc> { bool vf_0x20() const override; }; }",
                     "namespace ns { struct D : B, Other { bool vf_0x20() const override; }; }"):
            self.assertEqual(self.ties(code, files), [], code)
        # a base name the tree defines twice under one full name, once not deriving: every definition must
        files["src/x.cpp"] = "namespace ns { struct B : Other {}; }\n"
        self.assertEqual(self.ties("namespace ns { struct D : B { bool vf_0x20() const override; }; }", files), [])

    def test_a_variable_of_the_derived_type_stays_a_placeholder(self):
        self.assertEqual(self.ties(self.BASE + "namespace ns { struct D : CFunc { bool vf_0x20() const override; }; }\n"
                                   "void f(ns::D* d) { d->vf_0x20(); }"),
                         ["ns::CFunc::vf_0x20", "ns::CFunc::field_0xb1", "ns::CFunc::vf_0x20"])

    DERIVED = ("#pragma once\n#include \"ns/CVar.h\"\nnamespace ns {\nstruct D : CVar {\n"
               "    // Documented unknown (ns::CVar::vf_0x20): no caller; returns 0 here.\n"
               "    bool vf_0x20() const override;\n};\n}  // namespace ns\n")

    def check(self, derived: str) -> list[str]:
        with tree(HEADER, {"include/ns/D.h": derived}) as d:
            return du.override_problems([dict(ROW, member="vf_0x20")], Path(d))

    def test_the_check_wants_the_comment(self):
        self.assertEqual(self.check(self.DERIVED), [])
        for text in (self.DERIVED.replace("    // Documented unknown (ns::CVar::vf_0x20): no caller; returns 0 here.\n", ""),
                     self.DERIVED.replace("(ns::CVar::vf_0x20)", "(vf_0x20)"),
                     self.DERIVED.replace("Documented unknown", "Unknown"),
                     self.DERIVED.replace("here.\n", "here.\n\n")):
            got = self.check(text)
            self.assertEqual(len(got), 1, text)
            self.assertRegex(got[0], r"^include/ns/D\.h:[5-7]: the override of ns::CVar::vf_0x20 needs", got)
        # an untied same-named function is no row's: the check leaves it to the placeholder figures
        self.assertEqual(self.check(self.DERIVED.replace(" const override;", " const;")), [])

    def test_the_comment_names_the_slot_whole(self):   # review round, fix 3
        for longer in ("(ns::CVar::vf_0x200)", "(ns::CVar::vf_0x20a)", "(ns::CVar::vf_0x20_old)"):
            got = self.check(self.DERIVED.replace("(ns::CVar::vf_0x20)", longer))
            self.assertEqual(len(got), 1, longer)
        self.assertEqual(self.check(self.DERIVED.replace("(ns::CVar::vf_0x20)", "(ns::CVar::vf_0x20, slot 4)")), [])


class OverrideChains(unittest.TestCase):
    """Review round of the override rule: every class on a followed chain is held as the listed class is."""

    ALLOC = {"base::IAllocator": frozenset({"vf_0x60"})}
    GAME_B = {"include/game/B.h": "namespace game { struct B : base::IAllocator {}; }\n"}

    def ties(self, code: str, files: dict[str, str]) -> list[str]:
        with tree(None, files) as d:
            s = du.spans(du.strip(code), self.ALLOC, "src/a.cpp", {}, du.Hierarchy(Path(d)))
        return [s[k] for k in sorted(s)]

    def test_a_shadowed_intermediate_base_refuses(self):   # fix 1
        tied = "namespace game { struct D : B { void vf_0x60(int) override; }; }"
        self.assertEqual(self.ties(tied, self.GAME_B), ["base::IAllocator::vf_0x60"])
        for code in ("namespace game { struct Outer { struct B { virtual void vf_0x60(int); };"
                     " struct D : B { void vf_0x60(int) override; }; }; }",
                     "namespace game { struct Outer { struct B {}; struct D : B { void vf_0x60(int) override; }; }; }",
                     "namespace game { using B = Other; struct D : B { void vf_0x60(int) override; }; }",
                     "namespace game { typedef Other B; struct D : B { void vf_0x60(int) override; }; }",
                     "namespace x { using B = Other; struct D : B { void vf_0x60(int) override; }; }"):
            self.assertEqual(self.ties(code, self.GAME_B), [], code)

    def test_an_intermediate_that_declares_the_slot_refuses(self):   # fix 2
        own = ("namespace base { struct M : IAllocator { virtual void vf_0x60(int); };"
               " struct D : M { void vf_0x60(int) override; }; }")
        self.assertEqual(self.ties(own, {"src/m.cpp": own}), [])
        plain = own.replace(" virtual void vf_0x60(int); ", " ")
        self.assertEqual(self.ties(plain, {"src/m.cpp": plain}), ["base::IAllocator::vf_0x60"])
        over = own.replace("virtual void vf_0x60(int);", "void vf_0x60(int) override;")
        self.assertEqual(self.ties(over, {"src/m.cpp": over}), ["base::IAllocator::vf_0x60"] * 2)
        # a data member of the slot's name on the way refuses as well
        field = own.replace("virtual void vf_0x60(int);", "int vf_0x60;")
        self.assertEqual(self.ties(field, {"src/m.cpp": field}), [])

    def test_a_head_the_pattern_does_not_read_refuses(self):   # fix 4
        tied = "namespace game { struct D : B { void vf_0x60(int) override; }; }"
        for head in ("struct alignas(16) B : Other {};", "struct __attribute__((aligned(16))) B {};",
                     "struct [[deprecated]] B final {};"):
            files = dict(self.GAME_B, **{"src/b.cpp": "namespace game { " + head + " }\n"})
            self.assertEqual(self.ties(tied, files), [], head)
            self.assertEqual(self.ties("namespace game { " + head + " }\n" + tied, self.GAME_B), [], head)
        # a template head or a function returning a struct is not an unread head of the name
        files = dict(self.GAME_B, **{"src/t.cpp": "template <class T> struct Holder : T {};\n"
                                                  "struct B* make() { return nullptr; }\n"})
        self.assertEqual(self.ties(tied, files), ["base::IAllocator::vf_0x60"])


ROW = {"class": "ns::CVar", "member": "field_0xa9", "kind": "name", "header": "include/ns/CVar.h",
       "date": "2026-12-05", "decided_by": "#960", "evidence": "A whole-binary scan found one writer and no reader.", "uses": ""}


class Rows(unittest.TestCase):
    def test_a_good_row(self):
        self.assertEqual(du.row_problems([ROW]), [])
        self.assertEqual(du.index([ROW]), {"ns::CVar": frozenset({"field_0xa9"})})

    def test_only_neutral_member_and_slot_names(self):
        for member in ("pad_0x40", "fn_7100000001", "UnkThing", "g_unk_7101d47108", "CVar", "inherited",
                       "field_0xA9", "unk_7101d47108"):
            got = du.row_problems([dict(ROW, member=member)])
            self.assertEqual(len(got), 1, member)
            self.assertIn("not a neutral member or slot placeholder", got[0])
        for member in ("field_0x8", "unk_0x10", "vf_0x20", "vf_4"):
            self.assertEqual(du.row_problems([dict(ROW, member=member)]), [], member)

    def test_evidence_date_header_columns_and_duplicates(self):
        self.assertIn("evidence", du.row_problems([dict(ROW, evidence="")])[0])
        self.assertIn("evidence", du.row_problems([dict(ROW, evidence="no reader")])[0])
        self.assertIn("date", du.row_problems([dict(ROW, date="5 Dec")])[0])
        self.assertIn("header", du.row_problems([dict(ROW, header="src/x.cpp")])[0])
        self.assertIn("columns", du.row_problems([{k: v for k, v in ROW.items() if k != "evidence"}])[0])
        self.assertIn("listed twice", du.row_problems([ROW, dict(ROW)])[0])

    def test_decided_by_names_the_pull_request_that_added_the_row(self):
        # Issue #1173: each row says which pull request decided it, the one whose description records the search.
        for bad in ("", "960", "PR 960", "#", "#0", "#09", "#960 #972", "owner"):
            got = du.row_problems([dict(ROW, decided_by=bad)])
            self.assertEqual(len(got), 1, bad)
            self.assertIn("decided_by", got[0])
        self.assertIn("columns", du.row_problems([{k: v for k, v in ROW.items() if k != "decided_by"}])[0])
        self.assertEqual(du.row_problems([dict(ROW, decided_by=" #1215 ")]), [])

    def test_every_committed_row_names_its_pull_request(self):
        rows = du.read()
        self.assertTrue(rows)
        self.assertEqual([p for p in du.row_problems(rows) if "decided_by" in p], [])


HEADER = """\
#pragma once
namespace ns {
struct CVar {
    bool inherited;
    // Documented unknown (data/documented_unknowns.csv): set once, read nowhere.
    bool field_0xa9;
    // Slot 4. Documented unknown: no caller.
    virtual bool vf_0x20() const;
};
}  // namespace ns
"""


def tree(header: str | None, files: dict[str, str] | None = None) -> tempfile.TemporaryDirectory:
    d = tempfile.TemporaryDirectory()
    root = Path(d.name)
    if header is not None:
        (root / "include" / "ns").mkdir(parents=True)
        (root / "include" / "ns" / "CVar.h").write_text(header, encoding="utf-8")
    for rel, text in (files or {}).items():
        (root / rel).parent.mkdir(parents=True, exist_ok=True)
        (root / rel).write_text(text, encoding="utf-8")
    return d


class Source(unittest.TestCase):
    def check(self, header: str | None, **row) -> list[str]:
        with tree(header) as d:
            return du.source_problems([dict(ROW, **row)], Path(d))

    def test_agrees(self):
        self.assertEqual(self.check(HEADER), [])
        self.assertEqual(self.check(HEADER, member="vf_0x20"), [])

    def test_the_header_is_gone(self):
        self.assertIn("does not exist", self.check(None)[0])

    def test_the_class_or_its_namespace_is_gone(self):
        self.assertIn("does not define class", self.check(HEADER.replace("CVar", "CVariable"))[0])
        self.assertIn("does not define class", self.check(HEADER, **{"class": "other::CVar"})[0])

    def test_a_class_outside_its_namespace(self):   # finding 6
        text = ("#pragma once\nnamespace ns { namespace reflection {} }\nstruct CVar {\n"
                "    // Documented unknown: no reader.\n    bool field_0xa9;\n};\n")
        self.assertIn("does not define class", self.check(text)[0])

    def test_the_member_was_renamed(self):
        self.assertIn("declares no member", self.check(HEADER.replace("bool field_0xa9", "bool shown"))[0])
        # a mention in a comment is not a declaration
        self.assertIn("declares no member", self.check(HEADER, member="field_0xb1")[0])

    def test_a_nested_type_s_member_or_a_use_is_not_the_class_s(self):   # finding 6
        nested = HEADER.replace("    bool field_0xa9;\n", "    struct In {\n        bool field_0xa9;\n    };\n")
        self.assertIn("declares no member", self.check(nested)[0])
        used = HEADER.replace("    bool field_0xa9;\n", "    bool Get(CVar* o) { return o->field_0xa9; }\n")
        self.assertIn("declares no member", self.check(used)[0])

    def test_the_comment_must_be_directly_above(self):
        text = HEADER.replace("    // Documented unknown (data/documented_unknowns.csv): set once, read nowhere.\n", "")
        self.assertIn("does not say", self.check(text)[0])
        text = HEADER.replace("read nowhere.\n", "read nowhere.\n\n")
        self.assertIn("does not say", self.check(text)[0])


POINTEE = dict(ROW, member="handlers", kind="pointee",
               evidence="Stored only by one maker whose table has no typeinfo and no reflection.")
POINTEE_HEADER = HEADER.replace(
    "    bool inherited;\n",
    "    bool inherited;\n"
    "    // Pointee's class not known yet: the handlers (the name is inferred)\n"
    "    void* handlers = nullptr;\n")


class Pointees(unittest.TestCase):
    """Kind `pointee` (owner, 2026-12-11: recorded unknown pointees count as readable): a pointer member whose
    pointee's class is not known, held to its header but tying no name."""

    def check(self, header: str, **row) -> list[str]:
        with tree(header) as d:
            return du.problems([dict(POINTEE, **row)], Path(d))

    def test_a_good_row(self):
        self.assertEqual(du.row_problems([POINTEE]), [])
        self.assertEqual(self.check(POINTEE_HEADER), [])
        self.assertEqual(du.pointee_index([POINTEE, ROW]), {"ns::CVar": frozenset({"handlers"})})
        self.assertEqual(du.index([POINTEE, ROW]), {"ns::CVar": frozenset({"field_0xa9"})})   # ties no name
        self.assertEqual(du.uses_index([POINTEE]), {})

    def test_the_kind_column(self):
        self.assertIn("kind", du.row_problems([dict(ROW, kind="type")])[0])
        self.assertIn("columns", du.row_problems([{k: v for k, v in ROW.items() if k != "kind"}])[0])
        # the same member may be both: its name and its pointee's class unknown
        self.assertEqual(du.row_problems([ROW, dict(ROW, kind="pointee")]), [])

    def test_a_pointee_row_is_a_data_member_with_no_uses(self):
        self.assertIn("not a data member", du.row_problems([dict(POINTEE, member="vf_0x20")])[0])
        self.assertIn("not a data member", du.row_problems([dict(POINTEE, member="a::b")])[0])
        self.assertIn("lists no uses", du.row_problems([dict(POINTEE, uses="src/a.cpp")])[0])

    NOTE = "    // Pointee's class not known yet: the handlers (the name is inferred)\n"

    def test_the_comment_must_open_with_the_phrase(self):
        missing = "does not open with \"Pointee's class not known yet\""
        self.assertIn(missing, self.check(POINTEE_HEADER.replace(self.NOTE, ""))[0])
        # a documented-unknown comment is the other kind's
        text = POINTEE_HEADER.replace("Pointee's class not known yet", "Documented unknown")
        self.assertIn(missing, self.check(text)[0])
        # buried mid-comment
        text = POINTEE_HEADER.replace(self.NOTE, "    // The handlers. Pointee's class not known yet, it seems.\n")
        self.assertIn(missing, self.check(text)[0])
        # opening an earlier line of the comment, not the one directly above the member
        text = POINTEE_HEADER.replace(self.NOTE, self.NOTE + "    // (more about the handlers)\n")
        self.assertIn(missing, self.check(text)[0])
        # any case, any spacing after the slashes
        self.assertEqual(self.check(POINTEE_HEADER.replace("// Pointee's", "//pointee's")), [])

    def test_only_a_non_static_data_member_declared_exactly_void_pointer(self):
        def got(decl):
            return self.check(POINTEE_HEADER.replace("    void* handlers = nullptr;\n", f"    {decl}\n"))
        for decl in ("void *handlers;", "const void* handlers;", "void* const handlers{};", "mutable void* handlers;",
                     "public: void* handlers;"):
            self.assertEqual(got(decl), [], decl)
        for decl in ("CHandler* handlers;", "base::FixedVector<void*, 3> handlers;", "Dict<void*, CFoo*> handlers;",
                     "Dict<CFoo*, void*> handlers;", "static void* handlers;", "void** handlers;"):
            problems = got(decl)
            self.assertEqual(len(problems), 1, (decl, problems))
            self.assertIn("not a non-static data member declared exactly void*", problems[0], decl)
        method = got("void* handlers();")   # a method: not a member the row can be about, however it is read
        self.assertEqual(len(method), 1, method)
        self.assertTrue("declares no member" in method[0] or "exactly void*" in method[0], method)

    def test_the_member_was_renamed(self):
        self.assertIn("declares no member", self.check(POINTEE_HEADER, member="others")[0])


class Tree(unittest.TestCase):
    """The tree holds one type of each listed class's name (finding 3)."""

    def check(self, files: dict[str, str]) -> list[str]:
        with tree(HEADER, files) as d:
            return du.tree_problems([ROW], Path(d))

    def test_clean(self):
        self.assertEqual(self.check({"src/a.cpp": '#include "ns/CVar.h"\nnamespace ns { struct CVar; }\n'
                                                  "void f(ns::CVar* v) { v->field_0xa9 = 1; }\n"
                                                  "struct S { friend class CVar; };\n"
                                                  "struct T { friend  class CVar; friend\n  struct CVar; };\n"}), [])

    def test_lib_is_scanned(self):   # round 3, item F
        self.assertTrue(self.check({"lib/x/a.h": "using CVar = int;\n"})[0].startswith("lib/x/a.h:1: aliases"))

    def test_each_kind_of_other_type(self):
        got = self.check({"src/a.cpp": "namespace game { struct CVar { int x; }; }\n",
                          "src/b.cpp": "using CVar = int;\n",
                          "include/c.h": "typedef struct Foo CVar;\n",
                          "drafts/d.cpp": "template <class CVar> struct Box {};\n",
                          "src/e.cpp": "struct CVar;\n",
                          "src/f.cpp": "namespace ns { struct CVar { bool field_0xa9; }; }\n"})
        self.assertEqual(len(got), 6, got)
        for text in ("src/a.cpp:1: defines a type named CVar (game::CVar)", "src/b.cpp:1: aliases the name CVar",
                     "include/c.h:1: aliases the name CVar", "drafts/d.cpp:1: uses CVar as a template parameter",
                     "src/e.cpp:1: declares a CVar outside ns", "src/f.cpp:1: defines ns::CVar outside include/ns/CVar.h"):
            self.assertTrue(any(g.startswith(text) for g in got), text)


class QualifiedNames(unittest.TestCase):
    """A row matches its class by qualified name: a class of the same short name strictly inside the row's scope
    (a nested class, or the reflection generator's namespace spelling of one) is another class, not a clash. A
    text that spells its holder's family is undecided and ties only the class's own block and `::` names; any
    other text ties as before; anything else that shares the name still refuses."""

    OUTER = {"CActorDef": frozenset({"field_0x68", "vf_0x20"})}
    INNER = {"CCutSceneDef::CActorDef": frozenset({"field_0x68"})}
    DEF = "struct CActorDef {\n    // Documented unknown: no reader.\n    bool field_0x68;\n    virtual void vf_0x20();\n};\n"
    NESTED = "struct CCutSceneDef {\n    struct CActorDef { bool field_0x68; };\n    void h(CActorDef* a);\n};\n"
    GENERATED = "namespace CCutSceneDef { class CActorDef; }\n"
    HEADER = "include/reflected/CActorDef.h"
    ROW = {"class": "CActorDef", "member": "field_0x68", "kind": "name", "header": HEADER, "date": "2026-12-08",
           "decided_by": "#1134", "evidence": "A whole-binary scan found one writer and no reader.", "uses": ""}

    def ties(self, code: str, table=None, files: dict[str, str] | None = None) -> list[str]:
        table = self.OUTER if table is None else table
        uses = {(q, m): frozenset({"src/a.cpp"}) for q, ms in table.items() for m in ms}
        if files is None:
            s = du.spans(du.strip(code), table, "src/a.cpp", uses)
        else:
            with tree(None, files) as d:
                s = du.spans(du.strip(code), table, "src/a.cpp", uses, du.Hierarchy(Path(d)))
        return [s[k] for k in sorted(s)]

    def check(self, files: dict[str, str], rows=None) -> list[str]:
        with tree(None, dict({self.HEADER: self.DEF}, **files)) as d:
            return du.problems([self.ROW] if rows is None else rows, Path(d))

    # (a) a nested class of the same short name no longer blocks the row
    def test_a_nested_class_does_not_block_the_row(self):
        use = "void f(CActorDef* a) { a->field_0x68 = 1; }\nvoid k() { auto p = &CActorDef::field_0x68; }\n"
        # a text that does not spell the holder ties as before, with the nested class elsewhere in the tree
        for other in (self.NESTED, self.GENERATED, "namespace CCutSceneDef::CActorDef { int k; }\n"):
            files = {"include/reflected/CCutSceneDef.h": other}
            self.assertEqual(self.ties(self.DEF + use, files=files),
                             ["CActorDef::field_0x68", "CActorDef::vf_0x20", "CActorDef::field_0x68",
                              "CActorDef::field_0x68"], other)
            # a text that spells it is undecided: the class's own block only
            self.assertEqual(self.ties(self.DEF + other + use, files=files),
                             ["CActorDef::field_0x68", "CActorDef::vf_0x20"], other)
        # not even a name written from the global scope ties there (the shortcut was dropped, review round 3)
        self.assertEqual(self.ties(self.NESTED + "void k() { auto p = &::CActorDef::field_0x68; }\n"
                                   "void g(::CActorDef* a) { a->field_0x68 = 1; }"), [])
        # in a text that does not spell the holder, it ties as before
        self.assertEqual(self.ties("void k() { auto p = &::CActorDef::field_0x68; }\n"
                                   "void g(::CActorDef* a) { a->field_0x68 = 1; }"),
                         ["CActorDef::field_0x68", "CActorDef::field_0x68"])

    def test_the_check_accepts_the_row_beside_a_nested_class(self):
        files = {"src/reflection/k.cpp": self.GENERATED + "void f(CCutSceneDef::CActorDef* a);\n",
                 "include/reflected/CCutSceneDef.h": "#pragma once\n" + self.NESTED,
                 "src/game/a.cpp": "void f(CActorDef* a) { a->field_0x68 = 1; }\n"}
        self.assertEqual(self.check(files), [])   # the use through a variable is reported only (unlisted_uses)
        with tree(None, dict({self.HEADER: self.DEF}, **files)) as d:
            got = du.unlisted_uses([self.ROW], Path(d))
        self.assertEqual(len(got), 1, got)
        self.assertTrue(got[0].startswith("src/game/a.cpp:1: a use of CActorDef::field_0x68 through a variable"), got)
        self.assertEqual(self.check(files, [dict(self.ROW, uses="src/game/a.cpp")]), [])
        with tree(None, dict({self.HEADER: self.DEF}, **files)) as d:
            self.assertEqual(du.undecided_files([self.ROW], Path(d)),
                             {"CActorDef": ["src/reflection/k.cpp", "include/reflected/CCutSceneDef.h"]})
        # a use of the member name in an undecided file is refused, however the class is written
        for written in ("CActorDef", "::CActorDef"):
            files["src/game/b.cpp"] = f"void CCutSceneDef::h({written}* a) {{ a->field_0x68 = 1; }}\n"
            got = self.check(files, [dict(self.ROW, uses="src/game/a.cpp")])
            self.assertEqual(len(got), 1, got)
            self.assertTrue(got[0].startswith("src/game/b.cpp:1: field_0x68 here may belong to another class"), got)
        # for a row at the global scope, a class in any namespace is inside its scope as well; a sibling
        # namespace's class beside a namespaced row still clashes (Tree.test_each_kind_of_other_type)
        self.assertEqual(self.check({"src/x.cpp": "namespace game { struct CActorDef {}; struct CActorDef; }\n"}), [])

    # (b) a second class of the same qualified name, or one in reach of the row's scope, still refuses
    def test_conflicting_definitions_still_refuse(self):
        got = self.check({"src/x.cpp": "struct CActorDef { int y; };\n"})
        self.assertEqual(got, ["src/x.cpp:1: defines CActorDef outside include/reflected/CActorDef.h "
                               "(its definition there: include/reflected/CActorDef.h:1)"])
        got = self.check({self.HEADER: self.DEF + "struct CActorDef { int y; };\n"})
        self.assertEqual(len(got), 1, got)
        self.assertIn("defines CActorDef more than once in include/reflected/CActorDef.h (lines 1, 6)", got[0])
        for text, says in (("namespace { struct CActorDef {}; }\n", "defines a type named CActorDef ((anonymous)::CActorDef)"),
                           ("namespace CCutSceneDef { inline namespace v1 { struct CActorDef {}; } }\n",
                            "defines a type named CActorDef (CCutSceneDef::v1::CActorDef)"),
                           ("void f() { struct CActorDef {}; }\n", "defines a type named CActorDef (in a body)"),
                           ("void f() { struct CActorDef; }\n", "declares a CActorDef outside the global"),
                           (self.GENERATED + "using namespace CCutSceneDef;\n", "`using namespace` of a name that may"),
                           (self.GENERATED + "using CCutSceneDef::CActorDef;\n",
                            "brings CCutSceneDef::CActorDef into scope (using), which is not plainly CActorDef"),
                           ("using CActorDef = int;\n", "aliases the name CActorDef")):
            got = self.check({"src/x.cpp": text})
            self.assertEqual(len(got), 1, (text, got))
            self.assertIn(says, got[0], text)
        # a row for the nested class: the outer class is not inside its scope, so it clashes as before
        inner = dict(self.ROW, **{"class": "CCutSceneDef::CActorDef", "header": "include/reflected/CCutSceneDef.h"})
        with tree(None, {"include/reflected/CCutSceneDef.h": self.NESTED, self.HEADER: self.DEF}) as d:
            got = du.tree_problems([inner], Path(d))
        self.assertEqual(len(got), 1, got)
        self.assertIn("defines a type named CActorDef (CActorDef) besides CCutSceneDef::CActorDef", got[0])

    # (c) a variable of one class's type is no use of the other's member
    def test_a_variable_of_the_nested_class_is_not_the_outer_s(self):
        for code in ("void f(CCutSceneDef::CActorDef* a) { a->field_0x68 = 1; }",
                     "namespace CCutSceneDef { void f(CActorDef* a) { a->field_0x68 = 1; } }",
                     "void CCutSceneDef::h(CActorDef* a) { a->field_0x68 = 1; }",
                     "void CCutSceneDef::h(Foo* b) { CActorDef* a = b->d; a->field_0x68 = 1; }",
                     "void CCutSceneDef::h(Foo* b) { auto l = [&] { CActorDef* a = b->d; a->field_0x68 = 1; }; }",
                     "struct CCutSceneDef { struct CActorDef { int k; }; void g(CActorDef* a) { a->field_0x68 = 1; } };",
                     "struct D : CCutSceneDef { void g(CActorDef* a) { a->field_0x68 = 1; } };",
                     "void f() { auto p = &CCutSceneDef::CActorDef::field_0x68; }",
                     "namespace CCutSceneDef { void k() { auto p = &CActorDef::field_0x68; } }",
                     "namespace CCutSceneDef { void CActorDef::g() { field_0x68 = 1; } }",
                     "using namespace CCutSceneDef;\nvoid f(CActorDef* a) { a->field_0x68 = 1; }"):
            self.assertEqual(self.ties(self.GENERATED + code), [], code)
            self.assertEqual(self.ties(self.DEF + self.NESTED + code), ["CActorDef::field_0x68", "CActorDef::vf_0x20"],
                             code)   # the outer class's own declarations only
        # the nested class declared only elsewhere in the tree: the tree is what refuses it
        code = "namespace CCutSceneDef { void f(CActorDef* a) { a->field_0x68 = 1; } }"
        self.assertEqual(self.ties(code), ["CActorDef::field_0x68"])   # no tree: nothing shows the other class
        self.assertEqual(self.ties(code, files={"src/reflection/k.cpp": self.GENERATED}), [])
        with tree(None, {self.HEADER: self.DEF, "src/reflection/k.cpp": self.GENERATED, "src/a.cpp": code}) as d:
            self.assertEqual(du.unlisted_uses([self.ROW], Path(d)), [])   # nothing tied, nothing to report

    def test_and_vice_versa(self):
        code = self.DEF + self.NESTED + "void f(CActorDef* a, CCutSceneDef::CActorDef* b) { a->field_0x68 = 1; }\n" \
                                        "void g(CCutSceneDef::CActorDef* b) { b->field_0x68 = 1; }\n"
        # the nested row: the outer class shares its short name from outside its scope, so nothing ties
        self.assertEqual(self.ties(code, self.INNER), [])
        # both rows: the outer variable is the outer class's use only, the nested one is no one's
        both = dict(self.OUTER, **self.INNER)
        self.assertEqual(self.ties(code, both), ["CActorDef::field_0x68", "CActorDef::vf_0x20"])   # undecided
        self.assertEqual(self.ties(code.replace("a->", "a->x; ::CActorDef* c; c->"), both),
                         ["CActorDef::field_0x68", "CActorDef::vf_0x20"])   # not even through `::CActorDef`
        # the nested row alone, in a text that holds only the nested class
        self.assertEqual(self.ties(self.NESTED + "void g(CCutSceneDef::CActorDef* b) { b->field_0x68 = 1; }",
                                   self.INNER), ["CCutSceneDef::CActorDef::field_0x68"] * 2)

    def test_the_override_rule_keeps_refusing_beside_a_nested_class(self):
        derived = "struct D : CActorDef { void vf_0x20() override; };\n"
        self.assertEqual(self.ties(self.DEF + derived), ["CActorDef::field_0x68", "CActorDef::vf_0x20",
                                                         "CActorDef::vf_0x20"])
        self.assertEqual(self.ties(self.DEF + self.NESTED + derived), ["CActorDef::field_0x68", "CActorDef::vf_0x20"])
        files = {"src/reflection/k.cpp": self.GENERATED}
        self.assertEqual(self.ties(self.DEF + "namespace CCutSceneDef { " + derived + " }", files=files),
                         ["CActorDef::field_0x68", "CActorDef::vf_0x20"])
        # in a text undecided for the class (it spells the holder, defined elsewhere), no base ties, bare or
        # written from the global scope
        files = {"include/reflected/CCutSceneDef.h": self.NESTED}
        text = self.DEF + "void CCutSceneDef::h(CCutSceneDef* p);\n" + derived
        self.assertEqual(self.ties(text, files=files), ["CActorDef::field_0x68", "CActorDef::vf_0x20"])
        self.assertEqual(self.ties(text.replace(": CActorDef", ": ::CActorDef"), files=files),
                         ["CActorDef::field_0x68", "CActorDef::vf_0x20"])
        # and outside it, a rooted base ties as before
        self.assertEqual(self.ties(self.DEF + derived.replace(": CActorDef", ": ::CActorDef"), files=files),
                         ["CActorDef::field_0x68", "CActorDef::vf_0x20", "CActorDef::vf_0x20"])


class QualifiedNamesReview(unittest.TestCase):
    """The adversarial review of the qualified-name rule (2026-12-08): four places where C++ lookup finds the
    other class of the name and the first version tied the listed one. Wherever the pattern cannot decide, it
    refuses."""

    DEF = QualifiedNames.DEF.replace("    virtual", "    // Documented unknown: no caller.\n    virtual")
    HEADER = QualifiedNames.HEADER
    ROWS = [dict(QualifiedNames.ROW, member="field_0x68"), dict(QualifiedNames.ROW, member="vf_0x20")]
    OUTER_T = "template<class T> struct Outer {\n  struct CActorDef { bool field_0x68; };\n  void f(CActorDef* p);\n};\n"

    def run_on(self, files: dict[str, str], focus: str, rows=None):
        """(--check's problems, the lines of the ties in `focus`) over a temporary tree holding the listed class."""
        rows = self.ROWS if rows is None else rows
        with tree(None, dict({self.HEADER: self.DEF}, **files)) as d:
            code = du.strip((Path(d) / focus).read_text(encoding="utf-8"))
            s = du.spans(code, du.index(rows), focus, du.uses_index(rows), du.Hierarchy(Path(d)))
            return du.problems(rows, Path(d)), [code.count("\n", 0, o) + 1 for o in sorted(s)]

    # Each review fixture (2026-12-08, rounds 1 and 2): (files, the `uses` of field_0x68, the file looked at).
    # Every one names the nested class or another class of the name somewhere C++ lookup reaches; the rule must
    # refuse it (a --check problem) or tie nothing there.
    HOLDER = "struct CCutSceneDef {\n  struct CActorDef { bool field_0x68; };\n"
    GAME = {"include/game/G.h": "namespace game { struct CActorDef { bool field_0x68; }; }\n"}
    ATTACKS = {
        # round 1
        "A1 member of a class template, out of line": ({"include/Outer.h": OUTER_T, "src/x.cpp":
            "template<class T> void Outer<T>::f(CActorDef* p) { auto m = &CActorDef::field_0x68; }\n"}, "", "src/x.cpp"),
        "A1b the same through a variable, file listed": ({"include/Outer.h": OUTER_T, "src/x.cpp":
            "template<class T> void Outer<T>::f(CActorDef* p) { p->field_0x68 = 1; }\n"}, "src/x.cpp", "src/x.cpp"),
        "A2 using-declaration through a namespace alias": (dict(GAME, **{"src/y.cpp":
            "namespace G = game;\nnamespace other {\nusing G::CActorDef;\nvoid f() { auto m = &CActorDef::field_0x68; }\n}\n"}),
            "", "src/y.cpp"),
        "A2c using-declaration of another namespace's class": (dict(GAME, **{"src/y.cpp":
            "namespace other {\nusing game::CActorDef;\nvoid f() { auto m = &CActorDef::field_0x68; }\n}\n"}), "", "src/y.cpp"),
        "A2b using namespace through an alias": ({"src/y.cpp":
            "namespace other {\nnamespace inner { struct CActorDef { bool field_0x68; }; }\n"
            "namespace I = inner;\nusing namespace I;\nvoid f() { auto m = &CActorDef::field_0x68; }\n}\n"}, "", "src/y.cpp"),
        "A3 base clause of a class defined with a qualified name": ({
            "include/CCutSceneDef.h": "struct CCutSceneDef { struct CActorDef; struct E; };\n",
            "include/CCutSceneDef_A.h": "struct CCutSceneDef::CActorDef { virtual void vf_0x20(); };\n",
            "src/e.cpp": "struct CCutSceneDef::E : CActorDef {\n"
                         "    // Documented unknown (CActorDef::vf_0x20): empty.\n    void vf_0x20() override;\n};\n"},
            "", "src/e.cpp"),
        "A4 initializer of a static member": ({"include/CCutSceneDef.h": HOLDER + "  static bool s_b;\n};\n",
            "src/s.cpp": "bool CCutSceneDef::s_b = sizeof(CActorDef::field_0x68) == 1;\n"}, "", "src/s.cpp"),
        "C1 out-of-line member of the holder": ({"include/CCutSceneDef.h": HOLDER + "  void f(CActorDef* p);\n};\n",
            "src/x.cpp": "void CCutSceneDef::f(CActorDef* p) { p->field_0x68 = 1; auto m = &CActorDef::field_0x68; }\n"},
            "src/x.cpp", "src/x.cpp"),
        "C2 out-of-line member of a class derived from the holder": ({
            "include/CCutSceneDef.h": HOLDER + "};\nstruct D : CCutSceneDef { void g(); };\n",
            "src/x.cpp": "void D::g() { auto m = &CActorDef::field_0x68; }\n"}, "", "src/x.cpp"),
        "C4 the nested class derives from the listed one": ({
            "include/CCutSceneDef.h": "struct CCutSceneDef {\n  struct CActorDef : ::CActorDef { };\n};\n",
            "src/e.cpp": "struct E : CCutSceneDef::CActorDef {\n    // Documented unknown (CActorDef::vf_0x20): x.\n"
                         "    void vf_0x20() override;\n};\n"}, "", "src/e.cpp"),
        "C5 base of the nested name inside a class derived from the holder": ({
            "include/CCutSceneDef.h": "struct CCutSceneDef {\n  struct CActorDef { virtual void vf_0x20(); };\n};\n",
            "src/e.cpp": "struct D : CCutSceneDef {\n  struct E : CActorDef {\n    // Documented unknown (CActorDef::vf_0x20): x.\n"
                         "    void vf_0x20() override;\n  };\n};\n"}, "", "src/e.cpp"),
        "C6 inline namespace": ({"src/x.cpp": "namespace N { inline namespace v1 { struct CActorDef { bool field_0x68; }; } }\n"},
                                "", "src/x.cpp"),
        "C7 using namespace in a namespace": ({"src/y.cpp":
            "namespace other {\nnamespace inner { struct CActorDef { bool field_0x68; }; }\n"
            "using namespace inner;\nvoid f() { auto m = &CActorDef::field_0x68; }\n}\n"}, "", "src/y.cpp"),
        "C8 a nested class made by a macro": ({"include/CCutSceneDef.h": "#define NEST(n) struct n { bool field_0x68; };\n"
            "struct CCutSceneDef {\n  NEST(CActorDef)\n  void g(CActorDef* a) { a->field_0x68 = 1; }\n};\n"},
            "include/CCutSceneDef.h", "include/CCutSceneDef.h"),
        "C10 a namespace's class, used inside it": (dict(GAME, **{"src/y.cpp":
            "namespace game { namespace sub { void f(CActorDef* a) { a->field_0x68 = 1; } } }\n"}), "src/y.cpp", "src/y.cpp"),
        # round 2
        "B1 nested template qualifier": ({"include/A.h": "template<class T> struct A {\n  struct CActorDef { bool field_0x68; };\n"
            "  template<class U> struct B { void f(); };\n};\n", "src/x.cpp":
            "template<class T> template<class U> void A<T>::B<U>::f() { auto m = &CActorDef::field_0x68; }\n"}, "", "src/x.cpp"),
        "B1b template argument with parentheses": ({"include/A.h": "template<int N> struct Outer {\n"
            "  struct CActorDef { bool field_0x68; };\n  void f();\n};\n", "src/x.cpp":
            "template<> void Outer<sizeof(int)>::f() { auto m = &CActorDef::field_0x68; }\n"}, "", "src/x.cpp"),
        "B2 using-declaration through an alias in a body": (dict(GAME, **{"src/y.cpp":
            "namespace G = game;\nvoid f() { using G::CActorDef; auto m = &CActorDef::field_0x68; }\n"}), "", "src/y.cpp"),
        "B2b using-declaration in a class body": ({"include/game/G.h":
            "namespace game { struct Base { struct CActorDef { bool field_0x68; }; }; }\n", "src/y.cpp":
            "struct D : game::Base { using game::Base::CActorDef; void g() { auto m = &CActorDef::field_0x68; } };\n"},
            "", "src/y.cpp"),
        "B3 alias of an alias, using namespace": ({"src/y.cpp": "namespace other {\nnamespace inner { struct CActorDef "
            "{ bool field_0x68; }; }\nnamespace I = inner;\nnamespace J = I;\nusing namespace J;\n"
            "void f() { auto m = &CActorDef::field_0x68; }\n}\n"}, "", "src/y.cpp"),
        "B3b alias of an alias, using-declaration": (dict(GAME, **{"src/y.cpp": "namespace G = game;\nnamespace H = G;\n"
            "namespace other { using H::CActorDef; void f() { auto m = &CActorDef::field_0x68; } }\n"}), "", "src/y.cpp"),
        "B3c alias of an alias across files": ({"include/al.h": "namespace other { namespace inner { struct CActorDef "
            "{ bool field_0x68; }; }\nnamespace I = inner; }\n", "src/y.cpp":
            "namespace other {\nnamespace J = I;\nusing namespace J;\nvoid f() { auto m = &CActorDef::field_0x68; }\n}\n"},
            "", "src/y.cpp"),
        "B4 base clause over lines": ({"include/CCutSceneDef.h": "struct CCutSceneDef { struct CActorDef; struct E; };\n",
            "include/CCutSceneDef_A.h": "struct CCutSceneDef::CActorDef { virtual void vf_0x20(); };\n",
            "src/e.cpp": "struct CCutSceneDef::E final\n    : public\n      CActorDef\n{\n"
                         "    // Documented unknown (CActorDef::vf_0x20): empty.\n    void vf_0x20() override;\n};\n"},
            "", "src/e.cpp"),
        "B4b out-of-line nested class with an alignas head": ({"include/CCutSceneDef.h": HOLDER + "  struct E;\n};\n",
            "src/e.cpp": "struct alignas(8) CCutSceneDef::E {\n  void g() { auto m = &CActorDef::field_0x68; }\n};\n"},
            "", "src/e.cpp"),
        "B5 in-class initializers": ({"include/CCutSceneDef.h": HOLDER + "  static constexpr int s = "
            "sizeof(CActorDef::field_0x68);\n  int d = sizeof(CActorDef::field_0x68);\n};\n"}, "", "include/CCutSceneDef.h"),
        "B6 static array member": ({"include/CCutSceneDef.h": HOLDER + "  static int s_a[2];\n};\n",
            "src/s.cpp": "int CCutSceneDef::s_a[2] = { 0, sizeof(CActorDef::field_0x68) };\n"}, "", "src/s.cpp"),
        "B6b static member initialized by a lambda": ({"include/CCutSceneDef.h": HOLDER + "  static int (*s_f)();\n};\n",
            "src/s.cpp": "int (*CCutSceneDef::s_f)() = []() { return int(sizeof(CActorDef::field_0x68)); };\n"},
            "", "src/s.cpp"),
        "B7 return type outside, parameters inside": ({"include/CCutSceneDef.h": HOLDER + "  ::CActorDef* Get(CActorDef* p);\n};\n",
            "src/g.cpp": "CActorDef* CCutSceneDef::Get(CActorDef* p) { p->field_0x68 = 1; return nullptr; }\n"
                         "decltype(CActorDef::field_0x68) h();\n"}, "src/g.cpp", "src/g.cpp"),
        "B8 trailing return type": ({"include/CCutSceneDef.h": HOLDER + "  auto Get() -> decltype(CActorDef::field_0x68);\n};\n",
            "src/g.cpp": "auto CCutSceneDef::Get() -> decltype(CActorDef::field_0x68) { return 0; }\n"}, "", "src/g.cpp"),
        # round 3: the holder reached by another name, in a file that never spells it
        "D1 a class derived from the holder, in another file": ({"include/CCutSceneDef.h": HOLDER + "};\n",
            "include/D.h": "struct D : CCutSceneDef { void f(); };\n",
            "src/d.cpp": "void D::f() { CActorDef x; x.field_0x68 = 1; }\n"}, "src/d.cpp", "src/d.cpp"),
        "D2 a typedef of the holder": ({"include/CCutSceneDef.h": HOLDER + "  void f();\n};\ntypedef CCutSceneDef CS;\n",
            "src/d.cpp": "void CS::f() { CActorDef x; x.field_0x68 = 1; }\n"}, "src/d.cpp", "src/d.cpp"),
        "D3 a using alias of the holder": ({"include/CCutSceneDef.h": HOLDER + "  void f();\n};\nusing CS = CCutSceneDef;\n",
            "src/d.cpp": "void CS::f() { CActorDef x; x.field_0x68 = 1; }\n"}, "src/d.cpp", "src/d.cpp"),
        "D4 a macro that names the holder": ({"include/CCutSceneDef.h": HOLDER + "  void f();\n};\n#define IN_CS(f) void CCutSceneDef::f()\n",
            "src/d.cpp": "IN_CS(f) { CActorDef x; x.field_0x68 = 1; }\n"}, "src/d.cpp", "src/d.cpp"),
    }

    def test_every_review_fixture_refuses_or_ties_nothing(self):
        for name, (files, uses, focus) in self.ATTACKS.items():
            rows = [dict(self.ROWS[0], uses=uses), self.ROWS[1]]
            problems, lines = self.run_on(files, focus, rows)
            self.assertTrue(problems or not lines, (name, problems, lines))
            # and nothing in the focus file is tied but the listed class's own lines (none of these is in it)
            self.assertEqual(lines, [], name)

    # Round 3 (2026-12-08): a `::` that continues a qualifier after `)`, `>`, `]` or a name was read as a rooted
    # name. Each of these the old tool refused; each must fail --check and tie nothing, decided file or not.
    HOLDER_H = {"include/H.h": "struct CCutSceneDef {\n  struct CActorDef { bool field_0x68; };\n};\n"
                               "CCutSceneDef MakeHolder();\n#define H(x) x##SceneDef\n"}
    CONTINUED = {
        "E1 template-id qualifier": ({"include/A.h": "template<class T> struct Outer {\n  struct CActorDef "
            "{ bool field_0x68; };\n};\n", "src/x.cpp": "void f() { auto m = &Outer<int>::CActorDef::field_0x68; }\n"}, ""),
        "E2 decltype qualifier, no family word": (dict(HOLDER_H, **{"src/x.cpp":
            "void f() { auto h = MakeHolder(); auto m = &decltype(h)::CActorDef::field_0x68; }\n"}), ""),
        "E2b decltype qualifier with whitespace": (dict(HOLDER_H, **{"src/x.cpp":
            "void f() { auto h = MakeHolder(); auto m = &decltype(h) ::CActorDef::field_0x68; }\n"}), ""),
        "E2c decltype qualifier as a variable's type": (dict(HOLDER_H, **{"src/x.cpp":
            "void f() { auto h = MakeHolder(); decltype(h) :: CActorDef* a = nullptr; a->field_0x68 = 1; }\n"}),
            "src/x.cpp"),
        "E3 token-pasting macro": (dict(HOLDER_H, **{"src/x.cpp":
            "void f() { auto m = &H(CCut)::CActorDef::field_0x68; }\n"}), ""),
        "E4 decltype of the holder, undecided file": (dict(HOLDER_H, **{"src/x.cpp":
            "void f() { auto m = &decltype(CCutSceneDef())::CActorDef::field_0x68; }\n"}), ""),
        "E5 the rooted name inside the holder": ({"include/H.h": "struct CCutSceneDef {\n  struct CActorDef "
            "{ bool field_0x68; };\n  void g(::CActorDef* a) { a->field_0x68 = 1; }\n};\n"}, "include/H.h"),
        "E6 the nested-class route inside #if 0": ({"include/H.h": "#if 0\nstruct CCutSceneDef {\n  struct CActorDef "
            "{ bool field_0x68; };\n};\n#endif\n", "src/x.cpp":
            "#if 0\nvoid CCutSceneDef::g() { auto m = &CActorDef::field_0x68; }\n#endif\n"}, ""),
        "E6b an alias of the holder inside #ifdef": ({"include/H.h": "struct CCutSceneDef {\n  struct CActorDef "
            "{ bool field_0x68; };\n  void g();\n};\n#ifdef NEVER\ntypedef CCutSceneDef CS;\n#endif\n", "src/x.cpp":
            "#ifdef NEVER\nvoid CS::g() { auto m = &CActorDef::field_0x68; }\n#endif\n"}, ""),
        # final pass: a macro the tree defines standing before the name may expand to `::`
        "E7 an object-like macro before the name": (dict(HOLDER_H, **{"include/S.h": "#define SEP ::\n", "src/x.cpp":
            "void f() { auto h = MakeHolder(); auto m = &decltype(h) SEP CActorDef::field_0x68; }\n"}), ""),
        "E7b the same as a variable's type": (dict(HOLDER_H, **{"include/S.h": "#define SEP ::\n", "src/x.cpp":
            "void f() { auto h = MakeHolder(); decltype(h) SEP CActorDef* a = nullptr; a->field_0x68 = 1; }\n"}),
            "src/x.cpp"),
        "E7c a function-like macro before the name": (dict(HOLDER_H, **{"include/S.h": "#define Q(x) x::\n",
            "src/x.cpp": "void f() { auto h = MakeHolder(); auto m = &Q(decltype(h)) CActorDef::field_0x68; }\n"}), ""),
    }

    def test_a_macro_named_as_a_listed_class_refuses(self):
        files = dict(self.HOLDER_H, **{"include/M.h": "#define CActorDef CCutSceneDef::CActorDef\n",
                                       "src/x.cpp": "void f(CActorDef* a) { auto m = &CActorDef::field_0x68; }\n"})
        problems, _ = self.run_on(files, "src/x.cpp")
        self.assertIn("include/M.h:1: defines a macro named CActorDef, the short name of a listed class: no file may "
                      "redefine it", problems)

    def test_a_macro_named_as_a_listed_class_across_a_continued_line_refuses(self):   # final review, F3
        for text in ("#define \\\nCActorDef CCutSceneDef::CActorDef\n", "#  def\\\nine CAct\\\norDef X\n"):
            problems, _ = self.run_on(dict(self.HOLDER_H, **{"include/M.h": "int a;\n" + text}), "include/H.h")
            self.assertIn("include/M.h:2: defines a macro named CActorDef, the short name of a listed class: no file "
                          "may redefine it", problems, text)

    def test_a_macro_named_as_a_listed_class_in_port_or_the_flags_refuses(self):   # final review, F2
        problems, _ = self.run_on(dict(self.HOLDER_H, **{"port/src/m.h": "#define CActorDef int\n"}), "include/H.h")
        self.assertIn("port/src/m.h:1: defines a macro named CActorDef, the short name of a listed class: no file may "
                      "redefine it", problems)
        problems, _ = self.run_on(dict(self.HOLDER_H, **{"tools/buildcfg.py": "FLAGS = [\"-O2\",\n  \"-DCActorDef=int\"]\n"}),
                                  "include/H.h")
        self.assertIn("tools/buildcfg.py:2: defines a macro named CActorDef for every source (-D), the short name of a "
                      "listed class: no flag may redefine it", problems)

    def test_a_continued_qualifier_ties_nothing_and_refuses(self):
        for name, (files, uses) in self.CONTINUED.items():
            focus = next(f for f in files if f.startswith("src/")) if "src/x.cpp" in files else "include/H.h"
            rows = [dict(self.ROWS[0], uses=uses), self.ROWS[1]]
            problems, lines = self.run_on(files, focus, rows)
            self.assertEqual(lines, [], name)
            self.assertTrue(any("field_0x68" in p and focus in p for p in problems), (name, problems))

    def test_a_rooted_name_ties_only_where_nothing_continues_it(self):
        for code, want in (("void f() { auto m = &::CActorDef::field_0x68; }\n", [1]),
                           ("struct D { ::CActorDef* a; };\nvoid f(D d) { ::CActorDef* a = d.a; a->field_0x68 = 1; }\n",
                            [2])):
            rows = [dict(self.ROWS[0], uses="src/x.cpp" if "a->" in code else ""), self.ROWS[1]]
            self.assertEqual(self.run_on({"src/x.cpp": code}, "src/x.cpp", rows), ([], want), code)

    def test_without_the_holder_in_reach_it_ties_as_before(self):   # controls of D1 to D4
        for name in ("D1", "D2", "D3", "D4"):
            files, uses, focus = next(v for k, v in self.ATTACKS.items() if k.startswith(name))
            files = dict(files, **{focus: "void f() { CActorDef x; x.field_0x68 = 1; }\n"})
            rows = [dict(self.ROWS[0], uses=uses), self.ROWS[1]]
            self.assertEqual(self.run_on(files, focus, rows), ([], [1]), name)


@whole_tree   # (both read every source of the repository; documented_unknowns.py --check runs on main and nightly)
class Tool(unittest.TestCase):
    def test_the_table_in_this_repository_agrees_with_the_source(self):
        self.assertEqual(du.problems(), [])
        out = io.StringIO()
        with contextlib.redirect_stdout(out):
            self.assertEqual(tool.main(["--check"]), 0)
        self.assertIn("agreeing with the source", out.getvalue())

    def test_the_failing_path(self):   # finding 6
        rows = [dict(ROW, member="pad_0x40"), dict(ROW, evidence="")]
        out = io.StringIO()
        with mock.patch.object(tool.du, "read", lambda: rows), contextlib.redirect_stdout(out):
            self.assertEqual(tool.main(["--check"]), 1)
        text = out.getvalue()
        self.assertIn("not a neutral member or slot placeholder", text)
        self.assertRegex(text, r"\n\d+ problem\(s\) in data/documented_unknowns.csv\n$")


if __name__ == "__main__":
    unittest.main()
