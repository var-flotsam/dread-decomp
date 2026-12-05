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
from dread import documented_unknowns as du
import documented_unknowns as tool

TABLE = {"ns::CVar": frozenset({"field_0xa9"}), "ns::CFunc": frozenset({"field_0xb1", "vf_0x20"})}


def found(code: str) -> list[str]:
    s = du.spans(du.strip(code), TABLE)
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

    def test_comments_do_not_count(self):
        self.assertEqual(found("// ns::CVar* x; x->field_0xa9\nvoid f(Other* x) { x->field_0xa9 = 0; }"), [])

    def test_no_table_no_spans(self):
        self.assertEqual(du.spans("namespace ns { struct CVar { bool field_0xa9; }; }", {}), {})


ROW = {"class": "ns::CVar", "member": "field_0xa9", "header": "include/ns/CVar.h", "date": "2026-12-05",
       "evidence": "A whole-binary scan found one writer and no reader."}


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


class Tree(unittest.TestCase):
    """The tree holds one type of each listed class's name (finding 3)."""

    def check(self, files: dict[str, str]) -> list[str]:
        with tree(HEADER, files) as d:
            return du.tree_problems([ROW], Path(d))

    def test_clean(self):
        self.assertEqual(self.check({"src/a.cpp": '#include "ns/CVar.h"\nnamespace ns { struct CVar; }\n'
                                                  "void f(ns::CVar* v) { v->field_0xa9 = 1; }\n"
                                                  "struct S { friend class CVar; };\n"}), [])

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
