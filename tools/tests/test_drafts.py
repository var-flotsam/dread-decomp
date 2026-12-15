"""tools/drafts.py: the text side (includes for a new folder, the tier-2 note, the index). No compiler and no
game data."""
import contextlib
import io
import tempfile
import unittest
from pathlib import Path

from tools.tests import _path  # noqa: F401
import drafts
from dread import drafts_index

SRC = """// Unit 7: sets the thing up. Names and layouts are placeholders.
#include "types.h"
#include "UnkLocal.h"
#include "../../../src/game_s2/UnkShared.h"

void fn_7100000100(UnkA* self);
u32 fn_7100000200(UnkA* self);

void fn_7100000100(UnkA* self) {
    self->a = fn_7100000200(self);
}

// Counts them.
u32 fn_7100000200(UnkA* self) {
    return self->n;
}
"""


class Includes(unittest.TestCase):
    def test_an_include_relative_to_the_folder_follows_the_file(self):
        with tempfile.TemporaryDirectory() as tmp:
            root = Path(tmp)
            old, new = root / "drafts" / "game" / "CFoo", root / "src" / "game" / "CFoo"
            for d in (old, new, root / "src" / "game_s2"):
                d.mkdir(parents=True)
            (old / "UnkLocal.h").write_text("", encoding="utf-8")
            (root / "src" / "game_s2" / "UnkShared.h").write_text("", encoding="utf-8")
            out = drafts.rehome(SRC, old, new)
        self.assertIn('#include "types.h"', out)                       # found through include/: untouched
        self.assertIn('#include "../../game_s2/UnkShared.h"', out)
        self.assertIn('#include "../../../drafts/game/CFoo/UnkLocal.h"', out)   # still where it was: seen, not lost
        self.assertEqual(out.count("#include"), 3)

    def test_and_back(self):
        with tempfile.TemporaryDirectory() as tmp:
            root = Path(tmp)
            old, new = root / "src" / "game" / "CFoo", root / "drafts" / "game" / "CFoo"
            for d in (old, new, root / "src" / "game_s2"):
                d.mkdir(parents=True)
            (root / "src" / "game_s2" / "UnkShared.h").write_text("", encoding="utf-8")
            text = '#include "../../game_s2/UnkShared.h"\n'
            self.assertEqual(drafts.rehome(text, old, new), '#include "../../../src/game_s2/UnkShared.h"\n')


class Note(unittest.TestCase):
    def test_the_definition_is_found_not_the_declaration_or_the_call(self):
        lines = SRC.split("\n")
        self.assertEqual(lines[drafts.definition_line(lines, "fn_7100000100")], "void fn_7100000100(UnkA* self) {")
        self.assertEqual(lines[drafts.definition_line(lines, "fn_7100000200")], "u32 fn_7100000200(UnkA* self) {")
        self.assertIsNone(drafts.definition_line(lines, "fn_7100000300"))

    def test_a_definition_over_several_lines(self):
        lines = ["void fn_7100000100(UnkA* self,", "                   u32 n);", "", "void fn_7100000100(UnkA* self,",
                 "                   u32 n) {", "}"]
        self.assertEqual(drafts.definition_line(lines, "fn_7100000100"), 3)

    def test_the_note_goes_above_the_definition_once(self):
        text, missing = drafts.annotate(SRC, ["fn_7100000100"])
        lines = text.split("\n")
        i = lines.index("void fn_7100000100(UnkA* self) {")
        self.assertEqual(lines[i - 1], drafts.MINOR_NOTE)
        self.assertEqual(missing, [])
        self.assertEqual(drafts.annotate(text, ["fn_7100000100"])[0], text)

    def test_a_function_with_a_note_keeps_its_own(self):
        own = SRC.replace("// Counts them.", "// NON_MATCHING(minor): x9 and x10 swapped.\n// Counts them.")
        self.assertEqual(drafts.annotate(own, ["fn_7100000200"]), (own, []))

    def test_a_comment_block_is_kept_together(self):
        text, _ = drafts.annotate(SRC, ["fn_7100000200"])
        lines = text.split("\n")
        i = lines.index("u32 fn_7100000200(UnkA* self) {")
        self.assertEqual(lines[i - 2:i], ["// Counts them.", drafts.MINOR_NOTE])

    def test_a_name_with_no_definition_is_reported(self):
        self.assertEqual(drafts.annotate(SRC, ["fn_7100000300"]), (SRC, ["fn_7100000300"]))


class Header(unittest.TestCase):
    LINES = ["// Unit 7. Names and layouts are placeholders.", '#include "types.h"', "",
             "struct UnkA;", "void fn_7100000300(UnkA* self);  // resets it", "u32 fn_7100000400(UnkA* self,",
             "                  u32 n);", "extern u32 g_unk_7100000500, g_unk_7100000600;", "",
             "void fn_7100000100(UnkA* self) {", "    fn_7100000300(self);", "}"]

    def test_the_declaration_goes_and_the_header_comes(self):
        out = drafts.take_header(self.LINES, 5, "fn_7100000300", "game/UnkA.h")
        self.assertEqual(out[1:3], ['#include "types.h"', '#include "game/UnkA.h"'])
        self.assertNotIn("void fn_7100000300(UnkA* self);  // resets it", out)
        self.assertIn("    fn_7100000300(self);", out)                       # the call stays
        self.assertEqual(len(out), len(self.LINES))

    def test_a_header_that_is_included_is_not_included_twice(self):
        lines = self.LINES[:2] + ['#include "game/UnkA.h"'] + self.LINES[2:]
        out = drafts.take_header(lines, 6, "fn_7100000300", "game/UnkA.h")
        self.assertEqual(out.count('#include "game/UnkA.h"'), 1)
        self.assertEqual(len(out), len(lines) - 1)

    def test_a_file_without_includes_gets_it_under_its_comment(self):
        lines = ["// Unit 7.", "// Placeholders.", "void fn_7100000300();", "void fn_7100000100() {", "}"]
        out = drafts.take_header(lines, 3, "fn_7100000300", "game/UnkA.h")
        self.assertEqual(out[:3], ["// Unit 7.", "// Placeholders.", '#include "game/UnkA.h"'])

    def test_what_is_not_one_statement_on_one_line_is_left_for_a_person(self):
        self.assertIsNone(drafts.take_header(self.LINES, 6, "fn_7100000400", "game/UnkA.h"))    # two lines
        self.assertIsNone(drafts.take_header(self.LINES, 8, "g_unk_7100000500", "game/UnkA.h"))  # two globals
        self.assertIsNone(drafts.take_header(self.LINES, 11, "fn_7100000300", "game/UnkA.h"))    # the wrong line
        self.assertIsNone(drafts.take_header(self.LINES, 40, "fn_7100000300", "game/UnkA.h"))


