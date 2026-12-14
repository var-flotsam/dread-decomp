"""tools/match_batch.py: a second harvest of a first-draft run (R2-10 of the second review). The run's ledger
(written.jsonl) answers "did a harvest of this run write this?", so a match appended to a unit's file is not judged
again (judged again it would no longer build: the file defines it already, and the candidate builds only beside
the file's own helper). Made-up sources, a stand-in compiler that refuses a second definition and a candidate that
builds only beside the unit's file, a stand-in drafts module: no compiler, no game data."""
import csv
import io
import json
import re
import sys
import tempfile
import unittest
from pathlib import Path
from types import SimpleNamespace
from unittest import mock

from tools.tests import _path  # noqa: F401
import match_batch as mb
import name_batch as nb
from dread import runlock

UNIT = "src/game/CUnit.cpp"
OWN = "src/game/fn_7100000100.cpp"
UNIT_TEXT = """\
#include "types.h"

static int helper_x(int v) {
    return v + 1;
}

int fn_7100000200(int v) {
    return helper_x(v);
}
"""
# builds only beside the unit's file: it calls the file's own helper
CAND = """\
int fn_7100000100(int v) {
    return helper_x(v) * 2;
}"""
# compiles alone and does not match (the stand-in grades a /*draft*/ text as a register difference)
DRAFT_CAND = """\
int fn_7100000100(int v) {
    /*draft*/ return v * 2;
}"""
DEF = re.compile(r"^[A-Za-z_][\w\s\*]*?\b(fn_[0-9a-f]+)\s*\([^;{]*\)\s*\{", re.M)


def stand_in_compile(text, path, where, keep=False, model=False):
    """The project's compiler, as far as these tests need it: a second definition and an undeclared helper do
    not build; every fn_ defined is graded, a match unless its body has /*draft*/."""
    names = DEF.findall(text)
    for n in names:
        if names.count(n) > 1:
            return f"error: redefinition of '{n}'"
    if "helper_x(" in text and "static int helper_x(" not in text:
        return "error: use of undeclared identifier 'helper_x'"
    out = []
    for m in DEF.finditer(text):
        body = text[m.end():text.find("\n}", m.end())]
        draft = "/*draft*/" in body
        out.append({"address": int(m.group(1)[3:], 16), "name": m.group(1),
                    "difference": "registers" if draft else "match", "similarity": 90 if draft else 100,
                    "differing": 2 if draft else 0, "digest": mb.sha(body)})
    return out


class FakeDrafts:
    """tools/drafts.py's surface the harvest uses: an index in memory, files under ROOT/drafts/game/."""

    def __init__(self, root: Path):
        self.root = root
        self.rows = []
        self._state = {}

    def init(self, version):
        pass

    def read_index(self):
        return list(self.rows)

    def unit_folder(self, address):
        return "game"

    def rehome(self, text, old, new):
        return text

    def add(self, src, address, tag, note="", replace=False, **kw):
        rel = f"drafts/game/fn_{address:x}.cpp"
        dst = self.root / rel
        if dst.exists() and not replace:
            raise SystemExit(f"{rel} exists")
        dst.parent.mkdir(parents=True, exist_ok=True)
        dst.write_text(Path(src).read_text(encoding="utf-8"), encoding="utf-8")
        row = {"address": f"0x{address:x}", "file": rel}
        self.rows = [r for r in self.rows if r["address"] != row["address"]] + [row]
        return row


