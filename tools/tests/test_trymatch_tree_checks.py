"""tools/trymatch.py runs check.py's tree-wide checks of matching functions on one object (issue #1255), through
check.py's own code (check.object_checks: tree_verdicts and judge_entry, the functions run() judges every function
with) and the index the last check.py run wrote: wrong calls to template instances, wrong destructors registered at
exit, the agreement of guards and function-local statics across the tree, and the UNCHECKED ceiling. A function
that fails one of them is not graded a match by trymatch.py or tools/batch/lean/try.py.

No game data: the exit-registration cases reuse tools/tests/test_exit_registrations.py's hand-assembled function
and made-up original; the rest are diff entries written here.
"""

import contextlib
import io
import subprocess
import tempfile
import unittest
from collections import Counter
from pathlib import Path
from unittest import mock

from tools.tests import _path  # noqa: F401

try:
    import asmdiff
    import check
    import trymatch
    from dread import inline_statics
    from tools.tests import test_exit_registrations as xr
    from tools.tests.test_trymatch_checks import load_try
except ImportError:  # pyelftools or capstone missing
    asmdiff = None

FN, OTHER, DEF, ELSEWHERE = 0x7100001000, 0x7100002000, 0x7100003000, 0x7100004000
AT, AT2 = 0x7101500000, 0x7101500100
INST = "_ZN3FooIiE3barEv"            # Foo<int>::bar(): a template instance, defined in another source
INST_NAME = "Foo<int>::bar"
VAR = "_ZZ6HelpervE1s"              # Helper()::s, an inline function's static


def entry(symbol, address, calls=(), statics=(), unresolved=None, matching=True):
    """A diff entry (check.diff_entries) of a matching function with the given unresolved instance calls
    ([offset, symbol, use, addend, the original's target, name]) and inline statics ([symbol, use, address, name]),
    each counted unresolved."""
    unresolved = unresolved if unresolved is not None else \
        [[c[2], c[5]] for c in calls] + [[s[1], s[3]] for s in statics]
    return {"symbol": symbol, "name": symbol, "full": symbol, "address": address, "tag": None, "tag_refs": [],
            "matching": matching, "score": 1.0, "checked": {}, "unchecked": {"unresolved": len(unresolved)}
            if unresolved else {}, "unresolved": unresolved, "statics": [list(s) for s in statics], "owned": [],
            "split": [], "calls": [list(c) for c in calls], "registrations": [], "dtors": [], "mismatches": [],
            "reloc_lines": [], "notes": [], "sections": [], "atexit": False}


def region(address, size=1):
    return "bss" if AT <= address < AT + 0x1000 else "text"