class Tree(unittest.TestCase):
    """promote reads the tree once and keeps it in step with what it writes (put), not from the disk again."""

    def test_a_write_and_a_removal_reach_the_tree(self):
        saved, root = dict(drafts._state), drafts.ROOT
        try:
            with tempfile.TemporaryDirectory() as d:
                drafts.ROOT = Path(d).resolve()
                drafts._state["tree"] = {"include/a.h": "void fn_7100000100();\n"}
                path = drafts.ROOT / "src" / "x.cpp"
                path.parent.mkdir()
                drafts.put(path, "void fn_7100000100() {}\n")
                self.assertEqual(path.read_text(encoding="utf-8"), "void fn_7100000100() {}\n")
                self.assertEqual(drafts.tree()["src/x.cpp"], "void fn_7100000100() {}\n")
                drafts.put(path, None)
                self.assertFalse(path.exists())
                self.assertEqual(drafts.tree(), {"include/a.h": "void fn_7100000100();\n"})
        finally:
            drafts.ROOT = root
            drafts._state.clear()
            drafts._state.update(saved)


class Twice(unittest.TestCase):
    """promote holds a draft whose file defines, besides its own function, one that src/ defines already (a copy
    of its whole unit): moving it would define those a second time (check.py's DUPLICATE)."""

    FOUND = [{"address": 0x7100000100, "name": "fn_7100000100", "difference": "registers or order"},
             {"address": 0x7100000200, "name": "Count", "difference": "match"},
             {"address": 0x7100000300, "name": "fn_7100000300", "difference": "match"}]

    def setUp(self):
        self.saved = dict(drafts._state)
        drafts._state["defined"] = {0x7100000100, 0x7100000200}

    def tearDown(self):
        drafts._state.clear()
        drafts._state.update(self.saved)

    def test_the_other_functions_src_defines_are_named_not_the_draft_s_own(self):
        self.assertEqual(drafts.already_defined(self.FOUND, 0x7100000100), ["Count (0x7100000200)"])
        self.assertEqual(drafts.already_defined(self.FOUND[:1], 0x7100000100), [])
        self.assertEqual(drafts.already_defined("error: no such file", 0x7100000100), [])

    def test_a_dry_promote_holds_it_without_judging_it(self):
        import argparse
        import contextlib
        import io
        row = {"address": "0x7100000100", "file": "drafts/game/fn_7100000100.cpp", "difference": "registers or order"}
        real = drafts.read_index, drafts.functions, drafts.verdicts
        drafts.read_index = lambda: [row]
        drafts.functions = lambda src: self.FOUND
        drafts.verdicts = lambda *a, **k: self.fail("a draft held on what src/ defines is not judged")
        out = io.StringIO()
        try:
            args = argparse.Namespace(files=[drafts.ROOT / row["file"]], jobs=1, functional=False, verdicts=None,
                                      version="2.1.0", write=False)
            with contextlib.redirect_stdout(out):
                self.assertEqual(drafts.cmd_promote(args), 0)
        finally:
            drafts.read_index, drafts.functions, drafts.verdicts = real
        self.assertIn("held   0x7100000100", out.getvalue())
        self.assertIn("src/ defines 1 other function of this file already: Count (0x7100000200)", out.getvalue())
        self.assertIn("0 can move to src/, 1 held", out.getvalue())


