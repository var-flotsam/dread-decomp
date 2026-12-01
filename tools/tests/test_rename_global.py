"""tools/rename_global.py from a readable spelling (review finding T1, 2026-12-01): a revert, a second rename and a
name an asm label gives rewrite the global's own occurrences only, with tools/rename.py's scoped rewrite. The
compiler and the object comparison are stood in for (tools/tests/test_rename.py's stand-in); no game data."""
import contextlib
import io
import tempfile
import unittest
from pathlib import Path
from unittest import mock

from tools.tests import _path  # noqa: F401
from tools.tests.test_rename import stand_in_compiler
import rename
import rename_global
from dread import global_names

ADDR = 0x7101000050

# The global game::g_total. Only the /*fn*/ occurrences are the global; the same spelling is also a type, a
# member, a parameter, a local, a function pointer parameter and another namespace's variable.
TOTAL_H = '''#pragma once
namespace game {
extern int g_total/*fn*/;
}
'''
TOTAL_SRC = '''#include "total.h"
namespace game {
int g_total/*fn*/ = 0;
int Twice() { return g_total/*fn*/ * 2; }
int* Where() { return Keep(1, &g_total/*fn*/); }
bool Over(int a) { return a > g_total/*fn*/; }
}
int Scaled(int scale) { return scale * game::g_total/*fn*/; }
void Bump() { ::game::g_total/*fn*/ += 1; }
namespace other {
int g_total;
int Read() { return g_total + other::g_total; }
}
'''
TOTAL_OTHER = '''#include "total.h"
struct g_total { int x; };
g_total Make() { return g_total{1}; }
struct Acc {
    int g_total;
    int Sum() const { return g_total + 1; }
};
int Get(const Acc& a) { return a.g_total; }
int Add(int g_total) { return g_total + 1; }
void Call(void (*g_total)(int)) { g_total(0); }
void Local() {
    int g_total = 0;
    (void)g_total;
}
'''


def row(address=f"{ADDR:#012x}", name="game::g_total", reason="a running total"):
    return {"address": address, "name": name, "name_source": "inferred", "reason": reason}


class GlobalTree(unittest.TestCase):
    """rename_global on a tree of its own, with the compiler and the object comparison stood in for."""
    FILES = {"include/total.h": TOTAL_H, "src/total.cpp": TOTAL_SRC, "src/other.cpp": TOTAL_OTHER}
    ROWS = [row()]
    OLD, NEW = "g_total", f"g_unk_{ADDR:x}"

    def setUp(self):
        tmp = tempfile.TemporaryDirectory()
        self.addCleanup(tmp.cleanup)
        self.root = Path(tmp.name)
        for p, t in self.FILES.items():
            (self.root / p).parent.mkdir(parents=True, exist_ok=True)
            (self.root / p).write_text(t, encoding="utf-8", newline="")
        self.map = self.root / "global_names.csv"
        read, write = global_names.read, global_names.write
        write(self.ROWS, self.map)
        self.objects = []
        patches = [
            mock.patch.object(rename_global, "ROOT", self.root),
            mock.patch.object(rename, "ROOT", self.root),
            mock.patch.object(rename, "tracked_files", lambda: sorted(self.FILES)),
            mock.patch.object(rename, "tools_mentioning", lambda ident: []),
            mock.patch.object(rename, "compiler_ready", lambda: True),
            mock.patch.object(rename, "syntax_check", stand_in_compiler(self.root, self.OLD, self.NEW)),
            mock.patch.object(rename, "verify_objects", lambda *a: self.objects),
            mock.patch("baseline.includers", lambda h: {p for p in self.FILES if p.endswith(".cpp")
                                                         and f'"{Path(h).name}"' in self.FILES[p]}),
            mock.patch.object(rename_global.functions, "rows", lambda: []),
            mock.patch.object(global_names, "read", lambda path=None: read(self.map)),
            mock.patch.object(global_names, "write", lambda rows, path=None: write(rows, self.map)),
        ]
        for p in patches:
            p.start()
            self.addCleanup(p.stop)

    def run_tool(self, fn, *args, **kw):
        out, err = io.StringIO(), io.StringIO()
        with contextlib.redirect_stdout(out), contextlib.redirect_stderr(err):
            code = fn(*args, **kw)
        return code, out.getvalue(), err.getvalue()

    def text(self, p):
        return (self.root / p).read_text(encoding="utf-8")

    def only_marked_renamed(self, old, new):
        for p, t in self.FILES.items():
            self.assertEqual(self.text(p), t.replace(f"{old}/*fn*/", f"{new}/*fn*/"), p)

    def untouched(self):
        return all(self.text(p) == t for p, t in self.FILES.items()) and global_names.read(self.map) == self.ROWS


