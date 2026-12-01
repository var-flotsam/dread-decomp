"""data/global_names.csv (tools/dread/global_names.py), the resolvers that read it and tools/rename_global.py, on
made-up rows and a made-up tree. No compiler and no game data."""
import contextlib
import importlib.util
import io
import tempfile
import unittest
from pathlib import Path
from types import SimpleNamespace
from unittest import mock

from tools.tests import _path  # noqa: F401
from tools.tests.test_rename import stand_in_compiler
import asmdiff
import check
import data_map
import decl_check
import equiv_test
import match_batch
import port_link
import rename
import rename_global
from dread import global_names, names

_spec = importlib.util.spec_from_file_location("lean_context", _path.TOOLS / "batch" / "lean" / "context.py")
lean_context = importlib.util.module_from_spec(_spec)
_spec.loader.exec_module(lean_context)


def row(address="0x7101d47108", name="g_string_pool", source="inferred", reason="the string pool's pointer"):
    return {"address": address, "name": name, "name_source": source, "reason": reason}


class WithMap(unittest.TestCase):
    """Sets the process-wide map (global_names.mapped) to made-up rows for one test."""
    ROWS = [row(), row(address="0x7101000010", name="game::g_counter", reason="a counter")]

    def setUp(self):
        patch = mock.patch.object(global_names, "_map", global_names.GlobalNames(self.ROWS))
        patch.start()
        self.addCleanup(patch.stop)


class Rows(unittest.TestCase):
    def test_good(self):
        self.assertEqual(global_names.row_problems([row(), row(address="0x7101000010", name="game::g_x")]), [])

    def test_bad(self):
        bad = "\n".join(global_names.row_problems(
            [row(), row(name="g_other"), row(address="0x7101000020"), row(address="0x71010000", name="g_short"),
             row(address="0x7101000030", name="g_unk_7101000030"), row(address="0x7101000040", name="g_y",
                                                                       source="guess", reason=" "),
             row(address="0x7101000050", name="Foo::Bar")], function_names={"Foo::Bar"}))
        for text in ("named again", "names 0x7101d47108 too", "10 digits", "placeholder", "name_source 'guess'",
                     "needs its reason", "a function's name"):
            self.assertIn(text, bad)

    def test_round_trip(self):
        with tempfile.TemporaryDirectory() as d:
            p = Path(d) / "global_names.csv"
            global_names.write([row(address="0x7101e00000", name="g_b"), row()], p)
            self.assertEqual([r["address"] for r in global_names.read(p)], ["0x7101d47108", "0x7101e00000"])
            self.assertEqual(global_names.read(Path(d) / "absent.csv"), [])


class Lookup(WithMap):
    def test_address_and_label(self):
        self.assertEqual(global_names.address("g_string_pool"), 0x7101d47108)
        self.assertEqual(global_names.address("::g_string_pool"), 0x7101d47108)
        self.assertEqual(global_names.address("game::g_counter"), 0x7101000010)
        self.assertIsNone(global_names.address("g_counter"))
        self.assertEqual(global_names.label(0x7101d47108), "g_string_pool")
        self.assertEqual(global_names.label(0x7101000020), "g_unk_7101000020")

    def test_normalise(self):
        self.assertEqual(global_names.normalise_symbol("g_string_pool"), "g_unk_7101d47108")
        self.assertEqual(global_names.normalise_symbol("_ZN4game9g_counterE"), "g_unk_7101000010")
        # A function of that scope, a longer nested name, an unrelated symbol: left alone.
        for s in ("_ZN4game9g_counterEv", "_ZN4game3Foo9g_counterE", "_ZN4game9g_counterE_", "memcpy"):
            self.assertEqual(global_names.normalise_symbol(s), s)

    def test_names_normalise_symbol_covers_globals(self):
        with mock.patch.object(names, "_normaliser", names.SymbolNormaliser([])):
            self.assertEqual(names.normalise_symbol("g_string_pool"), "g_unk_7101d47108")

    def test_digest_survives_naming_a_global(self):
        def relocs(symbol):
            return {4: SimpleNamespace(type=277, symbol=symbol, addend=8, section=None, data=None)}
        with mock.patch.object(names, "_normaliser", names.SymbolNormaliser([])):
            self.assertEqual(equiv_test.digest(b"\x00" * 8, relocs("g_unk_7101d47108")),
                             equiv_test.digest(b"\x00" * 8, relocs("g_string_pool")))
            self.assertNotEqual(equiv_test.digest(b"\x00" * 8, relocs("g_unk_7101d47108")),
                                equiv_test.digest(b"\x00" * 8, relocs("g_other")))