class Names(unittest.TestCase):
    """A worker's unit-named file keeps its name through drafts/ into src/ (CLAUDE.md, "Files by unit")."""

    def setUp(self):
        from unittest import mock
        self.tmp = tempfile.TemporaryDirectory()
        self.addCleanup(self.tmp.cleanup)
        self.root = Path(self.tmp.name).resolve()
        for p in (mock.patch.object(drafts, "ROOT", self.root),
                  mock.patch.object(drafts, "unit_folder", lambda a: "game/CFoo"),
                  mock.patch.object(drafts, "grade", lambda src, a: {"difference": "operations", "similarity": "80.0",
                                                                     "differing_instructions": "3"}),
                  mock.patch.dict(drafts._state, {"sizes": {0x71007b583c: 1036}})):
            p.start()
            self.addCleanup(p.stop)

    def source(self, name):
        path = self.root / "build" / name
        path.parent.mkdir(parents=True, exist_ok=True)
        path.write_text("void fn_71007b583c() {}\n", encoding="utf-8")
        return path

    def test_which_names_are_kept(self):
        self.assertTrue(drafts.unit_named("CDoorEmmyFXComponent_Shake_l7b583c.cpp", 0x71007b583c))
        for name in ("CDoorEmmyFXComponent_Shake_l7b583d.cpp", "fn_71007b583c.cpp", "71007b583c.cpp",
                     "CFoo_<What>_l7b583c.cpp", "fn_71007b583c_l7b583c.cpp", "CFoo_Shake_l7b583c.h"):
            self.assertFalse(drafts.unit_named(name, 0x71007b583c), name)

    def test_add_keeps_a_unit_named_file_and_replaces_an_address_named_one(self):
        rows = []
        first = drafts.add(self.source("71007b583c.cpp"), 0x71007b583c, "w1", rows=rows)
        self.assertEqual(first["file"], "drafts/game/CFoo/fn_71007b583c.cpp")
        row = drafts.add(self.source("CDoorEmmyFXComponent_Shake_l7b583c.cpp"), 0x71007b583c, "w3", replace=True,
                         rows=rows)
        self.assertEqual(row["file"], "drafts/game/CFoo/CDoorEmmyFXComponent_Shake_l7b583c.cpp")
        self.assertEqual([r["file"] for r in rows], [row["file"]])
        self.assertFalse((self.root / first["file"]).exists())   # the old draft goes with its row
        self.assertTrue((self.root / row["file"]).is_file())

    def test_promote_lands_it_under_its_own_name(self):
        named = "drafts/game/CFoo/CDoorEmmyFXComponent_Shake_l7b583c.cpp"
        dst = self.root / "src" / "game" / "CFoo" / "CDoorEmmyFXComponent_Shake_l7b583c.cpp"
        self.assertEqual(drafts.landing(named), dst)
        self.assertEqual(drafts.landing("drafts/game/CFoo/fn_71007b583c.cpp"), dst.with_name("fn_71007b583c.cpp"))

    def test_promote_holds_a_draft_whose_name_is_taken_and_lands_no_second_file(self):
        import argparse
        import contextlib
        import io
        from unittest import mock
        named = "drafts/game/CFoo/CDoorEmmyFXComponent_Shake_l7b583c.cpp"
        (self.root / named).parent.mkdir(parents=True)
        (self.root / named).write_text("void fn_71007b583c() {}\n", encoding="utf-8")
        taken = self.root / "src" / "game" / "CFoo" / "CDoorEmmyFXComponent_Shake_l7b583c.cpp"
        taken.parent.mkdir(parents=True)
        taken.write_text("void fn_71007b583c() {}\n", encoding="utf-8")
        row = {"address": "0x71007b583c", "file": named, "difference": "match", "note": ""}
        found = [{"address": 0x71007b583c, "name": "fn_71007b583c", "difference": "match"}]
        out = io.StringIO()
        with mock.patch.object(drafts, "read_index", lambda: [row]), \
                mock.patch.object(drafts, "functions", lambda src: found), \
                mock.patch.object(drafts, "write_index", lambda rows: None), \
                mock.patch.dict(drafts._state, {"defined": set()}), contextlib.redirect_stdout(out):
            args = argparse.Namespace(files=[self.root / named], jobs=1, functional=False, verdicts=None,
                                      version="2.1.0", write=True)
            self.assertEqual(drafts.cmd_promote(args), 0)
        self.assertIn("held   0x71007b583c", out.getvalue())
        self.assertIn("CDoorEmmyFXComponent_Shake_l7b583c.cpp exists", out.getvalue())
        self.assertEqual(sorted(p.name for p in taken.parent.iterdir()), [taken.name])   # no fn_<addr>.cpp beside it
        self.assertTrue((self.root / named).is_file())


class FileVerdicts(unittest.TestCase):
    """promote --verdicts takes a verdict of a file by its address and its digest, never by the address alone."""

    FOUND = [{"address": 0x7100000100, "name": "fn_7100000100", "difference": "registers or order",
              "verdict_digests": ("a1:now", "legacy-now")}]

    def verdicts_file(self, tmp, *objs):
        import json
        path = Path(tmp) / "v.json"
        path.write_text(json.dumps(list(objs)), encoding="utf-8")
        return path

    def test_a_verdict_of_other_code_is_not_taken(self):
        with tempfile.TemporaryDirectory() as tmp:
            state = {"drafts/game/fn_7100000100.cpp": self.FOUND}
            got = drafts.file_verdicts([self.verdicts_file(tmp, {"address": "0x7100000100", "digest": "a1:old",
                                                                 "verdict": "proved"})], state)
            self.assertEqual(got[0x7100000100][0], drafts.STALE)
            got = drafts.file_verdicts([self.verdicts_file(tmp, {"address": "0x7100000100", "verdict": "proved"})],
                                       state)
            self.assertEqual(got[0x7100000100][0], drafts.STALE)     # no digest: not taken either
            for digest in ("a1:now", "legacy-now"):
                got = drafts.file_verdicts([self.verdicts_file(tmp, {"address": "0x7100000100", "digest": digest,
                                                                     "verdict": "proved", "detail": "walk"})], state)
                self.assertEqual(got[0x7100000100], ("proved", "walk"))

    def test_promote_holds_a_draft_whose_verdict_is_of_other_code(self):
        import argparse
        import contextlib
        import io
        row = {"address": "0x7100000100", "file": "drafts/game/fn_7100000100.cpp", "difference": "registers or order"}
        real = drafts.read_index, drafts.functions, drafts.verdicts
        drafts.read_index = lambda: [row]
        drafts.functions = lambda src: self.FOUND
        drafts.verdicts = lambda *a, **k: self.fail("the verdicts come from the file")
        out = io.StringIO()
        try:
            with tempfile.TemporaryDirectory() as tmp:
                args = argparse.Namespace(files=[drafts.ROOT / row["file"]], jobs=1, functional=False, write=False,
                                          version="2.1.0", verdicts=[self.verdicts_file(
                                              tmp, {"address": "0x7100000100", "digest": "a1:old", "verdict": "proved"})])
                with contextlib.redirect_stdout(out):
                    self.assertEqual(drafts.cmd_promote(args), 0)
        finally:
            drafts.read_index, drafts.functions, drafts.verdicts = real
        self.assertIn("not yet  0x7100000100", out.getvalue())
        self.assertIn(f"tools/equiv_test.py says {drafts.STALE}", out.getvalue())


