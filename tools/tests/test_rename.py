"""tools/rename.py and tools/dread/names.py: the name map's rules, its application, the rewrite of the code and the
digest's spelling of a renamed callee. No compiler and no game data."""
import contextlib
import io
import re
import tempfile
import unittest
from pathlib import Path
from types import SimpleNamespace
from unittest import mock

from tools.tests import _path  # noqa: F401
import equiv_test
import rename
from dread import names


def row(address="0x7100219588", name="ProjectToScreen", source="inferred", reason="projects a point"):
    return {"address": address, "name": name, "name_source": source, "reason": reason}


class NameRules(unittest.TestCase):
    def test_good_names(self):
        for n in ("ProjectToScreen", "UnkRenderManager::ProjectToScreen", "game::CFoo::Update"):
            self.assertIsNone(names.name_problem(n), n)

    def test_bad_names(self):
        for n in ("fn_7100219588", "UnkFoo::fn_7100219588", "CFoo::vf_0x10", "CFoo::refl_GetClass", "Foo(int)",
                  "Foo::", "class", "__Foo", "_Bar", "1Foo"):
            self.assertIsNotNone(names.name_problem(n), n)

    def test_rows(self):
        self.assertEqual(names.row_problems([row()]), [])
        bad = names.row_problems([row(), row(name="Other"), row(address="0x7100000100"),
                                  row(address="0x7100000200", name="X", source="rtti", reason=" ")])
        text = "\n".join(bad)
        self.assertIn("named again", text)
        self.assertIn("names 0x7100219588 too", text)
        self.assertIn("name_source 'rtti'", text)
        self.assertIn("needs its reason", text)

    def test_apply(self):
        frows = [{"address": "0x7100219588", "name": "fn_7100219588", "name_source": "unknown"},
                 {"address": "0x7100000100", "name": "CFoo::refl_GetClass", "name_source": "reflection"}]
        problems = names.apply(frows, [row(), row(address="0x7100000100", name="Mine"),
                                       row(address="0x7100000300", name="Gone")])
        self.assertEqual(frows[0]["name"], "ProjectToScreen")
        self.assertEqual(frows[0]["name_source"], "inferred")
        self.assertEqual(frows[1]["name"], "CFoo::refl_GetClass")
        self.assertEqual(len(problems), 2)


class Symbols(unittest.TestCase):
    def test_source_names_are_read_whole(self):
        self.assertEqual([n for *_, n in names.source_names("_ZN7Bar3Foo3BazEv")], ["Bar3Foo", "Baz"])
        self.assertEqual([n for *_, n in names.source_names("_Z13fn_7100219588P16UnkRenderManagerPKvjj")],
                         ["fn_7100219588", "UnkRenderManager"])

    def test_normalise(self):
        norm = names.SymbolNormaliser([row(), row(address="0x7100000100", name="UnkFoo::Update")])
        self.assertEqual(norm("_Z15ProjectToScreenP16UnkRenderManagerPKvjj"),
                         "_Z13fn_7100219588P16UnkRenderManagerPKvjj")
        self.assertEqual(norm("_ZN6UnkFoo6UpdateEv"), "_ZN6UnkFoo13fn_7100000100Ev")
        self.assertEqual(norm("_ZNK6UnkFoo6UpdateEv"), "_ZNK6UnkFoo13fn_7100000100Ev")
        # Another class's Update, and a name inside a longer identifier, are someone else's.
        self.assertEqual(norm("_ZN6UnkBar6UpdateEv"), "_ZN6UnkBar6UpdateEv")
        self.assertEqual(norm("_ZN7Bar3Foo6UpdateEv"), "_ZN7Bar3Foo6UpdateEv")
        self.assertEqual(norm("memcpy"), "memcpy")

    def test_empty_map_changes_nothing(self):
        self.assertEqual(names.SymbolNormaliser([])("_Z15ProjectToScreenv"), "_Z15ProjectToScreenv")

    def test_digest_survives_a_rename(self):
        before = {4: SimpleNamespace(type=283, symbol="_Z13fn_7100219588P16UnkRenderManagerPKvjj", addend=0,
                                     section=None, data=None)}
        after = {4: SimpleNamespace(type=283, symbol="_Z15ProjectToScreenP16UnkRenderManagerPKvjj", addend=0,
                                    section=None, data=None)}
        old = names._normaliser
        try:
            names._normaliser = names.SymbolNormaliser([row()])
            self.assertEqual(equiv_test.digest(b"\x00" * 8, before), equiv_test.digest(b"\x00" * 8, after))
            names._normaliser = names.SymbolNormaliser([])
            self.assertNotEqual(equiv_test.digest(b"\x00" * 8, before), equiv_test.digest(b"\x00" * 8, after))
        finally:
            names._normaliser = old


