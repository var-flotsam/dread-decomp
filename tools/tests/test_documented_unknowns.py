"""tools/dread/documented_unknowns.py and tools/documented_unknowns.py: the documented-unknown table, the rule that
ties a listed name to its class, and the check against the source (made-up classes and headers, no game data)."""
import contextlib
import io
import tempfile
import unittest
from pathlib import Path

from tools.tests import _path  # noqa: F401
from dread import documented_unknowns as du
import documented_unknowns as tool

TABLE = {"CVar": frozenset({"field_0xa9"}), "CFunc": frozenset({"field_0xb1", "vf_0x20"})}


def found(code: str) -> list[str]:
    s = du.spans(du.strip(code), TABLE)
    return [s[k] for k in sorted(s)]


class Spans(unittest.TestCase):
    def test_in_the_class_s_own_block(self):
        self.assertEqual(found("struct CVar {\n    bool inherited;\n    bool field_0xa9;\n};\n"
                               "struct CFunc { virtual bool vf_0x20() const; bool field_0xb1; };"),
                         ["CVar::field_0xa9", "CFunc::vf_0x20", "CFunc::field_0xb1"])

    def test_qualified_by_the_class(self):
        self.assertEqual(found("auto p = &ns::CFunc::vf_0x20; auto q = &CVar::field_0xa9;"),
                         ["CFunc::vf_0x20", "CVar::field_0xa9"])

    def test_in_a_body_of_the_class_s_own_function(self):
        self.assertEqual(found("bool CFunc::vf_0x20() const { return field_0xb1 || this->field_0xb1; }"),
                         ["CFunc::vf_0x20", "CFunc::field_0xb1", "CFunc::field_0xb1"])
        # another object in that body is not the class's by this rule
        self.assertEqual(found("bool CFunc::Get(Other* o) const { return o->field_0xb1; }"), [])

    def test_on_a_variable_declared_with_the_class(self):
        self.assertEqual(found("void f(base::reflection::CVar* self) { self->field_0xa9 = false; }\n"
                               "void g() { CVar* path = Find(); path->field_0xa9 = true; const CFunc& fn = F(); "
                               "fn.vf_0x20(); }"),
                         ["CVar::field_0xa9", "CVar::field_0xa9", "CFunc::vf_0x20"])

    def test_the_same_name_elsewhere_stays_a_placeholder(self):
        self.assertEqual(found("struct Other { bool field_0xa9; virtual void vf_0x20(); };\n"
                               "void f(Other* o, auto* p) { o->field_0xa9 = 1; p->field_0xa9 = 1; o->vf_0x20(); "
                               "CVar::field_0xb1; }\nvoid g(CVar* v) { v->field_0xb1 = 0; }"), [])

    def test_a_call_is_not_a_definition(self):
        self.assertEqual(found("void f() { if (CFunc::Is(x)) { field_0xb1 = 1; } }"), [])

    def test_comments_do_not_count(self):
        self.assertEqual(found("// CVar* x; x->field_0xa9\nvoid f(Other* x) { x->field_0xa9 = 0; }"), [])

    def test_no_table_no_spans(self):
        self.assertEqual(du.spans("struct CVar { bool field_0xa9; };", {}), {})


ROW = {"class": "ns::CVar", "member": "field_0xa9", "header": "include/ns/CVar.h", "date": "2026-12-05",
       "evidence": "A whole-binary scan found one writer and no reader."}


class Rows(unittest.TestCase):
    def test_a_good_row(self):
        self.assertEqual(du.row_problems([ROW]), [])
        self.assertEqual(du.index([ROW]), {"CVar": frozenset({"field_0xa9"})})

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


class Source(unittest.TestCase):
    def check(self, header: str | None, **row) -> list[str]:
        with tempfile.TemporaryDirectory() as d:
            root = Path(d)
            if header is not None:
                (root / "include" / "ns").mkdir(parents=True)
                (root / "include" / "ns" / "CVar.h").write_text(header, encoding="utf-8")
            return du.source_problems([dict(ROW, **row)], root)

    def test_agrees(self):
        self.assertEqual(self.check(HEADER), [])
        self.assertEqual(self.check(HEADER, member="vf_0x20"), [])

    def test_the_header_is_gone(self):
        self.assertIn("does not exist", self.check(None)[0])

    def test_the_class_or_its_namespace_is_gone(self):
        self.assertIn("does not define class", self.check(HEADER.replace("CVar", "CVariable"))[0])
        self.assertIn("no namespace", self.check(HEADER, **{"class": "other::CVar"})[0])

    def test_the_member_was_renamed(self):
        self.assertIn("declares no member", self.check(HEADER.replace("bool field_0xa9", "bool shown"))[0])
        # a mention in a comment is not a declaration
        self.assertIn("declares no member", self.check(HEADER, member="field_0xb1")[0])

    def test_the_comment_must_be_directly_above(self):
        text = HEADER.replace("    // Documented unknown (data/documented_unknowns.csv): set once, read nowhere.\n", "")
        self.assertIn("does not say", self.check(text)[0])
        text = HEADER.replace("read nowhere.\n", "read nowhere.\n\n")
        self.assertIn("does not say", self.check(text)[0])


class Tool(unittest.TestCase):
    def test_the_table_in_this_repository_agrees_with_the_source(self):
        self.assertEqual(du.problems(), [])
        out = io.StringIO()
        with contextlib.redirect_stdout(out):
            self.assertEqual(tool.main(["--check"]), 0)
        self.assertIn("agreeing with the source", out.getvalue())


if __name__ == "__main__":
    unittest.main()