def index_row(address, file="drafts/a.cpp", difference="match", note="", size="12"):
    return {"address": address, "size": size, "file": file, "difference": difference, "similarity": "100.0",
            "differing_instructions": "0", "from": "t", "note": note}


class Index(unittest.TestCase):
    """The drafts' rows, one file each under drafts/index/ (tools/dread/drafts_index.py)."""

    def setUp(self):
        tmp = tempfile.TemporaryDirectory()
        self.addCleanup(tmp.cleanup)
        self.dir = Path(tmp.name) / "index"
        old = drafts.INDEX
        drafts.INDEX = self.dir
        self.addCleanup(setattr, drafts, "INDEX", old)

    def test_rows_are_written_one_file_each_with_the_table_s_columns(self):
        rows = [index_row("0x7100000200", "drafts/b.cpp", "operations"), index_row("0x7100000100", note="held: x")]
        drafts.write_index(rows)
        self.assertEqual(sorted(p.name for p in self.dir.iterdir()), ["0x7100000100.csv", "0x7100000200.csv"])
        text = (self.dir / "0x7100000100.csv").read_bytes().decode("utf-8")
        self.assertEqual(text, ",".join(drafts.FIELDS) + "\n0x7100000100,12,drafts/a.cpp,match,100.0,0,t,held: x\n")
        back = drafts.read_index()
        self.assertEqual([r["address"] for r in back], ["0x7100000100", "0x7100000200"])
        self.assertEqual(back[0]["note"], "held: x")

    def test_only_changed_rows_are_written_and_removed_rows_go(self):
        drafts.write_index([index_row("0x7100000100"), index_row("0x7100000200"), index_row("0x7100000300")])
        stamp = (self.dir / "0x7100000100.csv").stat().st_mtime_ns
        changed = drafts_index.write([index_row("0x7100000100"), index_row("0x7100000200", note="new")], self.dir)
        self.assertEqual(changed, 2)                        # one rewritten, one removed
        self.assertEqual((self.dir / "0x7100000100.csv").stat().st_mtime_ns, stamp)
        self.assertFalse((self.dir / "0x7100000300.csv").exists())
        self.assertEqual([r["note"] for r in drafts.read_index()], ["", "new"])
        self.assertEqual([p.name for p in self.dir.iterdir() if p.suffix == ".tmp"], [])

    def test_two_rows_of_one_address_are_refused_before_anything_is_written(self):
        with self.assertRaises(SystemExit) as e:
            drafts.write_index([index_row("0x7100000100"), index_row("0x7100000100", "drafts/b.cpp")])
        self.assertIn("two rows of 0x7100000100", str(e.exception))
        self.assertFalse(self.dir.exists())

    def test_a_malformed_row_file_is_refused_naming_it(self):
        head = ",".join(drafts.FIELDS)
        self.dir.mkdir()
        cases = (("0x7100000200,8,drafts/b.cpp,operations,50.0,1,t,one, two", "9 fields where the header has 8"),
                 ("0x7100000200,8,drafts/b.cpp", "3 fields where the header has 8"),
                 ("0x7100000300,8,drafts/b.cpp,operations,50.0,1,t,x", "whose file is drafts/index/0x7100000300.csv"),
                 ("0x7100000200,8,drafts/b.cpp,operations,50.0,1,t,x\n0x7100000200,8,c,d,1,1,t,y", "2 rows"))
        for body, why in cases:
            with self.subTest(why=why):
                (self.dir / "0x7100000200.csv").write_text(f"{head}\n{body}\n", encoding="utf-8")
                with self.assertRaises(SystemExit) as e:
                    drafts.read_index()
                self.assertIn("drafts/index/0x7100000200.csv", str(e.exception))
                self.assertIn(why, str(e.exception))
        (self.dir / "0x7100000200.csv").write_text(f'{head}\n0x7100000200,8,drafts/b.cpp,operations,50.0,1,t,"one, two"\n',
                                                   encoding="utf-8")
        self.assertEqual(drafts.read_index()[0]["note"], "one, two")   # quoted: fine
        (self.dir / "0x7100000200.csv").write_text("address,size\n0x7100000200,8\n", encoding="utf-8")
        with self.assertRaises(SystemExit) as e:
            drafts.read_index()
        self.assertIn("its header is address,size", str(e.exception))

    def test_anything_but_a_row_file_in_the_folder_is_refused(self):
        # (review of #1277: a reader that skipped one lost its row, and `git add drafts/index` would track it)
        drafts.write_index([index_row("0x7100000100")])
        good = (self.dir / "0x7100000100.csv").read_text(encoding="utf-8")
        for name in ("0x7100000200.CSV", "0x7100000200.csv.tmp", "7100000200.csv", "0x07100000200.csv",
                     "0x7100000A00.csv", "notes.txt"):
            with self.subTest(name=name):
                (self.dir / name).write_text(good.replace("0x7100000100", "0x7100000200"), encoding="utf-8")
                try:
                    with self.assertRaises(SystemExit) as e:
                        drafts.read_index()
                    self.assertIn(f"drafts/index/{name}: not a row file", str(e.exception))
                finally:
                    (self.dir / name).unlink()
        (self.dir / "0x7100000300.csv").mkdir()
        with self.assertRaises(SystemExit) as e:
            drafts.read_index()
        self.assertIn("0x7100000300.csv: not a row file", str(e.exception))
        (self.dir / "0x7100000300.csv").rmdir()
        for written in ("7100000100", " 0x7100000100", "0X7100000100", "0x07100000100"):
            with self.subTest(address=written):
                (self.dir / "0x7100000100.csv").write_text(good.replace("\n0x7100000100,", f"\n{written},"),
                                                           encoding="utf-8")
                with self.assertRaises(SystemExit) as e:
                    drafts.read_index()
                self.assertIn(f"its address is written {written!r}", str(e.exception))
        (self.dir / "0x7100000100.csv").write_text(good, encoding="utf-8")
        self.assertEqual([r["address"] for r in drafts.read_index()], ["0x7100000100"])

    def test_no_folder_is_no_rows(self):
        self.assertEqual(drafts.read_index(), [])

    def test_the_view_is_the_old_table(self):
        rows = [index_row("0x7100000200", "drafts/b.cpp", "operations", note="a, b"), index_row("0x7100000100")]
        text = drafts_index.table_text(rows)
        self.assertEqual(text.splitlines()[1:], ["0x7100000100,12,drafts/a.cpp,match,100.0,0,t,",
                                                 '0x7100000200,12,drafts/b.cpp,operations,100.0,0,t,"a, b"'])
        self.assertEqual(drafts_index.parse_table(text, "view"), sorted(rows, key=lambda r: r["address"]))

    def test_the_committed_rows_read_and_name_their_files(self):
        rows = drafts_index.read()
        self.assertGreater(len(rows), 0)
        self.assertEqual(len({r["address"] for r in rows}), len(rows))
        self.assertFalse((drafts_index.ROOT / drafts_index.LEGACY).exists())   # the one table is gone