SRC = '''// Calls fn_7100219588 (kept: comments name callees by address).
#include "types.h"
namespace game {
struct UnkFoo {
    void fn_7100000100();
};
void UnkFoo::fn_7100000100() {
    fn_7100219588(nullptr, "fn_7100219588");
}
}
bool fn_7100219588(void* self, const char* s) {
    return self != nullptr;
}
'''


class Rewrite(unittest.TestCase):
    def test_code_only(self):
        out, n, literal = rename.replace_in_code(SRC, "fn_7100219588", "ProjectToScreen")
        self.assertEqual(n, 2)
        self.assertEqual(literal, 1)
        self.assertIn("// Calls fn_7100219588", out)
        self.assertIn('ProjectToScreen(nullptr, "fn_7100219588")', out)
        self.assertIn("bool ProjectToScreen(void* self", out)

    def test_no_partial_identifiers(self):
        out, n, _ = rename.replace_in_code("UnkRefl_fn_7100219588 x; UnkStruct_7100219588_Xform y;",
                                           "fn_7100219588", "P")
        self.assertEqual(n, 0)

    def test_definition_scopes(self):
        self.assertEqual(rename.definition_scopes(SRC, "fn_7100219588"), [""])
        self.assertEqual(rename.definition_scopes(SRC, "fn_7100000100"), ["game::UnkFoo"])
        inline = "struct UnkFoo {\n    void fn_7100000100() {}\n};\nvoid fn_7100000100();\n"
        self.assertEqual(rename.definition_scopes(inline, "fn_7100000100"), [])

    def test_map_file_round_trip(self):
        with tempfile.TemporaryDirectory() as d:
            p = Path(d) / "names.csv"
            names.write([row(address="0x7100000200", name="B"), row()], p)
            self.assertEqual([r["address"] for r in names.read(p)], ["0x7100000200", "0x7100219588"])


# A genuine use of the function is marked /*fn*/ right after its name, for the stand-in compiler below.
REVERT_SRC = '''// Calls ProjectToScreen's callee by address.
bool ProjectToScreen/*fn*/(void* self);
bool Other(void* self) {
    return ProjectToScreen/*fn*/(self);
}
bool ProjectToScreen/*fn*/(void* self) {
    return self != nullptr;
}
'''

INCLUDE = re.compile(r'^#include "([^"]+)"', re.M)


def stand_in_compiler(root: Path, old: str, new: str):
    """rename.syntax_check's stand-in: a source and the headers it includes have an error at every genuine use
    (marked /*fn*/) still spelled `old` (its declaration is gone) and at every `new` that is not one (the rewrite
    took something else). No compiler, no game data."""
    def check(paths):
        out = {}
        for p in paths:
            text = (root / p).read_text(encoding="utf-8")
            files = [p] + [f"include/{h}" for h in INCLUDE.findall(text) if (root / "include" / h).is_file()]
            texts = {f: (root / f).read_text(encoding="utf-8") for f in files}
            renamed = any(f"{new}/*fn*/" in t for t in texts.values())  # the declaration no longer says `old`
            groups = []
            for f, t in texts.items():
                for m in re.finditer(rf"(?<!\w)({re.escape(old)}|{re.escape(new)})(?!\w)(/\*fn\*/)?", t):
                    if m.group(1) == old and m.group(2) and not renamed:
                        continue
                    if (m.group(1) == old) == bool(m.group(2)):
                        line = t.count("\n", 0, m.start()) + 1
                        col = m.start() - (t.rfind("\n", 0, m.start()) + 1) + 1
                        what = "use of undeclared identifier" if m.group(1) == old else "no viable conversion from"
                        groups.append([(f, line, col, f"{what} '{m.group(1)}'")])
            out[p] = (False, groups)
        return out
    return check


