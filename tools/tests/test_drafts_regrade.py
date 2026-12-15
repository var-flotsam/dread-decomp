"""tools/drafts_regrade.py: which held byte matches of drafts/ would land now, with trymatch and drafts.py promote
replaced by canned answers (no game data, nothing compiled)."""

import contextlib
import io
import json
import subprocess
import sys
import tempfile
import unittest
from pathlib import Path
from unittest import mock

from tools.tests import _path  # noqa: F401
import drafts_regrade
import nearcopy

A, B, C = "0x7100000100", "0x7100000200", "0x7100000300"


def row(address, difference="match", note="", size=12):
    return {"address": address, "size": str(size), "file": f"drafts/game/fn_{address[2:]}.cpp",
            "difference": difference, "similarity": "100.0", "differing_instructions": "0", "from": "t", "note": note}


def judged(*lines, code=1):
    return nearcopy.parse_trymatch("\n".join(lines) + "\n", code)


class BytesVerdict(unittest.TestCase):
    def test_every_function_of_the_file_has_to_pass(self):
        j = judged(f" MATCH  {A}  fn_a  orig 12 B, ours 12 B, 0 differing insns",
                   f" MATCH  {B}  fn_b  orig 12 B, ours 12 B, 0 differing insns",
                   f"  UNCHECKED  {B}  fn_b  unresolved 1 > ceiling 0: guard")
        self.assertEqual(drafts_regrade.bytes_verdict(row(A), j)[:2],
                         (False, f"UNCHECKED  {B}  fn_b  unresolved 1 > ceiling 0: guard (and {B} of its file)"))
        ok, why, _ = drafts_regrade.bytes_verdict(row(B), j)
        self.assertEqual((ok, why), (False, f"UNCHECKED  {B}  fn_b  unresolved 1 > ceiling 0: guard"))

    def test_another_function_failing_is_named(self):
        j = judged(f" MATCH  {A}  fn_a  orig 12 B", f" 50.0%  {B}  fn_b  orig 12 B", "  KIND   other")
        ok, why, _ = drafts_regrade.bytes_verdict(row(A), j)
        self.assertFalse(ok)
        self.assertTrue(why.startswith(f"50.0%  {B}"))
        self.assertTrue(why.endswith(f"(and {B} of its file)"))

    def test_pass_build_failure_and_absence(self):
        self.assertEqual(drafts_regrade.bytes_verdict(row(A), judged(f" MATCH  {A}  fn_a  orig 12 B", code=0)),
                         (True, "", []))
        self.assertIn("does not build", drafts_regrade.bytes_verdict(row(A), judged("x.cpp: error: no", code=2))[1])
        self.assertIn("does not define", drafts_regrade.bytes_verdict(row(A), judged(f" MATCH  {B}  fn_b", code=0))[1])


class Promote(unittest.TestCase):
    def run_promote(self, stdout, code=0):
        out = subprocess.CompletedProcess([], code, stdout=stdout, stderr="")
        with mock.patch.object(drafts_regrade.subprocess, "run", lambda *a, **k: out):
            return drafts_regrade.promote("0.0.0", ["drafts/a.cpp"])

    def test_reads_the_dry_run(self):
        got = self.run_promote(f"would move  {A}  src/game/a.cpp\n"
                               f"held   {B}  drafts/b.cpp\n       1 declaration problem: x\n"
                               f"not yet  {C}  drafts/c.cpp\n       fn_c: registers\n"
                               "drafts: 1 can move to src/, 1 held, 1 not ready\n")
        self.assertEqual(got, {0x7100000100: ("would move", ""), 0x7100000200: ("held", "1 declaration problem: x"),
                               0x7100000300: ("not yet", "fn_c: registers")})

    def test_a_failed_run_says_so_and_nothing_runs_for_no_file(self):
        self.assertEqual(self.run_promote("Traceback\nSystemExit: drafts: bad\n", code=1),
                         {0: ("failed", "SystemExit: drafts: bad")})
        self.assertEqual(drafts_regrade.promote("0.0.0", []), {})