class LegacyImport(unittest.TestCase):
    """A table of the old one-file form carried into the row files (the split, and a branch cut before it)."""

    def test_without_a_base_every_row_is_written(self):
        mine = [index_row("0x7100000100"), index_row("0x7100000200")]
        self.assertEqual(drafts_index.legacy_changes(mine, None), (mine, []))

    def test_with_a_base_only_what_the_branch_changed(self):
        base = [index_row("0x7100000100"), index_row("0x7100000200"), index_row("0x7100000300")]
        mine = [index_row("0x7100000100"), index_row("0x7100000200", note="graded again"),
                index_row("0x7100000400", "drafts/d.cpp")]
        put, removed = drafts_index.legacy_changes(mine, base)
        self.assertEqual([r["address"] for r in put], ["0x7100000200", "0x7100000400"])
        self.assertEqual(removed, ["0x7100000300"])

    def test_the_command_applies_them_to_the_row_files(self):
        with tempfile.TemporaryDirectory() as tmp:
            old = drafts.INDEX
            drafts.INDEX = Path(tmp) / "index"
            try:
                # main moved since the branch was cut: it changed 0x...100 and added 0x...500
                drafts_index.write([index_row("0x7100000100", note="main's"), index_row("0x7100000200"),
                                    index_row("0x7100000300"), index_row("0x7100000500")], drafts.INDEX)
                legacy = Path(tmp) / "INDEX.csv"
                legacy.write_text(drafts_index.table_text([index_row("0x7100000100"),
                                                          index_row("0x7100000200", note="mine"),
                                                          index_row("0x7100000400")]), encoding="utf-8")
                base = drafts_index.table_text([index_row("0x7100000100"), index_row("0x7100000200"),
                                                index_row("0x7100000300")])
                args = type("A", (), {"import_": legacy, "base": "BASE", "out": None})()
                ran = []

                def show(cmd, **kw):
                    ran.append(cmd)
                    return type("R", (), {"returncode": 0, "stdout": base, "stderr": ""})()
                real = drafts.subprocess.run
                drafts.subprocess.run = show
                try:
                    with contextlib.redirect_stdout(io.StringIO()) as out:
                        self.assertEqual(drafts.cmd_index(args), 0)
                finally:
                    drafts.subprocess.run = real
                got = {r["address"]: r["note"] for r in drafts.read_index()}
            finally:
                drafts.INDEX = old
        self.assertEqual(ran, [["git", "show", "BASE:drafts/INDEX.csv"]])
        self.assertEqual(got, {"0x7100000100": "main's", "0x7100000200": "mine", "0x7100000400": "",
                               "0x7100000500": ""})   # 0x...300 the branch removed; main's own changes kept
        self.assertIn("2 rows of", out.getvalue())
        self.assertIn("1 removed", out.getvalue())

    def test_a_row_both_sides_changed_is_a_conflict(self):
        # (review of #1277: the import wrote the branch's row over main's change, and brought back a row main had
        # removed, where the table driver conflicts)
        base = [index_row("0x7100000100"), index_row("0x7100000200"), index_row("0x7100000300"),
                index_row("0x7100000600"), index_row("0x7100000700")]
        current = [index_row("0x7100000100"), index_row("0x7100000200", note="main's"),   # main changed 200,
                   index_row("0x7100000500", note="main's"), index_row("0x7100000600", note="both"),  # removed 300,
                   index_row("0x7100000700", note="main's")]                          # added 500, changed 600, 700
        mine = [index_row("0x7100000100", note="mine"), index_row("0x7100000200", note="mine"),
                index_row("0x7100000300", note="mine"), index_row("0x7100000400"),
                index_row("0x7100000500", note="mine"), index_row("0x7100000600", note="both")]   # removed 700
        put, removed = drafts_index.legacy_changes(mine, base)
        self.assertEqual(drafts_index.legacy_conflicts(put, removed, base, current), [
            "0x7100000200: main changed it, this branch changed it",
            "0x7100000300: main removed it, this branch changed it",
            "0x7100000500: main added it, this branch added it",
            "0x7100000700: main changed it, this branch removed it"])   # 100 and 400 the branch alone; 600 the same
        self.assertEqual(drafts_index.legacy_conflicts(put, removed, base, base), [])   # main changed nothing

    def test_the_command_stops_on_a_conflict_and_writes_nothing(self):
        # the review's import_case2: main regraded B and removed C (promoted); the branch changed A, B and C, added D
        with tempfile.TemporaryDirectory() as tmp:
            old = drafts.INDEX
            drafts.INDEX = Path(tmp) / "index"
            try:
                drafts_index.write([index_row("0x7100000100"), index_row("0x7100000200", note="b-main-note")],
                                   drafts.INDEX)
                before = {p.name: p.read_bytes() for p in drafts.INDEX.iterdir()}
                legacy = Path(tmp) / "INDEX.csv"
                legacy.write_text(drafts_index.table_text([
                    index_row("0x7100000100", note="a"), index_row("0x7100000200", note="b"),
                    index_row("0x7100000300", note="c-branch"), index_row("0x7100000400", note="d")]),
                    encoding="utf-8")
                base = drafts_index.table_text([index_row("0x7100000100"), index_row("0x7100000200"),
                                                index_row("0x7100000300")])
                args = type("A", (), {"import_": legacy, "base": "BASE", "out": None})()
                real = drafts.subprocess.run
                drafts.subprocess.run = lambda cmd, **kw: type("R", (), {"returncode": 0, "stdout": base,
                                                                         "stderr": ""})()
                try:
                    with contextlib.redirect_stdout(io.StringIO()) as out, self.assertRaises(SystemExit) as e:
                        drafts.cmd_index(args)
                finally:
                    drafts.subprocess.run = real
                after = {p.name: p.read_bytes() for p in drafts.INDEX.iterdir()}
            finally:
                drafts.INDEX = old
        self.assertEqual(after, before)   # nothing written: not A's or D's rows either
        self.assertIn("CONFLICT  0x7100000200: main changed it, this branch changed it", out.getvalue())
        self.assertIn("CONFLICT  0x7100000300: main removed it, this branch changed it", out.getvalue())
        self.assertNotIn("0x7100000100", out.getvalue())
        self.assertIn("2 rows", str(e.exception))
        self.assertIn("nothing was written", str(e.exception))

    def test_the_view_command_writes_the_table(self):
        with tempfile.TemporaryDirectory() as tmp:
            old = drafts.INDEX
            drafts.INDEX = Path(tmp) / "index"
            try:
                drafts_index.write([index_row("0x7100000200"), index_row("0x7100000100")], drafts.INDEX)
                out_path = Path(tmp) / "view.csv"
                args = type("A", (), {"import_": None, "base": None, "out": out_path})()
                with contextlib.redirect_stdout(io.StringIO()):
                    self.assertEqual(drafts.cmd_index(args), 0)
                text = out_path.read_text(encoding="utf-8")
            finally:
                drafts.INDEX = old
        self.assertEqual([ln.split(",")[0] for ln in text.splitlines()], ["address", "0x7100000100", "0x7100000200"])

    def test_the_kinds_are_the_table_s_words(self):
        self.assertEqual(drafts.KINDS["registers"], "registers or order")
        self.assertEqual(drafts.KINDS["control"], "control flow")

    def test_a_long_reason_is_cut(self):
        self.assertEqual(drafts.short("a  b\n c"), "a b c")
        self.assertEqual(len(drafts.short("x" * 300, 100)), 100)