@unittest.skipIf(asmdiff is None, "pyelftools or capstone not installed")
class ObjectChecks(unittest.TestCase):
    """check.object_checks on synthetic entries and an index made by check.tag_index_rows."""

    def setUp(self):
        self.tmp = tempfile.TemporaryDirectory()
        self.addCleanup(self.tmp.cleanup)
        self.root = Path(self.tmp.name).resolve()
        (self.root / "src").mkdir()
        p = mock.patch.object(check, "ROOT", self.root)
        p.start()
        self.addCleanup(p.stop)
        self.src = self.root / "src" / "a.cpp"
        self.src.write_text("// made up\n")

    def index(self, *others, complete=True):
        """The index a check.py run writes of the other sources' entries ([(file name, entry)])."""
        entries = []
        for name, e in others:
            (self.root / "src" / name).write_text("// made up\n")
            entries.append((self.root / "src" / name, e))
        return {"complete": complete, "rows": check.tag_index_rows(entries)}

    def checks(self, mine, index, ceiling=None, recorded=None):
        return check.object_checks(self.src, mine, index, [], region, recorded=recorded or {},
                                   ceiling=ceiling or {}, named=lambda: set())

    # --- template-instance calls ---

    def test_a_call_to_an_instance_defined_at_another_address_is_wrong(self):
        mine = [entry("fn_7100001000", FN, calls=[[0, INST, "call", 0, ELSEWHERE, INST_NAME]])]
        out = self.checks(mine, self.index(("b.cpp", entry(INST, DEF))))
        (m,), = out.wrong.values()
        self.assertEqual((m.kind, m.expected, m.actual), ("instance", DEF, ELSEWHERE))
        self.assertTrue(out.compared)

    def test_a_call_to_its_instances_matched_definition_is_checked(self):
        mine = [entry("fn_7100001000", FN, calls=[[0, INST, "call", 0, DEF, INST_NAME]])]
        out = self.checks(mine, self.index(("b.cpp", entry(INST, DEF))))
        self.assertEqual((out.wrong, out.unchecked), ({}, {}))   # checked, so nothing is left above a ceiling of 0

    def test_an_instance_the_tree_does_not_match_stays_unchecked_under_the_ceiling(self):
        mine = [entry("fn_7100001000", FN, calls=[[0, INST, "call", 0, DEF, INST_NAME]])]
        index = self.index(("b.cpp", entry(INST, DEF, matching=False)))
        out = self.checks(mine, index)
        self.assertEqual(out.wrong, {})
        (line,), = out.unchecked.values()
        self.assertEqual(line, "UNCHECKED  0x7100001000  fn_7100001000  unresolved 1 > ceiling 0: call Foo<int>::bar")
        self.assertEqual(self.checks(mine, index, ceiling={("0x7100001000", "unresolved"): 1}).unchecked, {})

    def test_the_sources_own_rows_in_the_index_are_replaced(self):
        # the last run saw a.cpp define the instance at ELSEWHERE; a.cpp now defines it at DEF
        mine = [entry("fn_7100001000", FN, calls=[[0, INST, "call", 0, DEF, INST_NAME]]), entry(INST, DEF)]
        index = {"complete": True, "rows": check.tag_index_rows([(self.src, entry(INST, ELSEWHERE))])}
        self.assertEqual(self.checks(mine, index).wrong, {})

    # --- destructors registered at exit (the hand-assembled registration of test_exit_registrations) ---

    def registration(self, dtor_target):
        code, relocs = xr.registration()
        original = xr.Original(code, dtor_target=dtor_target)
        reg = xr.ExitRegistrations()
        mine = reg.entries([asmdiff.ObjFunction(xr.FN, xr.ours(code, relocs), relocs)], original, "caller")
        definer = reg.entries([asmdiff.ObjFunction(xr.D, xr.struct.pack("<I", xr.RET), {})], original, "dtor")
        return mine, definer, original

    def test_a_wrong_destructor_is_a_reloc_line_and_a_right_one_verifies_its_statics(self):
        mine, definer, original = self.registration(xr.ELSEWHERE)
        index = self.index(*[("dtor.cpp", e) for e in definer])
        out = check.object_checks(self.src, mine, index, [], original.region, recorded={}, ceiling={},
                                  named=lambda: set())
        (m,), = out.wrong.values()
        self.assertEqual((m.kind, m.expected, m.actual), ("destructor", xr.DEF, xr.ELSEWHERE))
        mine, definer, original = self.registration(xr.DEF)
        out = check.object_checks(self.src, mine, index, [], original.region, recorded={}, ceiling={},
                                  named=lambda: set())
        # the destructor verifies, so the static and its guard count as registered: nothing unchecked is left
        self.assertEqual((out.wrong, out.unchecked, out.statics), ({}, {}, {}))
        # without the destructor's definition in the tree, all three stay unchecked, above a ceiling of 0
        out = check.object_checks(self.src, mine, {"complete": True, "rows": []}, [], original.region, recorded={},
                                  ceiling={}, named=lambda: set())
        (line,), = out.unchecked.values()
        self.assertIn("unresolved 3 > ceiling 0", line)

    # --- the statics' agreement ---

    def test_a_static_named_at_another_address_elsewhere_fails(self):
        mine = [entry("fn_7100001000", FN, statics=[[VAR, "address", AT, "Helper()::s"]])]
        index = self.index(("b.cpp", entry("fn_7100002000", OTHER, statics=[[VAR, "address", AT2, "Helper()::s"]])))
        out = self.checks(mine, index)
        (line,), = out.statics.values()
        self.assertTrue(line.startswith("Helper()::s  disagrees: "), line)
        self.assertIn("0x7101500000 in 0x7100001000; 0x7101500100 in 0x7100002000", line)

    def test_a_static_the_tree_agrees_on_verifies_and_a_new_one_is_noted(self):
        mine = [entry("fn_7100001000", FN, statics=[[VAR, "address", AT, "Helper()::s"]])]
        index = self.index(("b.cpp", entry("fn_7100002000", OTHER, statics=[[VAR, "address", AT, "Helper()::s"]])))
        out = self.checks(mine, index)
        self.assertEqual((out.statics, out.unchecked), ({}, {}))
        self.assertEqual(out.new, {0: ["Helper()::s  0x7101500000"]})   # --update records it
        out = self.checks(mine, index, recorded={VAR: AT})
        self.assertEqual(out.new, {})
        out = self.checks(mine, index, recorded={VAR: AT2})   # a row it contradicts fails, as in check.py
        self.assertIn("disagrees", out.statics[0][0])

    def test_a_conflict_of_another_sources_static_is_not_this_objects(self):
        mine = [entry("fn_7100001000", FN)]
        index = self.index(("b.cpp", entry("fn_7100002000", OTHER, statics=[[VAR, "address", AT, "Helper()::s"]])),
                           ("c.cpp", entry("fn_7100003000", DEF, statics=[[VAR, "address", AT2, "Helper()::s"]])))
        self.assertEqual(self.checks(mine, index).statics, {})

    # --- the index ---

    def test_an_index_without_the_rows_tree_verdicts_reads_is_said_so(self):
        mine = [entry("fn_7100001000", FN, calls=[[0, INST, "call", 0, ELSEWHERE, INST_NAME]])]
        index = self.index(("b.cpp", entry(INST, DEF)))
        index["rows"] = [row[:5] for row in index["rows"]]   # written before INDEX_CHECKS
        out = self.checks(mine, index)
        self.assertFalse(out.compared)
        self.assertEqual(out.wrong, {})   # the definition elsewhere is not known: the call stays unchecked
        self.assertFalse(self.checks(mine, None).compared)

    def test_the_index_carries_what_tree_verdicts_reads(self):
        entries = [(self.root / "src" / "a.cpp", entry("fn_7100001000", FN,
                                                       calls=[[0, INST, "call", 0, ELSEWHERE, INST_NAME]],
                                                       statics=[[VAR, "address", AT, "Helper()::s"]])),
                   (self.root / "src" / "b.cpp", entry(INST, DEF)),
                   (self.root / "src" / "c.cpp", entry("fn_7100002000", OTHER,
                                                       statics=[[VAR, "address", AT, "Helper()::s"]])),
                   (self.root / "src" / "d.cpp", entry("fn_7100005000", 0x7100005000, matching=False))]
        again = [(self.root / row[0], check.index_entry(row)) for row in check.tag_index_rows(entries)]
        a = check.tree_verdicts(entries, {}, region, lambda: set(), True, [])
        b = check.tree_verdicts(again, {}, region, lambda: set(), True, [])
        self.assertEqual((a.instances, a.statics_ok, a.statics_problems, a.statics_uses),
                         (b.instances, b.statics_ok, b.statics_problems, b.statics_uses))
        self.assertEqual(a.instances, {INST: DEF, "fn_7100002000": OTHER})