class Main(unittest.TestCase):
    def run_main(self, rows, trymatch, promote, *argv):
        out = io.StringIO()
        with tempfile.TemporaryDirectory() as tmp:
            report = Path(tmp) / "r.json"
            with mock.patch.object(drafts_regrade.drafts, "read_index", lambda: rows), \
                    mock.patch.object(drafts_regrade, "trymatch", trymatch), \
                    mock.patch.object(drafts_regrade, "promote", promote), \
                    mock.patch.object(sys, "argv", ["drafts_regrade.py", "--version", "0.0.0", "--json", str(report),
                                                    *argv]), \
                    contextlib.redirect_stdout(out):
                self.assertEqual(drafts_regrade.main(), 0)
            return out.getvalue(), json.loads(report.read_text(encoding="utf-8"))

    def test_lists_what_lands_and_why_the_rest_is_held(self):
        rows = [row(A, note="matches; held: a header first"), row(B), row(C, "registers")]
        verdicts = {A: f" MATCH  {A}  fn_a  orig 12 B", B: f" MATCH  {B}  fn_b  orig 12 B"}
        seen = {}

        def promote(version, files):
            seen["files"] = files
            return {0x7100000100: ("would move", ""), 0x7100000200: ("held", "1 declaration problem: y")}
        text, report = self.run_main(rows, lambda v, rel: judged(verdicts[next(r["address"] for r in rows
                                                                              if r["file"] == rel)], code=0), promote)
        self.assertEqual(seen["files"], [row(A)["file"], row(B)["file"]])   # the registers draft is not judged
        self.assertEqual([(e["address"], e["verdict"], e["judge"]) for e in report],
                         [(A, "lands", ""), (B, "held", "promote")])
        self.assertIn("its row said it was held: a header first", text)
        self.assertIn("held: 1 declaration problem: y", text)
        self.assertIn("2 held byte matches; 1 would land now (12 B), 1 held (0 by trymatch, 1 by promote); "
                      "nothing was promoted", text)
        self.assertIn(f"promote {row(A)['file']} --write", text)

    def test_a_held_draft_trymatch_refuses_never_reaches_promote(self):
        rows = [row(A)]
        text, report = self.run_main(rows, lambda v, rel: judged(f" MATCH  {A}  fn_a",
                                                                f"  RELOC  {A}  wrong target"),
                                     lambda version, files: self.fail("promote ran"))
        self.assertEqual((report[0]["verdict"], report[0]["judge"], report[0]["why"]),
                         ("held", "trymatch", f"RELOC  {A}  wrong target"))
        self.assertNotIn("next:", text)

    def test_all_judges_the_drafts_that_match_now(self):
        rows = [row(A), row(B, "registers"), row(C, "operations")]
        grades = {0x7100000200: {"difference": "match"}, 0x7100000300: {"difference": "operations"}}
        with mock.patch.object(drafts_regrade.drafts, "init", lambda version: None), \
                mock.patch.object(drafts_regrade.drafts, "grade", lambda p, a: grades[a]), \
                mock.patch.object(drafts_regrade.Path, "is_file", lambda self: True):
            text, report = self.run_main(rows, lambda v, rel: judged(f" MATCH  {rel[-14:-4].join(['0x', ''])}  f",
                                                                     code=0),
                                         lambda version, files: {int(r["address"], 16): ("would move", "")
                                                                 for r in rows}, "--all")
        self.assertEqual([(e["address"], e["graded"], e["verdict"]) for e in report],
                         [(A, "match", "lands"), (B, "newly", "lands")])
        self.assertIn(f"newly lands  {B}", text)

    def test_the_summary_lists_what_would_land(self):
        rows = [row(A, note="matches; held: a | header first"), row(B)]
        verdicts = {A: f" MATCH  {A}  fn_a  orig 12 B", B: f"  RELOC  {B}  wrong target"}
        with tempfile.TemporaryDirectory() as tmp:
            md = Path(tmp) / "summary.md"
            md.write_text("before\n", encoding="utf-8")
            self.run_main(rows, lambda v, rel: judged(verdicts[next(r["address"] for r in rows if r["file"] == rel)],
                                                      code=0),
                          lambda version, files: {0x7100000100: ("would move", "")}, "--summary", str(md))
            text = md.read_text(encoding="utf-8")
        self.assertTrue(text.startswith("before\n## Drafts that would land now"))   # appended
        self.assertIn("**1 would land** (12 B), 1 held (1 by trymatch, 0 by promote)", text)
        self.assertIn(f"| {A} | 12 B | `{row(A)['file']}` | match | a / header first |", text)
        self.assertNotIn(B, text.split("To land them")[0].split("| address")[1])
        self.assertIn(f"python tools/drafts.py --version 0.0.0 promote {row(A)['file']} --write", text)

    def test_a_summary_with_nothing_to_land_has_no_command(self):
        text = drafts_regrade.summary([], "2.1.0", True, 0, 0)
        self.assertIn("**0 would land**", text)
        self.assertNotIn("To land them", text)
        self.assertNotIn("--write", text)


if __name__ == "__main__":
    unittest.main()