class Harvest(unittest.TestCase):
    def setUp(self):
        self.tmp = Path(tempfile.mkdtemp())
        self.root = self.tmp / "repo"
        (self.root / "src" / "game").mkdir(parents=True)
        (self.root / UNIT).write_text(UNIT_TEXT, encoding="utf-8")
        self.state = self.tmp / "state"
        self.run = "fd-ledger"
        self.drafts = FakeDrafts(self.root)
        self.code = CAND
        self.out = io.StringIO()
        self.patches = [
            mock.patch.object(mb, "ROOT", self.root),
            mock.patch.object(nb, "STATE", self.state),
            mock.patch.dict(sys.modules, {"drafts": self.drafts}),
            mock.patch.object(mb, "compile_text", side_effect=stand_in_compile),
            mock.patch.object(mb, "compile_source", side_effect=lambda src, rel, obj, keep=False:
                              stand_in_compile(Path(src).read_text(encoding="utf-8"), rel, obj)),
            mock.patch.object(mb, "screen_first", side_effect=lambda m, code, known, taken=(): (code, "", "")),
            mock.patch.object(mb, "tree_types", return_value=set()),
            mock.patch.object(mb, "tree_names", return_value=({"_": {}}, None)),
            mock.patch.object(mb, "candidates_of",
                              side_effect=lambda r: ([{"code": self.code, "change": "first"}], "ok")),
            mock.patch.object(nb, "run_cost", return_value=0.0),
            mock.patch.object(mb, "truncation", return_value={"requests": 1, "cut_off": 0, "cut_off_output_tokens": 0,
                                                               "output_tokens": 0, "cut_off_output_share": 0.0}),
            mock.patch("sys.stdout", self.out),
        ]
        for p in self.patches:
            p.start()
        self.d = nb.run_dir(self.run)
        self.d.mkdir(parents=True)
        self.m = {"custom_id": "fd-0", "pool": "first-draft", "address": "0x7100000100", "name": "fn_7100000100",
                  "size": 16, "path": UNIT, "own": OWN, "existing": True, "includes": ['#include "types.h"']}
        req = {"custom_id": "fd-0", "params": {"messages": [{"content": [{"text": "known"}, {"text": "ask"}]}]}}
        (self.d / "requests.jsonl").write_text(json.dumps(req) + "\n", encoding="utf-8")
        self.info = {"kind": mb.KIND["first-draft"], "items": [self.m], "band": ""}

    def tearDown(self):
        for p in reversed(self.patches):
            p.stop()
        import shutil
        shutil.rmtree(self.tmp, ignore_errors=True)

    def harvest(self):
        args = SimpleNamespace(run=self.run, version="2.1.0", jobs=1, dry_run=False)
        return mb.harvest_first(args, self.d, self.info, {"fd-0": {}})

    def table(self):
        with (self.d / "first_draft.csv").open(newline="", encoding="utf-8") as fh:
            return list(csv.DictReader(fh))

    def summary(self):
        return json.loads((self.d / "harvest.json").read_text(encoding="utf-8"))

    def definitions(self, rel=UNIT):
        p = self.root / rel
        return DEF.findall(p.read_text(encoding="utf-8")).count("fn_7100000100") if p.is_file() else 0

    def ledger(self):
        return nb.read_jsonl(self.d / mb.WRITTEN)

    # 1. a match appended to the unit's file, harvested again
    def test_rerun_after_appended_match(self):
        self.assertEqual(self.harvest(), 0)
        self.assertEqual(self.definitions(), 1)
        self.assertEqual((self.table()[0]["kept"], self.table()[0]["file"]), ("match", UNIT))
        self.assertEqual(self.summary()["matched"], 1)
        self.assertEqual([ln["event"] for ln in self.ledger()], ["begin", "end"])
        self.assertEqual(self.harvest(), 0)
        self.assertEqual(self.definitions(), 1)
        self.assertFalse((self.root / OWN).exists())
        self.assertEqual((self.table()[0]["kept"], self.table()[0]["file"]), ("match", UNIT))
        self.assertEqual((self.summary()["matched"], self.summary()["from_ledger"]), (1, 1))
        self.assertEqual(self.drafts.rows, [])
        self.assertEqual(len(self.ledger()), 2)   # nothing written the second time

    # 2. a harvest stopped between the write and its closing line; and one stopped before the write
    def test_rerun_after_a_stop_between_the_two_lines(self):
        real_end = mb.WriteLedger.end

        def crash(self_, key, ok, path="", settled="write"):
            raise KeyboardInterrupt
        with mock.patch.object(mb.WriteLedger, "end", crash):
            with self.assertRaises(KeyboardInterrupt):
                self.harvest()
        self.assertEqual(self.definitions(), 1)
        self.assertEqual([ln["event"] for ln in self.ledger()], ["begin"])
        self.assertFalse((self.d / mb.HARVEST_LOCK).exists())   # released on the way out
        with mock.patch.object(mb.WriteLedger, "end", real_end):
            self.assertEqual(self.harvest(), 0)
        self.assertEqual(self.definitions(), 1)
        self.assertEqual(self.table()[0]["kept"], "match")
        self.assertEqual(self.summary()["matched"], 1)
        end = self.ledger()[-1]
        self.assertEqual((end["event"], end["ok"], end["settled"]), ("end", True, "file"))

    def test_rerun_after_a_stop_before_the_write(self):
        with mock.patch.object(mb, "write_atomic", side_effect=KeyboardInterrupt):
            with self.assertRaises(KeyboardInterrupt):
                self.harvest()
        self.assertEqual(self.definitions(), 0)
        self.assertEqual(self.harvest(), 0)   # the begin is settled as not written; judged and written now
        self.assertEqual(self.definitions(), 1)
        self.assertEqual(self.table()[0]["kept"], "match")
        self.assertEqual(self.summary()["matched"], 1)
        events = [(ln["event"], ln.get("ok"), ln.get("settled")) for ln in self.ledger()]
        self.assertEqual(events, [("begin", None, None), ("end", False, "file"), ("begin", None, None),
                                  ("end", True, "write")])

    # 3. a definition in the tree that no ledger line explains
    def test_match_written_before_the_ledger_is_counted(self):
        """The run's own candidate where a harvest writes one (the plan's point 4): a harvest before the ledger
        wrote it. Counted, not written again, and given a ledger line."""
        (self.root / UNIT).write_text(UNIT_TEXT + "\n" + CAND + "\n", encoding="utf-8")
        before = (self.root / UNIT).read_text(encoding="utf-8")
        self.assertEqual(self.harvest(), 0)
        self.assertEqual((self.root / UNIT).read_text(encoding="utf-8"), before)
        self.assertEqual(self.definitions(), 1)
        self.assertEqual((self.table()[0]["kept"], self.table()[0]["file"]), ("match", UNIT))
        self.assertEqual((self.summary()["matched"], self.summary()["stopped"]), (1, 0))
        self.assertEqual([(ln["event"], ln.get("settled")) for ln in self.ledger()],
                         [("begin", None), ("end", "before the ledger")])
        self.assertEqual(self.harvest(), 0)       # then from the ledger
        self.assertEqual((self.summary()["matched"], self.summary()["from_ledger"]), (1, 1))
        self.assertEqual(len(self.ledger()), 2)

    def test_definition_no_ledger_explains_stops_the_function(self):
        other = "int fn_7100000100(int v) {\n    return v - 1;\n}\n"   # not one of the run's candidates
        (self.root / UNIT).write_text(UNIT_TEXT + "\n" + other, encoding="utf-8")
        before = (self.root / UNIT).read_text(encoding="utf-8")
        self.assertEqual(self.harvest(), 0)
        self.assertEqual((self.root / UNIT).read_text(encoding="utf-8"), before)
        self.assertEqual(self.definitions(), 1)
        t = self.table()[0]
        self.assertEqual(t["kept"], "nothing")
        self.assertIn("stopped", t["file"])
        self.assertEqual((self.summary()["matched"], self.summary()["stopped"]), (0, 1))
        self.assertEqual(self.drafts.rows, [])
        self.assertFalse((self.d / mb.WRITTEN).exists())

    def test_definition_elsewhere_in_src_stops_the_function(self):
        (self.root / "src" / "other").mkdir()
        (self.root / "src" / "other" / "x.cpp").write_text("int fn_7100000100(int v) {\n    return v;\n}\n",
                                                           encoding="utf-8")
        self.assertEqual(self.harvest(), 0)
        self.assertEqual(self.definitions(), 0)
        self.assertEqual(self.table()[0]["kept"], "nothing")
        self.assertIn("src/other/x.cpp", self.table()[0]["file"])

    # 4. a draft, harvested again
    def test_rerun_after_a_draft(self):
        self.code = DRAFT_CAND
        self.assertEqual(self.harvest(), 0)
        self.assertEqual(self.table()[0]["kept"], "draft")
        self.assertEqual(len(self.drafts.rows), 1)
        self.assertEqual(self.definitions(), 0)
        self.assertEqual(self.harvest(), 0)
        t = self.table()[0]
        self.assertEqual((t["kept"], t["file"]), ("draft", "drafts/game/fn_7100000100.cpp"))
        self.assertEqual(len(self.drafts.rows), 1)
        self.assertEqual((self.summary()["matched"], self.summary()["drafts"]), (0, 1))
        self.assertEqual(self.definitions(), 0)
        self.assertEqual(len(self.ledger()), 2)

    # 5. two harvests of one run at once
    def test_second_harvest_refused_while_one_runs(self):
        lock = runlock.RunLock(self.d, "another harvest", wait=0, worktree=self.root, name=mb.HARVEST_LOCK,
                               export=False, say=lambda s: None)
        lock.acquire()
        try:
            self.assertEqual(self.harvest(), runlock.EXIT_BUSY)
            self.assertIn("another harvest", self.out.getvalue())
            self.assertEqual(self.definitions(), 0)
            self.assertFalse((self.d / "harvest.json").exists())
        finally:
            lock.release()
        self.assertEqual(self.harvest(), 0)
        self.assertEqual(self.definitions(), 1)
        self.assertEqual(self.summary()["matched"], 1)

    # before the ledger: what the reviewer saw (judged again, the appended match no longer builds anywhere)
    def test_judging_again_is_what_fails(self):
        self.assertEqual(self.harvest(), 0)
        row = mb.judge_first(self.run, self.m, 0, {"code": CAND, "change": ""}, "", {}, None)
        self.assertEqual(row["kept"], "no")
        self.assertTrue(row["why"].startswith("does not build"))

    def test_atomic_write_leaves_no_temporary(self):
        mb.write_atomic(self.root / "src" / "game" / "n.cpp", "x\n")
        self.assertEqual(sorted(p.name for p in (self.root / "src" / "game").iterdir()),
                         ["CUnit.cpp", "n.cpp"])

    # review of #1177: a torn last line, a leftover temporary file, a unit file changed during the write
    def test_torn_last_line_is_ignored_and_reported(self):
        self.assertEqual(self.harvest(), 0)
        text = (self.d / mb.WRITTEN).read_text(encoding="utf-8")
        cut = text[:text.rindex("\n", 0, len(text) - 1) + 1] + text.splitlines()[-1][:20]   # the end line torn
        (self.d / mb.WRITTEN).write_text(cut, encoding="utf-8")
        self.assertEqual(self.harvest(), 0)
        self.assertIn("cut short", self.out.getvalue())
        self.assertEqual(self.definitions(), 1)
        self.assertEqual((self.summary()["matched"], self.summary()["from_ledger"]), (1, 1))
        events = [(ln["event"], ln.get("settled")) for ln in self.ledger()]   # every line parses again
        self.assertEqual(events, [("begin", None), ("end", "file")])
        self.assertTrue((self.d / (mb.WRITTEN + ".torn")).is_file())
        a_middle_line = "\n".join(text.splitlines()[:1] + ["{not json"] + text.splitlines()[1:]) + "\n"
        (self.d / mb.WRITTEN).write_text(a_middle_line, encoding="utf-8")
        with self.assertRaises(ValueError):
            mb.WriteLedger(self.d / mb.WRITTEN)

    def test_leftover_temporary_is_removed(self):
        tmp = self.root / "src" / "game" / ".CUnit.cpp.4242.harvest.tmp"
        tmp.write_text("half a file", encoding="utf-8")
        unrelated = self.root / "src" / "game" / ".CUnit.cpp.swp"
        unrelated.write_text("x", encoding="utf-8")
        self.assertEqual(self.harvest(), 0)
        self.assertFalse(tmp.exists())
        self.assertTrue(unrelated.exists())
        self.assertIn("removed .CUnit.cpp.4242.harvest.tmp", self.out.getvalue())

    def test_leftover_of_the_ledgers_own_rewrite_is_removed(self):
        """A harvest stopped while rewriting a torn ledger leaves write_atomic's temporary beside written.jsonl."""
        self.assertEqual(self.harvest(), 0)
        tmp = self.d / f".{mb.WRITTEN}.4242.harvest.tmp"
        tmp.write_text("half a ledger", encoding="utf-8")
        self.assertEqual(self.harvest(), 0)
        self.assertFalse(tmp.exists())
        self.assertIn(f"removed .{mb.WRITTEN}.4242.harvest.tmp", self.out.getvalue())

    def test_unit_file_changed_during_the_write_is_read_again(self):
        calls = []

        def edit_once(text, path, where, keep=False, model=False):
            if not calls:
                (self.root / UNIT).write_text(UNIT_TEXT + "// edited meanwhile\n", encoding="utf-8")
            calls.append(path)
            return stand_in_compile(text, path, where, keep)
        with mock.patch.object(mb, "compile_text", side_effect=edit_once):
            where = mb.write_first_match(self.run, self.m, {"path": UNIT, "code": CAND})
        self.assertEqual(where, UNIT)
        now = (self.root / UNIT).read_text(encoding="utf-8")
        self.assertIn("// edited meanwhile", now)
        self.assertEqual(self.definitions(), 1)
        self.assertEqual(len(calls), 2)
        self.assertIn("changed while", self.out.getvalue())


if __name__ == "__main__":
    unittest.main()