class Revert(GlobalTree):
    def test_text_rule(self):
        kind = rename.scope_kind(self.FILES, "game")
        self.assertEqual(kind, "namespace")
        verdicts = {}
        for p, t in self.FILES.items():
            for u in rename.classify(t, p, "g_total", "game", kind, rename.VARIABLE):
                marked = t.startswith("g_total/*fn*/", u.start)
                verdicts.setdefault((marked, u.verdict), []).append(u.why)
        # Nothing of the global's is kept; nothing else is rewritten by the text alone.
        self.assertNotIn((True, rename.OTHER), verdicts)
        self.assertNotIn((False, rename.OWN), verdicts)
        whys = " | ".join(verdicts[(False, rename.OTHER)])
        for why in ("names a type", "used as a type", "declares a variable or member of scope Acc",
                    "a member of an object", "declares a parameter", "declares a local variable",
                    "declares a variable or member of scope other", "qualified with other::"):
            self.assertIn(why, whys)
        self.assertEqual(len(verdicts[(True, rename.OWN)]), 4)       # the declarations and the qualified uses
        self.assertEqual(len(verdicts[(True, rename.UNSURE)]), 3)    # the unqualified operands in game

    def test_revert_keeps_every_other_name(self):
        code, out, err = self.run_tool(rename_global.revert, ADDR, "the code does not support the name", False)
        self.assertEqual(code, 0, err + out)
        self.only_marked_renamed("g_total", self.NEW)
        self.assertEqual(global_names.read(self.map), [])
        self.assertIn("game::g_total -> g_unk_7101000050, 7 uses in 2 files", out)

    def test_dry_run_writes_nothing(self):
        code, out, err = self.run_tool(rename_global.revert, ADDR, "x", True)
        self.assertEqual(code, 0, err + out)
        self.assertTrue(self.untouched())
        self.assertIn("kept src/other.cpp:12:9: declares a local variable", out)

    def test_without_the_compiler_it_stops(self):
        code, out, _ = self.run_tool(rename_global.revert, ADDR, "x", False, False)
        self.assertEqual(code, 1)
        self.assertIn("UNDECIDED src/total.cpp:4:22", out)
        self.assertTrue(self.untouched())

    def test_by_hand_leaves_the_undecided(self):
        code, out, err = self.run_tool(rename_global.revert, ADDR, "x", False, False, True)
        self.assertEqual(code, 0, err + out)
        self.assertIn("return g_total/*fn*/ * 2;", self.text("src/total.cpp"))
        self.assertIn("scale * game::g_unk_7101000050/*fn*/", self.text("src/total.cpp"))
        self.assertEqual(self.text("src/other.cpp"), TOTAL_OTHER)

    def test_objects_that_differ_stop_it(self):
        self.objects = ["src/other.cpp: symbols only after: g_unk_7101000050"]
        code, out, _ = self.run_tool(rename_global.revert, ADDR, "x", False)
        self.assertEqual(code, 1)
        self.assertIn("CHANGED src/other.cpp", out)
        self.assertTrue(self.untouched())


class RenameFromReadable(GlobalTree):
    OLD, NEW = "g_total", "g_sum"

    def test_second_rename_is_scoped(self):
        code, out, err = self.run_tool(rename_global.rename_global, ADDR, "game::g_sum", "the sum", False)
        self.assertEqual(code, 0, err + out)
        self.only_marked_renamed("g_total", "g_sum")
        self.assertEqual(global_names.read(self.map), [row(name="game::g_sum", reason="the sum")])