@unittest.skipIf(asmdiff is None, "pyelftools or capstone not installed")
class RunUnchanged(unittest.TestCase):
    """run()'s per-function judgement, now judge_entry, is the sequence it was (test_exit_registrations' verify)."""

    def test_judge_entry_is_the_old_sequence(self):
        reg = xr.ExitRegistrations()
        for target, definer in ((xr.DEF, True), (xr.ELSEWHERE, True), (xr.DEF, False)):
            code, relocs = xr.registration()
            original = xr.Original(code, dtor_target=target)
            tree = reg.tree(original, code, relocs, definer=definer)
            checked, unchecked, unresolved, wrong, n = reg.verify(original, tree)
            verdicts = check.tree_verdicts(tree, {}, original.region, lambda: set(), True, [])
            e = next(e for _src, e in tree if e["address"] == xr.CALLER)
            v = check.judge_entry(e, verdicts)
            self.assertEqual((v.checked, v.unchecked, v.unresolved, v.wrong, v.registrations),
                             (checked, unchecked, unresolved, wrong, n))

    def test_the_unchecked_line_is_the_one_run_printed(self):
        self.assertEqual(check.unchecked_line("0x7100001000", "unresolved", 9, 0, "f", [f"call g{i}" for i in range(9)],
                                              None),
                         "UNCHECKED  0x7100001000  f  unresolved 9 > ceiling 0: call g0, call g1, call g2, call g3, "
                         "call g4, call g5, call g6, call g7 and 1 more")
        self.assertEqual(check.unchecked_line("0x7100001000", "section", 2, 1, "f", [], ["+0x10 a", "+0x20 b"]),
                         "UNCHECKED  0x7100001000  f  section 2 > ceiling 1: +0x10 a; +0x20 b")
        self.assertEqual(check.unchecked_line("generated:0x7100001000", "got", 1, 0, "f", [], None),
                         "UNCHECKED  generated:0x7100001000  f  got 1 > ceiling 0: a generator now emits references "
                         "check.py cannot compare (fix the generator)")
        self.assertTrue(check.unchecked_line("generated", "got", 1, 0, None, [], None).startswith(
            "UNCHECKED  generated  got 1"))