class Absorb(unittest.TestCase):
    """drafts.py absorb over a made-up tree: text only, nothing compiled."""
    UNIT = """// Unit 180: lookups. Names are placeholders.
#include "game/UnkTU180.h"

static u32 Count(UnkA* self);

void fn_710015dc04(UnkA* self) {
    self->n = 0;
}

u32 CLookup::Find(UnkA* self,
                  u32 key) {
    return key;
}
"""

    def tree(self, root: Path) -> list[dict]:
        (root / "src" / "game" / "UnkTU180").mkdir(parents=True)
        (root / "drafts" / "game" / "UnkTU180").mkdir(parents=True)
        (root / "drafts" / "game" / "Other").mkdir(parents=True)
        (root / "src" / "game" / "UnkTU180" / "Lookup.cpp").write_text(self.UNIT, encoding="utf-8")
        rows = []
        for addr, folder in ((0x710015dc04, "UnkTU180"), (0x710015ddc0, "UnkTU180"), (0x710015e600, "Other"),
                             (0x710015e800, "UnkTU180")):
            f = root / "drafts" / "game" / folder / f"fn_{addr:x}.cpp"
            f.write_text(f"void fn_{addr:x}() {{}}\n", encoding="utf-8")
            rows.append({"address": f"0x{addr:x}", "size": "8", "file": f.relative_to(root).as_posix(),
                         "difference": "operations", "similarity": "98.9", "differing_instructions": "1",
                         "from": "t", "note": ""})
        return rows

    def run_absorb(self, names, listed, write, into="src/game/UnkTU180/Lookup.cpp", extra=None):
        with tempfile.TemporaryDirectory() as tmp:
            root = Path(tmp).resolve()
            rows = self.tree(root)
            for rel, text in (extra or {}).items():
                (root / rel).write_text(text, encoding="utf-8")
            old = drafts.ROOT
            drafts.ROOT = root
            try:
                done, problems = drafts.absorb([root / n for n in names], root / into, rows, listed, write)
                left = sorted(p.relative_to(root).as_posix() for p in (root / "drafts").rglob("*"))
            finally:
                drafts.ROOT = old
        return done, problems, [r["address"] for r in rows], left

    def test_a_draft_the_target_defines_by_its_placeholder_goes_with_its_row(self):
        done, problems, rows, left = self.run_absorb(["drafts/game/UnkTU180/fn_710015dc04.cpp"], {}, True)
        self.assertEqual(problems, [])
        self.assertEqual(len(done), 1)
        self.assertIn("removed  0x710015dc04", done[0])
        self.assertIn("defines it as fn_710015dc04", done[0])
        self.assertNotIn("0x710015dc04", rows)
        self.assertNotIn("drafts/game/UnkTU180/fn_710015dc04.cpp", left)

    def test_by_its_name_in_the_function_list_over_several_lines(self):
        done, problems, rows, _ = self.run_absorb(["drafts/game/UnkTU180/fn_710015ddc0.cpp"],
                                                  {0x710015ddc0: "CLookup::Find"}, True)
        self.assertEqual(problems, [])
        self.assertIn("defines it as CLookup::Find", done[0])
        self.assertNotIn("0x710015ddc0", rows)

    def test_a_function_only_declared_there_stays(self):
        done, problems, _, left = self.run_absorb(["drafts/game/Other/fn_710015e600.cpp"], {0x710015e600: "Count"},
                                                  True)
        self.assertEqual(done, [])
        self.assertEqual(len(problems), 1)
        self.assertIn("drafts/game/Other/fn_710015e600.cpp", left)

    def test_the_folder_a_draft_leaves_empty_goes_too(self):
        unit = self.UNIT + "\nstatic u32 Count(UnkA* self) {\n    return self->n;\n}\n"
        done, problems, _, left = self.run_absorb(["drafts/game/Other/fn_710015e600.cpp"], {0x710015e600: "Count"},
                                                  True, extra={"src/game/UnkTU180/Lookup.cpp": unit})
        self.assertEqual(problems, [])
        self.assertIn("defines it as Count", done[0])
        self.assertNotIn("drafts/game/Other", left)
        self.assertIn("drafts/game/UnkTU180", left)

    def test_without_write_nothing_changes(self):
        done, problems, rows, left = self.run_absorb(["drafts/game/UnkTU180/fn_710015dc04.cpp"], {}, False)
        self.assertIn("would remove  0x710015dc04", done[0])
        self.assertIn("0x710015dc04", rows)
        self.assertIn("drafts/game/UnkTU180/fn_710015dc04.cpp", left)

    def test_a_function_the_target_does_not_define_stays(self):
        done, problems, rows, left = self.run_absorb(["drafts/game/UnkTU180/fn_710015e800.cpp",
                                                      "drafts/game/UnkTU180/fn_710015dc04.cpp"],
                                                     {0x710015e800: "COther::Find"}, True)
        self.assertEqual(len(done), 1)                     # the other one still goes
        self.assertEqual(len(problems), 1)
        self.assertIn("does not define 0x710015e800 (looked for fn_710015e800 or COther::Find)", problems[0])
        self.assertIn("0x710015e800", rows)
        self.assertIn("drafts/game/UnkTU180/fn_710015e800.cpp", left)

    def test_a_file_without_a_row_and_a_target_outside_src(self):
        _, problems, _, _ = self.run_absorb(["drafts/game/UnkTU180/missing.cpp"], {}, True)
        self.assertIn("no row in drafts/index/", problems[0])
        done, problems, rows, _ = self.run_absorb(["drafts/game/UnkTU180/fn_710015dc04.cpp"], {}, True,
                                                  into="drafts/game/UnkTU180/fn_710015dc04.cpp")
        self.assertEqual(done, [])
        self.assertIn("not a source file under src/", problems[0])
        self.assertIn("0x710015dc04", rows)

    def test_defines(self):
        text = Absorb.UNIT
        self.assertTrue(drafts.defines(text, "fn_710015dc04"))
        self.assertTrue(drafts.defines(text, "CLookup::Find"))
        self.assertTrue(drafts.defines(text, "game::CLookup::Find"))   # namespaces as a block or a prefix
        self.assertFalse(drafts.defines(text, "COther::Find"))         # another class's function of that name
        self.assertFalse(drafts.defines(text, "Count"))                # declared only
        self.assertEqual(drafts.candidate_names(0x710015dc04, "fn_710015dc04"), ["fn_710015dc04"])
        self.assertEqual(drafts.candidate_names(0x710015ddc0, "CLookup::Find"), ["fn_710015ddc0", "CLookup::Find"])