class TreeCase(unittest.TestCase):
    """rename.revert and rename.rename on a tree of their own: a map, a one-file function list and sources, with
    the compiler and the object comparison stood in for."""
    FILES = {"src/a.cpp": REVERT_SRC}
    OLD, NEW = "ProjectToScreen", "fn_7100219588"

    def setUp(self):
        tmp = tempfile.TemporaryDirectory()
        self.addCleanup(tmp.cleanup)
        self.root = Path(tmp.name)
        for p, t in self.FILES.items():
            (self.root / p).parent.mkdir(parents=True, exist_ok=True)
            (self.root / p).write_text(t, encoding="utf-8", newline="")
        self.src = self.root / "src" / "a.cpp"
        self.map = self.root / "names.csv"
        names.write([row(), row(address="0x7100000200", name="Kept"),
                     row(address="0x710008f920", name="base::reflection::attr::Name"),
                     row(address="0x7100000400", name="UnkFoo::Update")], self.map)
        self.frows = {"main_02.csv": [
            {"address": "0x7100000100", "size": "8", "name": "CFoo::refl_GetClass", "name_source": "reflection",
             "subsystem": "game", "status": "O"},
            {"address": "0x7100000200", "size": "8", "name": "Kept", "name_source": "inferred",
             "subsystem": "game", "status": "O"},
            {"address": "0x7100000300", "size": "8", "name": "fn_7100000300", "name_source": "unknown",
             "subsystem": "game", "status": "U"},
            {"address": "0x7100000400", "size": "8", "name": "UnkFoo::Update", "name_source": "inferred",
             "subsystem": "game", "status": "O"},
            {"address": "0x710008f920", "size": "8", "name": "base::reflection::attr::Name",
             "name_source": "inferred", "subsystem": "base", "status": "O"},
            {"address": "0x7100219588", "size": "8", "name": "ProjectToScreen", "name_source": "inferred",
             "subsystem": "game", "status": "O"}]}
        self.written: dict[str, list[dict]] = {}
        self.objects = []  # what verify_objects reports
        patches = [
            mock.patch.object(rename, "ROOT", self.root),
            mock.patch.object(rename, "tracked_files", lambda: sorted(self.FILES)),
            mock.patch.object(rename, "tools_mentioning", lambda ident: []),
            mock.patch.object(rename, "compiler_ready", lambda: True),
            mock.patch.object(rename, "syntax_check", stand_in_compiler(self.root, self.OLD, self.NEW)),
            mock.patch.object(rename, "verify_objects", lambda *a: self.objects),
            mock.patch("baseline.includers", lambda h: {p for p in self.FILES if p.endswith(".cpp")
                                                         and f'"{Path(h).name}"' in self.FILES[p]}),
            mock.patch.object(rename.functions, "by_file",
                              lambda: {f: [dict(r) for r in rows] for f, rows in self.frows.items()}),
            mock.patch.object(rename.functions, "write", lambda name, rows: self.written.__setitem__(name, rows)),
            mock.patch.object(rename.names, "read", lambda path=None: names_read(self.map)),
            mock.patch.object(rename.names, "write", lambda rows, path=None: names_write(rows, self.map)),
        ]
        names_read, names_write = names.read, names.write
        for p in patches:
            p.start()
            self.addCleanup(p.stop)

    def run_revert(self, address, reason="the code does not support the name", dry_run=False, **kw):
        out, err = io.StringIO(), io.StringIO()
        with contextlib.redirect_stdout(out), contextlib.redirect_stderr(err):
            code = rename.revert(address, reason, dry_run, **kw)
        return code, out.getvalue(), err.getvalue()

    def text(self, p):
        return (self.root / p).read_text(encoding="utf-8")

    def only_marked_renamed(self, old, new):
        """Every file is as written with exactly the marked occurrences renamed."""
        for p, t in self.FILES.items():
            self.assertEqual(self.text(p), t.replace(f"{old}/*fn*/", f"{new}/*fn*/"), p)

    def untouched(self):
        return all(self.text(p) == t for p, t in self.FILES.items())