@unittest.skipIf(asmdiff is None, "pyelftools or capstone not installed")
class Trymatch(unittest.TestCase):
    """trymatch.main() prints the findings under the function, counts it as not matching, and try.py grades it so."""

    def run_main(self, mine, findings):
        tmp = tempfile.TemporaryDirectory()
        self.addCleanup(tmp.cleanup)
        src = Path(tmp.name).resolve() / "a.cpp"
        src.write_text("// made up\n")
        results = [asmdiff.FunctionResult(e["symbol"], e["address"], 4, 4, relocs={}) for e in mine]
        diffed = (results, {e["symbol"]: e["name"] for e in mine}, {}, lambda s: None)
        out = io.StringIO()
        argv = ["trymatch.py", "--version", "9.9.9", "--no-alias-probe", str(src)]
        with mock.patch("sys.argv", argv), contextlib.redirect_stdout(out), \
                mock.patch.object(trymatch.buildcfg, "cxx_command", lambda s, o, extra: ["clang"]), \
                mock.patch.object(trymatch.limited, "run_or_reason",
                                  lambda *a, **k: (subprocess.CompletedProcess([], 0, "", ""), None)), \
                mock.patch.object(check, "load_csv", lambda: ({}, {})), \
                mock.patch.object(asmdiff, "read_object", lambda obj, statics=None: []), \
                mock.patch.object(asmdiff, "Original", lambda version: mock.Mock(region=region)), \
                mock.patch.object(check, "diff_with_targets", lambda *a, **k: diffed), \
                mock.patch.object(check, "diff_entries", lambda *a, **k: mine), \
                mock.patch.object(check, "read_tag_index", lambda version: {"complete": True, "rows": []}), \
                mock.patch.object(check, "object_checks", lambda *a, **k: findings):
            rc = trymatch.main()
        return rc, out.getvalue()

    def test_each_finding_is_not_a_match(self):
        mine = [entry("fn_7100001000", FN)]
        wrong = asmdiff.RelocMismatch(0, "instance", INST, 0, DEF, ELSEWHERE, detail="Foo<int>::bar: its matched "
                                      "definition is at 0x7100003000, the original calls")
        for findings, shown in (
                (check.ObjectChecks({0: [wrong]}, {}, {}, {}, True), "  RELOC  "),
                (check.ObjectChecks({}, {0: ["Helper()::s  disagrees: ..."]}, {}, {}, True),
                 "  STATIC  Helper()::s  disagrees"),
                (check.ObjectChecks({}, {}, {0: ["UNCHECKED  0x7100001000  f  unresolved 1 > ceiling 0: call g"]},
                                    {}, True), "  UNCHECKED  0x7100001000")):
            rc, out = self.run_main(mine, findings)
            self.assertEqual(rc, 1, out)
            self.assertIn(shown, out)
            self.assertIn("0/1 functions match", out)
            lean = load_try()
            self.assertFalse(lean.grade_of(out.splitlines(), "7100001000", rc)[2])
            self.assertIn(shown.strip(), lean.shown(out.splitlines(), rc))

    def test_a_new_static_and_a_clean_object_match(self):
        mine = [entry("fn_7100001000", FN)]
        rc, out = self.run_main(mine, check.ObjectChecks({}, {}, {}, {0: ["Helper()::s  0x7101500000"]}, True))
        self.assertEqual(rc, 0, out)
        self.assertIn("  STATIC-NEW  Helper()::s  0x7101500000", out)
        self.assertTrue(load_try().grade_of(out.splitlines(), "7100001000", rc)[2])
        rc, out = self.run_main(mine, check.ObjectChecks({}, {}, {}, {}, False))
        self.assertEqual(rc, 0, out)
        self.assertIn("CHECKS  instance calls, destructors, statics and the UNCHECKED ceiling compared within this "
                      "object only", out)


if __name__ == "__main__":
    unittest.main()