try:
    import buildcfg
    import fetch_toolchains
    HAVE_COMPILER = fetch_toolchains.clang_path(buildcfg.COMPILER).is_file()
except Exception:  # pragma: no cover
    HAVE_COMPILER = False


class BuildCheck(unittest.TestCase):
    """build-check's text side: the first error, the dependency list, what a branch did to each draft, the
    summary. The compile itself is the last test, skipped without the project compiler."""

    def test_the_first_error_with_the_tree_taken_off_its_path(self):
        root = Path(tempfile.gettempdir()) / "tree"
        err = ("In file included from drafts/game/X/fn_7100000100.cpp:3:\n"
               f"{root.as_posix()}/include/game/UnkX.h:4:7: error: redefinition of 'UnkX'\n"
               "drafts/game/X/fn_7100000100.cpp:9:3: error: use of undeclared identifier 'y'\n2 errors generated.\n")
        self.assertEqual(drafts.first_error(err, [root]), "include/game/UnkX.h:4:7: error: redefinition of 'UnkX'")
        self.assertEqual(drafts.first_error("", [root]), "no output")

    def test_a_windows_path_reads_the_same(self):
        self.assertEqual(drafts.plain_paths(r"C:\w\t\include\a.h:1:2: error: x", [Path("C:/w/t")]),
                         "include/a.h:1:2: error: x")
        self.assertEqual(drafts.plain_paths("fatal error: no input", [Path("/t")]), "fatal error: no input")

    def test_the_dependency_list_keeps_the_tree_s_files(self):
        with tempfile.TemporaryDirectory() as tmp:
            root = Path(tmp)
            outside = Path(tmp).parent / "libcxx" / "include" / "new"
            spaced = str(root / "include" / "with space.h").replace(" ", "\\ ")
            text = (f"draft: drafts/game/X/fn_7100000100.cpp \\\n  {root / 'include' / 'a.h'} \\\n"
                    f"  drafts/game/X/../../../src/game_s2/UnkS.h {outside} \\\n  {spaced}\n")
            got = drafts.parse_deps(text, root)
        key = drafts.path_key
        self.assertEqual(got, {key("drafts/game/X/fn_7100000100.cpp"), key("include/a.h"),
                               key("src/game_s2/UnkS.h"), key("include/with space.h")})

    def test_what_a_branch_did_to_each_draft(self):
        base = {"a": None, "b": "error", "c": "error", "d": None}
        head = {"a": "error: x", "b": None, "c": "error", "d": None, "e": "error: new"}
        self.assertEqual(drafts.compare(base, head),
                         {"breaks": ["a"], "repairs": ["b"], "still": ["c"], "new": ["e"]})

    def test_only_a_draft_that_fails_or_reads_a_changed_file_is_compiled_at_the_base(self):
        deps = {"d/a.cpp": {"d/a.cpp", "include/x.h"}, "d/b.cpp": {"d/b.cpp", "include/y.h"},
                "d/c.cpp": {"d/c.cpp", "include/z.h"}}
        changed, deleted = {"include/x.h"}, {"z.h"}
        self.assertTrue(drafts.needs_base("d/a.cpp", None, deps, changed, deleted))     # reads a changed header
        self.assertFalse(drafts.needs_base("d/b.cpp", None, deps, changed, deleted))    # nothing it reads changed
        self.assertTrue(drafts.needs_base("d/b.cpp", "error", deps, changed, deleted))  # fails here
        self.assertTrue(drafts.needs_base("d/c.cpp", None, deps, changed, deleted))     # a deleted name it reads
        self.assertTrue(drafts.needs_base("d/new.cpp", None, deps, changed, deleted))   # no list for it

    def test_the_changed_paths_come_from_git(self):
        out = {("diff", "--name-status", "--no-renames", "-z", "abc"): "M\0include/X.h\0D\0src/game_s2/Old.h\0",
               ("ls-files", "--others", "--exclude-standard", "-z"): "include/New.h\0"}
        saved = drafts.git
        drafts.git = lambda *a: out[a]
        try:
            changed, deleted = drafts.changed_since("abc")
        finally:
            drafts.git = saved
        key = drafts.path_key
        self.assertEqual(changed, {key("include/X.h"), key("src/game_s2/Old.h"), key("include/New.h")})
        self.assertEqual(deleted, {key("Old.h")})

    def test_the_summary_leads_with_what_the_branch_breaks(self):
        head = {"d/a.cpp": "d/a.cpp:1:1: error: `x` gone", "d/b.cpp": None}
        result = {"head": head, "base": {"d/a.cpp": None, "d/b.cpp": "error"}, "base_commit": "0123456789abcdef",
                  "changes": drafts.compare({"d/a.cpp": None, "d/b.cpp": "error"}, head)}
        md = drafts.summary_markdown(result)
        self.assertIn("**This pull request breaks 1 draft**", md)
        self.assertIn("It repairs 1;", md)
        self.assertIn("- `d/a.cpp`: `d/a.cpp:1:1: error: 'x' gone`", md)   # no backtick inside a code span
        plain = drafts.summary_markdown({"head": head})
        self.assertIn("1 of 2 drafts build; **1 do not**", plain)

    @unittest.skipUnless(HAVE_COMPILER, "needs the project compiler")
    def test_a_draft_that_a_header_change_breaks(self):
        with tempfile.TemporaryDirectory() as tmp:
            root = Path(tmp)
            (root / "include").mkdir()
            (root / "drafts" / "game" / "X").mkdir(parents=True)
            header = root / "include" / "UnkBuildCheck.h"
            header.write_text("#pragma once\nstruct UnkBuildCheck { int a; };\n", encoding="utf-8")
            (root / "drafts" / "game" / "X" / "fn_7100000100.cpp").write_text(
                '#include "UnkBuildCheck.h"\nint fn_7100000100(UnkBuildCheck* p) { return p->a; }\n', encoding="utf-8")
            files = drafts.draft_sources(root)
            self.assertEqual(files, ["drafts/game/X/fn_7100000100.cpp"])
            deps: dict = {}
            self.assertEqual(drafts.build_errors(root, files, 1, deps), {files[0]: None})
            self.assertIn(drafts.path_key("include/UnkBuildCheck.h"), deps[files[0]])
            header.write_text("#pragma once\nstruct UnkBuildCheck { int b; };\n", encoding="utf-8")
            error = drafts.build_errors(root, files, 1)[files[0]]
        self.assertEqual(error, "drafts/game/X/fn_7100000100.cpp:2:49: error: no member named 'a' in 'UnkBuildCheck'")


if __name__ == "__main__":
    unittest.main()