class Revert(TreeCase):

    MAPPED = ["0x7100000200", "0x7100000400", "0x710008f920", "0x7100219588"]

    def unchanged(self):
        return (self.written == {} and self.src.read_text(encoding="utf-8") == REVERT_SRC
                and [r["address"] for r in names.read(self.map)] == self.MAPPED)

    def test_restores_map_list_and_code(self):
        code, out, err = self.run_revert(0x7100219588)
        self.assertEqual(code, 0, err)
        self.assertEqual([r["address"] for r in names.read(self.map)], self.MAPPED[:3])
        self.assertEqual(list(self.written), ["main_02.csv"])
        by_addr = {r["address"]: r for r in self.written["main_02.csv"]}
        self.assertEqual((by_addr["0x7100219588"]["name"], by_addr["0x7100219588"]["name_source"]),
                         ("fn_7100219588", "unknown"))
        untouched = [r for r in self.written["main_02.csv"] if r["address"] != "0x7100219588"]
        self.assertEqual(untouched, self.frows["main_02.csv"][:5])
        text = self.src.read_text(encoding="utf-8")
        self.assertEqual(text, REVERT_SRC.replace("ProjectToScreen/*fn*/", "fn_7100219588/*fn*/"))
        self.assertIn("// Calls ProjectToScreen's callee", text)
        self.assertIn("reason: the code does not support the name", out)

    def test_is_the_inverse_of_a_rename(self):
        self.assertEqual(self.run_revert(0x7100219588)[0], 0)
        self.frows = dict(self.written)
        out, err = io.StringIO(), io.StringIO()
        with contextlib.redirect_stdout(out), contextlib.redirect_stderr(err):
            code = rename.rename(0x7100219588, "ProjectToScreen", "projects a point", False)
        self.assertEqual(code, 0, err.getvalue())
        self.assertEqual(self.src.read_text(encoding="utf-8"), REVERT_SRC)
        self.assertEqual(names.read(self.map)[-1], row())

    def test_refuses_a_name_the_binary_carries(self):
        code, _, err = self.run_revert(0x7100000100)
        self.assertEqual(code, 1)
        self.assertIn("named by the binary", err)
        self.assertTrue(self.unchanged())

    def test_refuses_an_address_with_no_name(self):
        code, _, err = self.run_revert(0x7100000300)
        self.assertEqual(code, 1)
        self.assertIn("no name to revert", err)
        self.assertTrue(self.unchanged())
        code, _, err = self.run_revert(0x7100999999)
        self.assertEqual(code, 1)
        self.assertIn("not a function", err)

    def test_needs_a_reason(self):
        code, _, err = self.run_revert(0x7100219588, reason="  ")
        self.assertEqual(code, 1)
        self.assertIn("needs its reason", err)
        self.assertTrue(self.unchanged())

    def test_dry_run_changes_nothing(self):
        code, out, _ = self.run_revert(0x7100219588, dry_run=True)
        self.assertEqual(code, 0)
        self.assertIn("ProjectToScreen -> fn_7100219588, 3 uses in 1 files", out)
        self.assertIn("dry run", out)
        self.assertTrue(self.unchanged())