class Resolvers(WithMap):
    def test_asmdiff(self):
        self.assertEqual(asmdiff.name_address("g_string_pool"), 0x7101d47108)
        self.assertEqual(asmdiff.name_address("callee::fn_7100000100"), 0x7100000100)
        self.assertIsNone(asmdiff.name_address("g_nothing"))
        self.assertEqual(asmdiff.default_resolve("g_string_pool"), 0x7101d47108)
        resolve = asmdiff.target_resolver({"_ZN4game9g_counterE": "game::g_counter"}, {})
        self.assertEqual(resolve("_ZN4game9g_counterE"), 0x7101000010)
        self.assertEqual(resolve("g_string_pool"), 0x7101d47108)
        self.assertIsNone(resolve("g_nothing"))

    def test_check(self):
        resolve = check.target_resolver({"Unique": [0x7100000200]}, {}, {})
        self.assertEqual(resolve("g_string_pool"), 0x7101d47108)
        self.assertEqual(resolve("Unique"), 0x7100000200)

    def test_port_link(self):
        res = port_link.Resolver({})
        self.assertEqual(res.reference("game::g_counter"), (0x7101000010, "global_name"))
        self.assertEqual(res.reference("g_unk_7101000020"), (0x7101000020, "target_re"))
        self.assertEqual(res.reference("g_nothing"), (None, ""))
        self.assertTrue(port_link.is_data_name("g_string_pool"))
        self.assertTrue(port_link.is_data_name("h::g_unk_7101000020"))
        self.assertFalse(port_link.is_data_name("fn_7100000100"))

    def test_equiv_test_address_of(self):
        ctx = equiv_test.Context.__new__(equiv_test.Context)
        ctx.by_name, ctx.port = {}, {}
        ctx.by_alias = {"base::reflection::PrimitiveType<float>::Get": [0x7100000200]}
        self.assertEqual(ctx.address_of("_ZN4game9g_counterE", "game::g_counter"), 0x7101000010)
        self.assertIsNone(ctx.address_of("g_nothing", "g_nothing"))
        # a type getter under the name its object defines it by (asmdiff.name_aliases)
        self.assertEqual(ctx.address_of("_ZN4base10reflection13PrimitiveTypeIfE3GetEv",
                                        "base::reflection::PrimitiveType<float>::Get()"), 0x7100000200)

    def test_data_map(self):
        self.assertEqual(data_map.parse_address("g_string_pool"), 0x7101d47108)
        self.assertEqual(data_map.parse_address("g_unk_7101a1e1b8"), 0x7101a1e1b8)
        self.assertEqual(data_map.parse_address("7101a1e1b8"), 0x7101a1e1b8)
        self.assertIsNone(data_map.parse_address("g_nothing"))

    def test_worker_context_names_the_global(self):
        self.assertEqual(lean_context.global_label(0x7101d47108), "g_string_pool")
        with mock.patch.object(match_batch, "_state", {"rows": {}}):
            self.assertEqual(match_batch.ref_name(0x7101d47108), "g_string_pool")
            self.assertEqual(match_batch.ref_name(0x7101000020), "g_unk_7101000020")


class DeclCheck(unittest.TestCase):
    def test_renames_since(self):
        base = [row(address="0x7101000010", name="g_old")]
        now = [row(address="0x7101000010", name="g_new"), row()]
        self.assertEqual(decl_check.global_renames_since(base, now),
                         {"g_old": "g_new", "g_unk_7101d47108": "g_string_pool"})
        self.assertEqual(decl_check.global_renames_since(now, [row()]), {"g_new": "g_unk_7101000010"})

    def test_tracks_named_globals(self):
        with mock.patch.object(global_names, "read", lambda path=None: [row(), row(address="0x7101000010",
                                                                                     name="game::g_counter")]):
            pattern = decl_check.symbol_pattern()
        self.assertTrue(pattern.search("extern StringPool* g_string_pool;"))
        self.assertTrue(pattern.search("extern int g_counter;"))
        self.assertFalse(pattern.search("extern int g_string_pools;"))