# Two files each bind their own `s_mask` to a different address with an asm label.
MASK_A = '''static unsigned s_mask/*fn*/ asm("g_unk_7101000060");
unsigned MaskA() { return s_mask/*fn*/ & 7; }
'''
MASK_B = '''static unsigned s_mask asm("g_unk_7101000070");
unsigned MaskB() { return s_mask & 3; }
'''


class LabelledSpelling(GlobalTree):
    FILES = {"src/a.cpp": MASK_A, "src/b.cpp": MASK_B}
    ROWS = []
    OLD, NEW = "s_mask", "g_mask"

    def test_only_the_labelled_file(self):
        code, out, err = self.run_tool(rename_global.rename_global, 0x7101000060, "g_mask", "a mask", False)
        self.assertEqual(code, 0, err + out)
        # The label goes with the blank (here, the marker) before it.
        self.assertEqual(self.text("src/a.cpp"), MASK_A.replace('s_mask/*fn*/ asm("g_unk_7101000060")', "g_mask")
                         .replace("s_mask/*fn*/", "g_mask/*fn*/"))
        self.assertEqual(self.text("src/b.cpp"), MASK_B)


class Objects(unittest.TestCase):
    """rename.object_differences for a variable: the global's own symbol may differ, nothing else."""

    @staticmethod
    def record(sym):
        return {"sections": [{"name": ".text._Z3Getv", "type": 1, "flags": 6, "align": 4, "size": 8, "sha256": "ab",
                              "relocs": [[4, 283, 0, sym]]}, {"name": f".bss.{sym}", "type": 8, "flags": 3,
                                                              "align": 4, "size": 4, "sha256": "", "relocs": []}],
                "symbols": [[sym, f".bss.{sym}", 0, 4, 1, 1, 0]]}

    def test_own_symbol_only(self):
        rows = [{"address": "0x7101000050", "name": "game::g_total"}]
        reverted = [{"address": "0x7101000050", "name": "game::g_unk_7101000050"}]
        before = {"src/a.cpp": self.record("_ZN4game7g_totalE")}
        after = {"src/a.cpp": self.record("_ZN4game16g_unk_7101000050E")}
        self.assertEqual(rename.object_differences(before, after, rows, reverted, rename.VARIABLE), [])
        # Another namespace's g_total in its place: the collateral T1 describes.
        other = {"src/a.cpp": self.record("_ZN5other7g_totalE")}
        self.assertEqual(len(rename.object_differences(other, after, rows, reverted, rename.VARIABLE)), 1)
        # The global as a template argument, inside another symbol.
        user = "_Z3UseIXadL_ZN4game7g_totalEEEvv"
        self.assertEqual(rename.object_differences(
            {"a": self.record(user)}, {"a": self.record(user.replace("4game7g_total", "4game16g_unk_7101000050"))},
            rows, reverted, rename.VARIABLE), [])
        plain = [{"address": "0x7101000050", "name": "g_total"}]
        self.assertEqual(rename.object_differences(
            {"a": self.record("_Z3UseIXadL_Z7g_totalEEvv")}, {"a": self.record("_Z3UseIXadL_Z16g_unk_7101000050EEvv")},
            plain, [{"address": "0x7101000050", "name": "g_unk_7101000050"}], rename.VARIABLE), [])
        self.assertEqual(rename.object_differences({"a": self.record("g_total")}, {"a": self.record(
            "g_unk_7101000050")}, plain, [{"address": "0x7101000050", "name": "g_unk_7101000050"}],
            rename.VARIABLE), [])


class Diagnostics(unittest.TestCase):
    def test_relative_include_paths_are_repository_paths(self):
        # A header included by a relative path is reported through it; it must match the header's own path.
        self.assertEqual(rename.repo_path("src/game/UnkTU2544/../../game_5821e4/UnkStaticInit.h"),
                         "src/game_5821e4/UnkStaticInit.h")
        self.assertEqual(rename.repo_path(str(rename.ROOT / "src" / "a.cpp")), "src/a.cpp")
        self.assertEqual(rename.repo_path("./src/a.cpp"), "src/a.cpp")


if __name__ == "__main__":
    unittest.main()