# Review finding T1 (2026-12-01): the shape of base::reflection::attr::Name. Only the /*fn*/ occurrences are the
# function; a type, a constructor, a local helper, template parameters, a parameter, another class's method and
# a member access of the same name must survive a revert.
ATTR_H = '''namespace base { namespace reflection { namespace attr {
const AttributeKey& Name/*fn*/();
const AttributeKey& Description();
} } }
'''
ATTR_DEF = '''#include "attr.h"
namespace base {
namespace reflection {
namespace attr {
const AttributeKey& Name/*fn*/() { return g_key; }
void Same() { Name/*fn*/(); }
}  // namespace attr
void Inner() { attr::Name/*fn*/(); }
}  // namespace reflection
}  // namespace base
struct Name {
    int data;
    Name(Name&& other) : data(other.data) {}
};
template <class Name> struct Holder { Name name; };
template <int (*Name)(int)> int Call(int x) { return Name(x); }
static int Helper(int Name) { return Name + 1; }
struct Other { void Name(); };
void Other::Name() {}
void Use(Other& o) {
    o.Name();
    base::reflection::attr::Name/*fn*/();
    ::base::reflection::attr::Name/*fn*/();
}
'''
ATTR_HELPER = '''#include "attr.h"
static const AttributeKey& Name() { return g_other; }  // a local helper
void Register() { Add(Name(), "sName"); }
'''

# A member function, UnkFoo::Update, beside another class's Update and a local of that name.
FOO_H = '''struct UnkFoo {
    void Update/*fn*/();
    void Tick();
};
struct UnkBar { void Update(); };
'''
FOO_SRC = '''#include "UnkFoo.h"
void UnkFoo::Update/*fn*/() {}
void UnkBar::Update() {}
void UnkFoo::Tick() {
    Update/*fn*/();
    this->Update/*fn*/();
}
void Drive(UnkFoo* f, UnkBar* b) {
    f->Update/*fn*/();
    b->Update();
    int Update = 0;
    (void)Update;
}
'''


class ScopedAttr(TreeCase):
    FILES = {"include/attr.h": ATTR_H, "src/a.cpp": ATTR_DEF, "src/helper.cpp": ATTR_HELPER}
    OLD, NEW = "Name", "fn_710008f920"

    def test_text_rule(self):
        kind = rename.scope_kind(self.FILES, "base::reflection::attr")
        self.assertEqual(kind, "namespace")
        uses = rename.classify(ATTR_DEF, "src/a.cpp", "Name", "base::reflection::attr", kind)
        own = [ATTR_DEF[u.qual_start:u.start + 4] for u in uses if u.verdict == rename.OWN]
        self.assertEqual(own, ["Name", "attr::Name", "base::reflection::attr::Name",
                               "::base::reflection::attr::Name"])
        self.assertEqual([u.verdict for u in uses if ATTR_DEF[u.start:u.start + 10] == "Name/*fn*/"].count(
            rename.OTHER), 0)
        self.assertEqual(sum(u.verdict == rename.UNSURE for u in uses), 1)  # Same()'s unqualified call
        helper = rename.classify(ATTR_HELPER, "src/helper.cpp", "Name", "base::reflection::attr", kind)
        self.assertEqual({u.verdict for u in helper}, {rename.OTHER})

    def test_revert_keeps_every_other_name(self):
        code, out, err = self.run_revert(0x710008f920)
        self.assertEqual(code, 0, err + out)
        self.only_marked_renamed("Name", "fn_710008f920")
        self.assertIn("base::reflection::attr::Name -> fn_710008f920, 6 uses in 2 files", out)

    def test_dry_run_lists_and_writes_nothing(self):
        code, out, err = self.run_revert(0x710008f920, dry_run=True)
        self.assertEqual(code, 0, err + out)
        self.assertTrue(self.untouched())
        self.assertIn("kept src/a.cpp:11:8: names a type (struct)", out)
        self.assertIn("kept src/helper.cpp:2:28: declares a function of scope (global)", out)

    def test_without_the_compiler_it_stops(self):
        code, out, _ = self.run_revert(0x710008f920, use_compiler=False)
        self.assertEqual(code, 1)
        self.assertIn("UNDECIDED src/a.cpp:6:15", out)
        self.assertTrue(self.untouched())
        self.assertEqual(self.written, {})

    def test_by_hand_leaves_the_undecided(self):
        code, out, err = self.run_revert(0x710008f920, use_compiler=False, by_hand=True)
        self.assertEqual(code, 0, err + out)
        self.assertIn("void Same() { Name/*fn*/(); }", self.text("src/a.cpp"))
        self.assertIn("attr::fn_710008f920/*fn*/()", self.text("src/a.cpp"))
        self.assertEqual(self.text("src/helper.cpp"), ATTR_HELPER)

    def test_objects_that_differ_stop_it(self):
        self.objects = ["src/a.cpp: symbols only after: _ZN13fn_710008f920C2EOS_"]
        code, out, _ = self.run_revert(0x710008f920)
        self.assertEqual(code, 1)
        self.assertIn("CHANGED src/a.cpp", out)
        self.assertTrue(self.untouched())
        self.assertEqual(self.written, {})