HEADER = '''#pragma once
// g_unk_7101d47108, the pool (the comment keeps its spelling).
namespace base::global { struct StringPool; }
extern base::global::StringPool* g_string_pool asm("g_unk_7101d47108");
extern const char g_unk_7101000020[] __attribute__((visibility("hidden")));
namespace game {
extern int g_unk_7101000030;
}
'''

SOURCE = '''#include "pool.h"
extern base::global::StringPool* g_unk_7101d47108;
const char* Text(int i) {
    static int s_count asm("g_unk_7101000040");
    return i ? g_unk_7101000020 : "g_unk_7101000020";
}
int Count() { return game::g_unk_7101000030 + (g_string_pool != nullptr); }
'''


class Tool(unittest.TestCase):
    """rename_global on a tree of its own: a header, a source and an empty map."""

    def setUp(self):
        tmp = tempfile.TemporaryDirectory()
        self.addCleanup(tmp.cleanup)
        self.root = Path(tmp.name)
        (self.root / "include").mkdir()
        (self.root / "src").mkdir()
        self.files = {"include/pool.h": HEADER, "src/a.cpp": SOURCE}
        for p, t in self.files.items():
            (self.root / p).write_text(t, encoding="utf-8", newline="")
        self.map = self.root / "global_names.csv"
        read, write = global_names.read, global_names.write
        patches = [
            mock.patch.object(rename_global, "ROOT", self.root),
            mock.patch.object(rename, "ROOT", self.root),
            mock.patch.object(rename, "tracked_files", lambda: sorted(self.files)),
            mock.patch.object(rename, "tools_mentioning", lambda ident: []),
            mock.patch.object(rename, "compiler_ready", lambda: False),   # no real compiler in a test
            mock.patch("baseline.includers", lambda h: {p for p in self.files if p.endswith(".cpp")
                                                         and f'"{Path(h).name}"' in self.files[p]}),
            mock.patch.object(rename_global.functions, "rows", lambda: [{"name": "Text"}, {"name": "Count"}]),
            mock.patch.object(global_names, "read", lambda path=None: read(self.map)),
            mock.patch.object(global_names, "write", lambda rows, path=None: write(rows, self.map)),
        ]
        for p in patches:
            p.start()
            self.addCleanup(p.stop)

    def run_tool(self, fn, *args):
        out, err = io.StringIO(), io.StringIO()
        with contextlib.redirect_stdout(out), contextlib.redirect_stderr(err):
            code = fn(*args)
        return code, out.getvalue(), err.getvalue()

    def text(self, p):
        return (self.root / p).read_text(encoding="utf-8")

    def unchanged(self):
        return all(self.text(p) == t for p, t in self.files.items()) and global_names.read(self.map) == []

    def test_labelled_global_moves_into_the_map(self):
        code, out, err = self.run_tool(rename_global.rename_global, 0x7101d47108, "g_string_pool", "the pool", False)
        self.assertEqual(code, 0, err)
        self.assertEqual(global_names.read(self.map), [row(reason="the pool")])
        self.assertIn("extern base::global::StringPool* g_string_pool;\n", self.text("include/pool.h"))
        self.assertIn("// g_unk_7101d47108, the pool", self.text("include/pool.h"))
        self.assertIn("extern base::global::StringPool* g_string_pool;\nconst char", self.text("src/a.cpp"))
        self.assertIn("1 uses and 1 asm labels in 2 files", out)
        self.assertEqual(self.run_tool(rename_global.check)[0], [])

    def test_placeholder_renamed_everywhere_in_code(self):
        code, _, err = self.run_tool(rename_global.rename_global, 0x7101000020, "g_empty", "an empty text", False)
        self.assertEqual(code, 1)   # it is spelled in a string literal: by hand
        self.assertIn("string literal", err)
        self.assertTrue(self.unchanged())

    def test_namespaced_global(self):
        code, _, err = self.run_tool(rename_global.rename_global, 0x7101000030, "g_counter", "x", False)
        self.assertEqual(code, 1)
        self.assertIn("in scope game", err)
        code, out, err = self.run_tool(rename_global.rename_global, 0x7101000030, "game::g_counter", "x", False)
        self.assertEqual(code, 0, err)
        self.assertIn("extern int g_counter;", self.text("include/pool.h"))
        self.assertIn("return game::g_counter + ", self.text("src/a.cpp"))

    def test_refusals(self):
        cases = [((0x7101000040, "g_count", "x"), "function-local static"),
                 ((0x7101000030, "game::Count", "x"), "spelled already"),
                 ((0x7101d47108, "Text", "x"), "a function's name"),
                 ((0x7101d47108, "g_unk_7101d47108", "x"), "placeholder"),
                 ((0x7101d47108, "g_pool", " "), "needs its reason"),
                 ((0x7101d47108, "Count", "x"), "a function's name")]
        for args, why in cases:
            code, _, err = self.run_tool(rename_global.rename_global, *args, False)
            self.assertEqual(code, 1, args)
            self.assertIn(why, err)
            self.assertTrue(self.unchanged())
        code, _, err = self.run_tool(rename_global.rename_global, 0x7101d47108, "g_pool", "x", False, "guess")
        self.assertEqual(code, 1)
        self.assertIn("name_source", err)

    def test_dry_run_changes_nothing(self):
        code, out, _ = self.run_tool(rename_global.rename_global, 0x7101000030, "game::g_counter", "x", True)
        self.assertEqual(code, 0)
        self.assertIn("dry run", out)
        self.assertTrue(self.unchanged())
        # From the label's readable g_string_pool: the scoped rewrite; by the text alone, the use stays undecided.
        code, out, err = self.run_tool(rename_global.rename_global, 0x7101d47108, "g_pool", "x", True, "inferred",
                                       False, True)
        self.assertEqual(code, 0, err + out)
        self.assertIn("UNDECIDED src/a.cpp:7:", out)
        self.assertTrue(self.unchanged())

    def test_revert_is_the_inverse_of_a_placeholder_rename(self):
        # A readable name is reverted by the scoped rewrite (tools/tests/test_rename_global.py): the compiler,
        # stood in for here, finds the unqualified use (marked /*fn*/).
        self.files["include/pool.h"] = HEADER.replace("namespace game {\nextern int g_unk_7101000030;\n}\n",
                                                      "extern int g_unk_7101000050/*fn*/;\n")
        self.files["src/a.cpp"] = '#include "pool.h"\nint Count() { return game_count(g_unk_7101000050/*fn*/); }\n'
        for p, t in self.files.items():
            (self.root / p).write_text(t, encoding="utf-8", newline="")
        self.assertEqual(self.run_tool(rename_global.rename_global, 0x7101000050, "g_total", "x", False)[0], 0)
        self.assertIn("return game_count(g_total/*fn*/);", self.text("src/a.cpp"))
        compiler = stand_in_compiler(self.root, "g_total", "g_unk_7101000050")
        with mock.patch.object(rename, "compiler_ready", lambda: True), \
                mock.patch.object(rename, "syntax_check", compiler), \
                mock.patch.object(rename, "verify_objects", lambda *a: []), \
                mock.patch("baseline.includers", lambda h: {"src/a.cpp"}):
            code, out, err = self.run_tool(rename_global.revert, 0x7101000050, "wrong", False)
        self.assertEqual(code, 0, err + out)
        self.assertIn("reason: wrong", out)
        self.assertTrue(self.unchanged())

    def test_check_flags_stale_spellings(self):
        global_names.write([row(), row(address="0x7101000030", name="game::g_counter", reason="x")], self.map)
        problems = rename_global.check()
        text = "\n".join(problems)
        self.assertIn("include/pool.h: an asm label names 0x7101d47108", text)
        self.assertIn("src/a.cpp: still spells g_unk_7101d47108", text)
        self.assertIn("still spells g_unk_7101000030", text)
        self.assertNotIn("pool.h: still spells g_unk_7101d47108", text)   # the comment's spelling is not code


class Tree(unittest.TestCase):
    def test_tracked_map_is_clean(self):
        self.assertEqual(rename_global.check(), [])


if __name__ == "__main__":
    unittest.main()