class ScopedMember(TreeCase):
    FILES = {"include/UnkFoo.h": FOO_H, "src/foo.cpp": FOO_SRC}
    OLD, NEW = "Update", "fn_7100000400"

    def test_revert(self):
        code, out, err = self.run_revert(0x7100000400)
        self.assertEqual(code, 0, err + out)
        self.only_marked_renamed("Update", "fn_7100000400")
        self.assertIn("undecided", out)
        self.assertIn("kept src/foo.cpp:10:8: a member access (the object's type decides)", out)
        self.assertIn("5 occurrences of Update kept (not the function), 0 undecided", out)

    def test_rename_from_a_readable_name_is_scoped_too(self):
        out, err = io.StringIO(), io.StringIO()
        with contextlib.redirect_stdout(out), contextlib.redirect_stderr(err), \
                mock.patch.object(rename, "syntax_check", stand_in_compiler(self.root, "Update", "Refresh")):
            code = rename.rename(0x7100000400, "UnkFoo::Refresh", "refreshes", False)
        self.assertEqual(code, 0, err.getvalue() + out.getvalue())
        self.only_marked_renamed("Update", "Refresh")


# Review finding R2-8 (second review): a file-local function of the renamed name in a file that does not declare the
# renamed function is another function. Four fixtures, each beside the function's own file (REVERT_SRC): a static
# function, one in an anonymous namespace, a static one declared before it is defined, and a static one in the
# function's own namespace called with the namespace's qualifier.
LOCAL_STATIC = '''static bool ProjectToScreen(void* self) { return self == nullptr; }
bool Helper(void* p) { return ProjectToScreen(p); }
'''
LOCAL_ANON = '''namespace {
bool ProjectToScreen(int x) { return x > 0; }
}  // namespace
bool Helper2(int x) { return ProjectToScreen(x); }
'''
LOCAL_FORWARD = '''static bool ProjectToScreen(const char* s);
bool Helper3(const char* s) { return ProjectToScreen(s); }
static bool ProjectToScreen(const char* s) { return s != nullptr; }
'''
NS_FN_H = '''namespace game {
bool Project/*fn*/(void* self);
}
'''
NS_FN_SRC = '''#include "project.h"
namespace game {
bool Project/*fn*/(void* self) { return self != nullptr; }
}
'''
NS_LOCAL = '''namespace game {
static bool Project(float f) { return f > 0; }
}
bool Helper4() { return game::Project(1.0f); }
'''


class FileLocal(TreeCase):
    FILES = {"src/a.cpp": REVERT_SRC, "src/static.cpp": LOCAL_STATIC, "src/anon.cpp": LOCAL_ANON,
             "src/forward.cpp": LOCAL_FORWARD}
    OLD, NEW = "ProjectToScreen", "fn_7100219588"
    LOCAL = ("src/static.cpp", "src/anon.cpp", "src/forward.cpp")

    def test_text_rule_keeps_each_file_local_function(self):
        kind = rename.scope_kind(self.FILES, "")
        uses = {p: rename.classify(t, p, "ProjectToScreen", "", kind) for p, t in self.FILES.items()}
        for p in self.LOCAL:
            self.assertTrue(any(u.internal for u in uses[p]), p)
        self.assertFalse(any(u.internal for u in uses["src/a.cpp"]))
        self.assertTrue(rename.keep_file_local(uses, log=lambda *_: None))
        for p in self.LOCAL:
            self.assertEqual({u.verdict for u in uses[p]}, {rename.OTHER}, p)
        self.assertEqual([u.verdict for u in uses["src/a.cpp"]].count(rename.OTHER), 0)

    def test_revert_without_the_compiler_keeps_them(self):
        code, out, err = self.run_revert(0x7100219588, use_compiler=False, by_hand=True)
        self.assertEqual(code, 0, err + out)
        self.assertIn("UNDECIDED src/a.cpp:4:12", out)   # the function's own unqualified call: the person's
        for p in self.LOCAL:
            self.assertEqual(self.text(p), self.FILES[p], p)

    def test_revert_with_the_compiler_keeps_them(self):
        code, out, err = self.run_revert(0x7100219588)
        self.assertEqual(code, 0, err + out)
        self.only_marked_renamed("ProjectToScreen", "fn_7100219588")
        self.assertIn("a file-local function of this name", out)

    def test_two_file_local_functions_and_no_external_one_stop(self):
        uses = {p: rename.classify(self.FILES[p], p, "ProjectToScreen", "", "namespace") for p in self.LOCAL}
        logged = []
        self.assertFalse(rename.keep_file_local(uses, log=logged.append))
        self.assertIn("the text cannot tell", logged[0])
        one = {"src/static.cpp": uses["src/static.cpp"]}
        self.assertTrue(rename.keep_file_local(one, log=logged.append))   # the function is that file's own
        self.assertIn(rename.OWN, {u.verdict for u in one["src/static.cpp"]})


class FileLocalInNamespace(TreeCase):
    FILES = {"include/project.h": NS_FN_H, "src/project.cpp": NS_FN_SRC, "src/local.cpp": NS_LOCAL}
    OLD, NEW = "Project", "fn_7100000200"

    def setUp(self):
        super().setUp()
        self.frows["main_02.csv"][1]["name"] = "game::Project"
        names.write([row(address="0x7100000200", name="game::Project")], self.map)

    def test_qualified_call_of_the_local_function_is_kept(self):
        code, out, err = self.run_revert(0x7100000200, use_compiler=False)
        self.assertEqual(code, 0, err + out)
        self.only_marked_renamed("Project", "fn_7100000200")
        self.assertEqual(self.text("src/local.cpp"), NS_LOCAL)


class FileLocalBesideTheFunction(unittest.TestCase):
    """Review of #1177: a file that sees both a file-local function of the name and the function, and calls the
    name, is overload resolution's to settle; the text rule alone (--no-compile) stops. A file that only includes a
    header's file-local function keeps its uses."""
    H = "namespace game {\nbool Project(int x);\n}\n"
    DEF = '#include "p.h"\nnamespace game {\nbool Project(int x) { return x > 0; }\n}\n'
    OVER = ('#include "p.h"\nnamespace game {\nstatic bool Project(float f) { return f > 0; }\n}\n'
            "bool Use1() { return game::Project(3); }\nbool Use2() { return game::Project(1.0f); }\n")
    H2 = "namespace game {\nstatic inline bool Project(float f) { return f > 1; }\n}\n"
    INC = '#include "q.h"\nbool Use3() { return game::Project(2.0f); }\n'

    @staticmethod
    def uses(files):
        kind = rename.scope_kind(files, "game")
        found = {p: rename.classify(t, p, "Project", "game", kind) for p, t in files.items()}
        return {p: u for p, u in found.items() if u}

    def test_both_seen_stops_without_the_compiler(self):
        files = {"include/p.h": self.H, "src/p.cpp": self.DEF, "src/over.cpp": self.OVER}
        logged = []
        self.assertFalse(rename.keep_file_local(self.uses(files), logged.append, use_compiler=False, texts=files))
        self.assertIn("src/over.cpp", logged[0])
        uses = self.uses(files)
        self.assertTrue(rename.keep_file_local(uses, logged.append, use_compiler=True, texts=files))
        calls = [u for u in uses["src/over.cpp"] if not u.internal]
        self.assertTrue(calls and all(u.verdict != rename.OTHER for u in calls))   # left to the compiler

    def test_a_header_local_function_is_kept_in_its_includer(self):
        files = {"include/p.h": self.H, "src/p.cpp": self.DEF, "include/q.h": self.H2, "src/inc.cpp": self.INC}
        uses = self.uses(files)
        self.assertTrue(rename.keep_file_local(uses, lambda *_: None, use_compiler=False, texts=files))
        self.assertEqual({u.verdict for u in uses["src/inc.cpp"]}, {rename.OTHER})
        self.assertEqual({u.verdict for u in uses["src/p.cpp"]}, {rename.OWN})


class Objects(unittest.TestCase):
    """rename.object_differences: the function's own symbol may differ, nothing else."""

    @staticmethod
    def record(fn, ctor="_ZN4NameC2EOS_"):
        sec = f".text.{fn}"
        return {"sections": [{"name": sec, "type": 1, "flags": 6, "align": 4, "size": 8, "sha256": "ab",
                              "relocs": [[4, 283, 0, fn]]}],
                "symbols": [[fn, sec, 0, 8, 2, 1, 0], [ctor, ".text", 0, 4, 2, 1, 0]]}

    def test_own_symbol_only(self):
        rows = [{"address": "0x710008f920", "name": "base::reflection::attr::Name"}]
        before = {"src/a.cpp": self.record("_ZN4base10reflection4attr4NameEv")}
        after = {"src/a.cpp": self.record("_ZN4base10reflection4attr13fn_710008f920Ev")}
        self.assertEqual(rename.object_differences(before, after, rows, []), [])
        # The struct Name's constructor renamed too: the collateral T1 describes.
        after = {"src/a.cpp": self.record("_ZN4base10reflection4attr13fn_710008f920Ev", "_ZN13fn_710008f920C2EOS_")}
        self.assertEqual(len(rename.object_differences(before, after, rows, [])), 1)

    def test_a_local_symbol_may_not_change_its_name(self):
        """R2-8: a static function of the same name keeps a local symbol; the normalised comparison would spell both
        names as the placeholder, so the binding is compared first."""
        rows = [{"address": "0x7100219588", "name": "ProjectToScreen"}]
        after_rows = [{"address": "0x7100219588", "name": "Project"}]

        def rec(local, own="_Z15ProjectToScreenPv"):
            r = self.record(own)
            r["symbols"].append([local, f".text.{local}", 0, 4, 2, 0, 0])
            # a mapping symbol in the renamed function's own section
            r["symbols"].append(["$x", f".text.{own}", 0, 0, 0, 0, 0])
            return r
        before = {"src/s.cpp": rec("_ZL15ProjectToScreenPv")}
        same = rec("_ZL15ProjectToScreenPv", "_Z7ProjectPv")
        self.assertEqual(rename.object_differences(before, {"src/s.cpp": same}, rows, after_rows), [])
        renamed = rec("_ZL7ProjectPv", "_Z7ProjectPv")
        diff = rename.object_differences(before, {"src/s.cpp": renamed}, rows, after_rows)
        self.assertEqual(len(diff), 1)
        self.assertIn("a local symbol changed its name", diff[0])


class Tree(unittest.TestCase):
    def test_tracked_map_is_clean(self):
        self.assertEqual(rename.check(), [])


if __name__ == "__main__":
    unittest.main()
