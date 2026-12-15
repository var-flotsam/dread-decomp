"""The ratchet on unchecked relocations: tools/dread/reloc_ceiling.py and check.py's use of it (review of
2026-12-01, V1), and since the second review (2026-12-08, R2-2) the classes a raise may allow, the reason it
writes, one row per generated function and the hosted comparison with the merge base (tools/ceiling_check.py). A
count above its ceiling fails, an equal one passes, a lower one lowers the ceiling under --update and never raises
it. No game data or compiler: the relocation is hand-assembled, the tables made up."""

import argparse
import contextlib
import io
import struct
import tempfile
import unittest
from collections import Counter
from pathlib import Path
from unittest import mock

from tools.tests import _path  # noqa: F401
from dread import reloc_ceiling
import ceiling_check

try:
    import asmdiff
    import check
except ImportError:  # pyelftools missing
    asmdiff = check = None

FN = "0x7100001000"
GEN = reloc_ceiling.GENERATED
G1, G2 = "generated:0x7100005000", "generated:0x7100006000"
CLASSES = reloc_ceiling.parse_classes(
    "class,approved,decided,what\ninline-static,yes,2026-12-04,a\nown-static,yes,2026-12-08,b\n"
    "own-table,yes,2026-12-04,c\ninline-static-dtor,no,2026-12-08,d\ntemplate-call,no,2026-12-08,e\n"
    "destructor,no,,f\nother,no,,g\n")


class Ceiling(unittest.TestCase):
    def test_equal_passes(self):
        c = {(FN, "unresolved"): 2, (GEN, "unresolved"): 10}
        self.assertEqual(reloc_ceiling.rises(dict(c), c), [])
        self.assertEqual(reloc_ceiling.falls(dict(c), c), [])
        self.assertEqual(reloc_ceiling.lowered(dict(c), c), c)

    def test_rise_fails(self):
        c = {(FN, "unresolved"): 2, (GEN, "unresolved"): 10}
        now = {(FN, "unresolved"): 3, (GEN, "unresolved"): 11, ("0x7100002000", "section"): 1}
        self.assertEqual(reloc_ceiling.rises(now, c), [(GEN, "unresolved", 11, 10), (FN, "unresolved", 3, 2),
                                                       ("0x7100002000", "section", 1, 0)])
        # --update never raises: the rises stay rises against what it would write.
        self.assertEqual(reloc_ceiling.lowered(now, c), c)
        self.assertEqual(len(reloc_ceiling.rises(now, reloc_ceiling.lowered(now, c))), 3)

    def test_fall_lowers_under_update(self):
        c = {(FN, "unresolved"): 4, (FN, "section"): 1, ("0x7100002000", "unresolved"): 10}
        now = {(FN, "unresolved"): 1, ("0x7100002000", "unresolved"): 7}
        self.assertEqual(reloc_ceiling.falls(now, c), [(FN, "section", 0, 1), (FN, "unresolved", 1, 4),
                                                       ("0x7100002000", "unresolved", 7, 10)])
        self.assertEqual(reloc_ceiling.lowered(now, c), now)

    def test_raise_names_scopes(self):
        c = {(FN, "unresolved"): 1, (G1, "unresolved"): 10}
        now = {(FN, "unresolved"): 2, (G1, "unresolved"): 12, ("0x7100002000", "unresolved"): 1}
        self.assertEqual(reloc_ceiling.lowered(now, c, {FN}), {(FN, "unresolved"): 2, (G1, "unresolved"): 10})
        self.assertEqual(reloc_ceiling.lowered(now, c, {GEN}), {(FN, "unresolved"): 1, (G1, "unresolved"): 12})
        self.assertEqual(reloc_ceiling.lowered(now, c, {"all"}), now)

    def test_file_round_trip(self):
        c = {("0x7100002000", "unresolved"): 1, (FN, "unresolved"): 3, (FN, "section"): 1, (G2, "string"): 2,
             (G1, "unresolved"): 9, ("0x7100003000", "unresolved"): 0}
        with tempfile.TemporaryDirectory() as d:
            p = Path(d) / "ceiling.csv"
            self.assertEqual(reloc_ceiling.read(p), {})
            reloc_ceiling.write(c, p, reasons={(FN, "unresolved"): "classes: own-static 3; by: a; on: b; why: c"})
            self.assertEqual(reloc_ceiling.read(p), {k: v for k, v in c.items() if v})
            self.assertEqual(p.read_text(encoding="utf-8").splitlines(),
                             ["scope,kind,count,reason", "generated:0x7100005000,unresolved,9,",
                              "generated:0x7100006000,string,2,", "0x7100001000,section,1,",
                              "0x7100001000,unresolved,3,classes: own-static 3; by: a; on: b; why: c",
                              "0x7100002000,unresolved,1,"])
            # a file of the older form (no reason column) reads
            p.write_text("scope,kind,count\ngenerated,unresolved,5\n0x7100001000,unresolved,2\n", encoding="utf-8")
            self.assertEqual(reloc_ceiling.read_rows(p), {(GEN, "unresolved"): (5, ""), (FN, "unresolved"): (2, "")})


class GeneratedRows(unittest.TestCase):
    """One row per generated function (R2-2): netting inside the old pool shows as one row down and one up."""

    def test_the_pool_splits_when_the_totals_fit(self):
        pool = {(GEN, "unresolved"): 10, (FN, "unresolved"): 1}
        now = {(G1, "unresolved"): 6, (G2, "unresolved"): 4, (FN, "unresolved"): 1}
        self.assertEqual(reloc_ceiling.rises(now, pool), [])
        self.assertEqual(reloc_ceiling.lowered(now, pool), now)

    def test_the_pool_stays_while_a_total_is_above_it(self):
        pool = {(GEN, "unresolved"): 10}
        now = {(G1, "unresolved"): 7, (G2, "unresolved"): 4}
        self.assertEqual(reloc_ceiling.split_pool(now, pool), None)
        self.assertEqual(reloc_ceiling.rises(now, pool), [(GEN, "unresolved", 11, 10)])
        self.assertEqual(reloc_ceiling.lowered(now, pool), pool)

    def test_netting_fails_once_split(self):
        split = {(G1, "unresolved"): 6, (G2, "unresolved"): 4}
        now = {(G1, "unresolved"): 5, (G2, "unresolved"): 5}   # the same total
        self.assertEqual(reloc_ceiling.rises(now, split), [(G2, "unresolved", 5, 4)])
        self.assertEqual(reloc_ceiling.lowered(now, split), {(G1, "unresolved"): 5, (G2, "unresolved"): 4})


class Classify(unittest.TestCase):
    def classify(self, unresolved=(), statics=(), owned=(), keys=(), sections=(), atexit=False, extra=None):
        unchecked = Counter({"unresolved": len(unresolved)})
        for _s, kind, _o in sections:
            unchecked[kind] += 1
        unchecked.update(extra or {})
        return reloc_ceiling.classify(+unchecked, [list(u) for u in unresolved], list(statics), list(owned),
                                      set(keys), list(sections), atexit)

    def test_each_class(self):
        c, p = self.classify(
            unresolved=[("got", "Helper()::s"), ("address", "Mine()::table"), ("address", "guard variable for Mine()::table"),
                        ("call", "Make<Foo>"), ("got", "Foo::~Foo"), ("call", "MadeUp")],
            statics=[("_ZZ6HelpervE1s", "got", "Helper()::s", "shared address")],
            owned=[("_ZZ4MinevE5table@0x7100001000", "address", "Mine()::table", "single user"),
                   ("_ZGVZ4MinevE5table@0x7100001000", "address", "guard variable for Mine()::table", "single user")],
            keys=["_ZZ4MinevE5table@0x7100001000", "_ZGVZ4MinevE5table@0x7100001000"],
            sections=[(".rodata._Z4Minev", "section", True), (".data.rel.ro.x", "section", False)],
            extra={"condbr19": 1})
        self.assertEqual(c, Counter({"inline-static": 1, "own-static": 2, "template-call": 1, "destructor": 1,
                                     "other": 3, "own-table": 1}))
        self.assertEqual(p, [])

    def test_per_site_checks(self):
        _c, p = self.classify(unresolved=[("got", "H()::s"), ("address", "guard variable for M()::t")],
                              statics=[("_ZZ1HvE1s", "got", "H()::s", "not writable data")],
                              owned=[("_ZGVZ1MvE1t@0x7100001000", "address", "guard variable for M()::t", "")],
                              keys=["_ZGVZ1MvE1t@0x7100001000"])
        self.assertEqual(p, ["inline static H()::s: not writable data",
                             "own static guard variable for M()::t: a guard the function names without its static"])
        _c, p = self.classify(unresolved=[("address", "M()::t")],
                              owned=[("_ZZ1MvE1t@0x7100001000", "address", "M()::t", "shared address")],
                              keys=["_ZZ1MvE1t@0x7100001000"])
        self.assertEqual(p, ["own static M()::t: shared address"])

    def test_a_helper_static_beside_a_destructor_registration_is_the_owner_s(self):
        c, _p = self.classify(unresolved=[("got", "GetStrIdTable()::table")],
                              statics=[("_ZZ13GetStrIdTablevE5table", "got", "GetStrIdTable()::table", "single user")],
                              atexit=True)
        self.assertEqual(c, Counter({"inline-static-dtor": 1}))
        self.assertIn("not approve", reloc_ceiling.refusals(c, [], {"inline-static-dtor"}, CLASSES)[0])

    def test_refusals(self):
        ok = Counter({"own-static": 2, "inline-static": 1})
        self.assertEqual(reloc_ceiling.refusals(ok, [], {"own-static", "inline-static"}, CLASSES), [])
        self.assertIn("not named in --reloc-class", reloc_ceiling.refusals(ok, [], {"own-static"}, CLASSES)[0])
        self.assertIn("does not approve", reloc_ceiling.refusals(Counter({"other": 2}), [], {"other"}, CLASSES)[0])
        self.assertEqual(reloc_ceiling.refusals(ok, ["x"], {"own-static", "inline-static"}, CLASSES), ["x"])

    def test_the_tracked_classes_table(self):
        table = reloc_ceiling.read_classes()
        self.assertEqual(set(table), set(reloc_ceiling.CLASSES))
        approved = {c for c, v in table.items() if v["approved"]}
        # the owner's standing approvals of 2026-12-04, 2026-12-08 and 2026-12-15, and nothing else
        self.assertEqual(approved, {"inline-static", "own-static", "own-table", "inline-static-dtor"})

    def test_own_table_needs_the_coordinator_s_evidence(self):
        t = Counter({"own-table": 1})
        why = reloc_ceiling.refusals(t, [], {"own-table"}, CLASSES)
        self.assertEqual(len(why), 1)
        self.assertIn("check.py cannot compare", why[0])
        self.assertIn("every entry's target is the original's", why[0])
        self.assertIn("no other function of the original reaches it", why[0])   # the lookup table's conditions
        self.assertEqual(reloc_ceiling.refusals(t, [], {"own-table"}, CLASSES, {"own-table": "8 targets compared"}),
                         [])

    def test_reason_round_trip(self):
        r = reloc_ceiling.raise_reason(Counter({"own-table": 1, "own-static": 2}), "someone", "2026-12-10",
                                       "#1 evidence", {"own-table": "8 targets compared by address"})
        self.assertEqual(r, "classes: own-static 2, own-table 1; own-table compared: 8 targets compared by address; "
                            "by: someone; on: 2026-12-10; why: #1 evidence")
        self.assertEqual(reloc_ceiling.parse_reason(r), (Counter({"own-static": 2, "own-table": 1}), []))
        self.assertEqual(reloc_ceiling.reason_classes(r), ["own-static", "own-table"])
        self.assertIsNone(reloc_ceiling.reason_classes("raised in #1125"))
        self.assertEqual(reloc_ceiling.with_classes(r, Counter({"own-static": 1, "own-table": 1})),
                         r.replace("own-static 2", "own-static 1"))

    def test_an_unreadable_item_is_never_ignored(self):
        for reason, why in (("classes: own-static 2, own-static-ish; by: a", "cannot read 'own-static-ish'"),
                            ("classes: own-static 2 (by hand); by: a", "cannot read"),
                            ("classes: own-stat 2; by: a", "'own-stat' is not a class"),
                            ("classes: own-static 1, own-static 1; by: a", "named twice"),
                            ("classes: own-static 0; by: a", "cannot read")):
            _found, problems = reloc_ceiling.parse_reason(reason)
            self.assertTrue(any(why in p for p in problems), (reason, problems))
            self.assertIsNone(reloc_ceiling.reason_classes(reason))

    def test_reason_problems(self):
        r = "classes: own-static 2; by: a; on: b; why: c"
        self.assertEqual(reloc_ceiling.reason_problems(r, Counter({"own-static": 2}), CLASSES), [])
        self.assertIn("the references are now own-static 3",
                      reloc_ceiling.reason_problems(r, Counter({"own-static": 3}), CLASSES)[0])
        self.assertIn("now own-static 2, template-call 1",
                      reloc_ceiling.reason_problems(r, Counter({"own-static": 2, "template-call": 1}), CLASSES)[0])
        self.assertIn("not approved", reloc_ceiling.reason_problems(
            "classes: other 1; by: a; on: b; why: c", Counter({"other": 1}), CLASSES)[0])
        self.assertIn("own-table compared", reloc_ceiling.reason_problems(
            "classes: own-table 1; by: a; on: b; why: c", Counter({"own-table": 1}), CLASSES)[0])
        self.assertIn("names no classes", reloc_ceiling.reason_problems("raised in #1", Counter(), CLASSES)[0])
        self.assertEqual(reloc_ceiling.reason_problems("", Counter({"other": 4}), CLASSES), [])   # no reason: older


class CeilingCheck(unittest.TestCase):
    """tools/ceiling_check.py's comparison with the merge base (the review's scenarios)."""

    def rows(self, text: str) -> dict:
        return reloc_ceiling.parse_rows("scope,kind,count,reason\n" + text)

    def test_a_new_function_s_own_row(self):
        base = self.rows("0x7100002000,unresolved,3,\n")
        # two unverifiable references and the function's own new row: printed, and it fails with no reason
        lines, fails, _ = ceiling_check.compare(base, self.rows("0x7100002000,unresolved,3,\n"
                                                                f"{FN},unresolved,2,\n"), CLASSES)
        self.assertEqual(lines, [f"raised: {FN} unresolved 0 -> 2: (no reason)"])
        self.assertIn("no reason", fails[0])
        # a reason with a class the base does not approve fails; an approved one passes, printed
        bad = self.rows(f"{FN},unresolved,2,\"classes: other 2; by: a; on: b; why: c\"\n")
        self.assertIn("not approved", ceiling_check.compare(base, bad, CLASSES)[1][0])
        good = self.rows(f"{FN},unresolved,2,\"classes: own-static 2; by: a; on: b; why: c\"\n")
        lines, fails, _ = ceiling_check.compare(base, good, CLASSES)
        self.assertEqual(fails, [])
        self.assertIn("raised: 0x7100001000 unresolved 0 -> 2: classes: own-static 2", lines[0])
        # a pull request cannot approve its own class: with no classes table at the base, nothing is approved
        self.assertIn("not approved", ceiling_check.compare(base, good, {})[1][0])
        # a reason with no classes fails, and so does one with an item it cannot read
        self.assertIn("names no classes", ceiling_check.compare(base, self.rows(
            f"{FN},unresolved,2,raised in a pull request\n"), CLASSES)[1][0])
        self.assertIn("cannot read", ceiling_check.compare(base, self.rows(
            f"{FN},unresolved,2,\"classes: own-static 2, a jump table; by: a; on: b; why: c\"\n"), CLASSES)[1][0])
        # own-table needs its evidence
        self.assertIn("own-table compared", ceiling_check.compare(base, self.rows(
            f"{FN},section,1,\"classes: own-table 1; by: a; on: b; why: c\"\n"), CLASSES)[1][0])
        self.assertEqual(ceiling_check.compare(base, self.rows(
            f"{FN},section,1,\"classes: own-table 1; own-table compared: 4 targets; by: a; on: b; why: c\"\n"),
            CLASSES)[1], [])

    def test_a_pooled_row_the_base_does_not_have_fails(self):
        base = self.rows(f"{G1},unresolved,6,\n")
        fails = ceiling_check.compare(base, self.rows(
            f"{G1},unresolved,6,\ngenerated,unresolved,3,\"classes: own-static 3; by: a; on: b; why: c\"\n"),
            CLASSES)[1]
        self.assertEqual(len(fails), 1)
        self.assertIn("a pooled generated row, which the merge base does not have", fails[0])

    def test_lowered_rows_pass_in_silence(self):
        base = self.rows(f"{FN},unresolved,3,\n0x7100002000,section,1,\n")
        lines, fails, lowered = ceiling_check.compare(base, self.rows(f"{FN},unresolved,1,\n"), CLASSES)
        self.assertEqual((lines, fails, lowered), ([], [], 2))

    def test_the_pooled_row_s_split_and_netting_after_it(self):
        base = self.rows("generated,unresolved,10,\n")
        lines, fails, _ = ceiling_check.compare(base, self.rows(f"{G1},unresolved,6,\n{G2},unresolved,4,\n"), CLASSES)
        self.assertEqual(fails, [])
        self.assertIn("split: the pooled generated row becomes 2 per-function rows (unresolved 10 of 10)", lines[0])
        self.assertIn("above the pooled row", ceiling_check.compare(
            base, self.rows(f"{G1},unresolved,7,\n{G2},unresolved,4,\n"), CLASSES)[1][0])
        # the pooled scenario: one generated function down, another up by as much
        split = self.rows(f"{G1},unresolved,6,\n{G2},unresolved,4,\n")
        lines, fails, lowered = ceiling_check.compare(split, self.rows(f"{G1},unresolved,5,\n{G2},unresolved,5,\n"),
                                                      CLASSES)
        self.assertEqual(lines, [f"raised: {G2} unresolved 4 -> 5: (no reason)"])
        self.assertEqual((len(fails), lowered), (1, 1))


class FakeOriginal:
    """One function's code and no imports."""

    def __init__(self, code: bytes):
        self.code = code

    def function(self, address: int) -> bytes:
        return self.code

    def plt_import(self, address: int):
        return None


@unittest.skipIf(asmdiff is None, "pyelftools not installed")
class MadeUpCallee(unittest.TestCase):
    """A matched function that calls a name with no address: counted unresolved, named, and the ratchet fails."""

    def report(self):
        relocs = {0: asmdiff.ObjReloc(asmdiff.CALL26, "_Z9MadeUpFnv", 0)}
        res = asmdiff.FunctionResult("fn_7100001000", int(FN, 16), 8, 8, relocs=relocs)
        code = struct.pack("<II", 0x94000010, 0xD65F03C0)  # bl +0x40; ret
        return asmdiff.check_relocs(res, FakeOriginal(code), lambda sym: None)

    def test_counted_and_named(self):
        rep = self.report()
        self.assertEqual((dict(rep.unchecked), rep.unresolved), ({"unresolved": 1}, [("_Z9MadeUpFnv", "call")]))

    def run_ratchet(self, ceiling: dict, update: bool, raise_scopes=None, classes=None, named=None,
                    found: Counter | None = None, problems=None, reasons=None, compared=None):
        rep = self.report()
        unchecked = Counter({(FN, k): n for k, n in rep.unchecked.items()})
        unresolved_of = {FN: [f"{use} MadeUpFn" for _, use in rep.unresolved]}
        args = argparse.Namespace(update=update, raise_reloc_ceiling=raise_scopes, version="2.1.0",
                                  reloc_class=named, raise_why="#1 evidence", raised_by="coordinator",
                                  own_table_compared=compared)
        classes_of = {FN: (found if found is not None else Counter({"other": 1}), problems or [])}
        out = io.StringIO()
        with tempfile.TemporaryDirectory() as d:
            path, table = Path(d) / "reloc_ceiling.csv", Path(d) / "reloc_classes.csv"
            reloc_ceiling.write(ceiling, path, reasons=reasons)
            table.write_text(classes or ("class,approved,decided,what\nown-static,yes,2026-12-08,b\n"
                                         "own-table,yes,2026-12-04,c\nother,no,,g\n"), encoding="utf-8")
            with mock.patch.object(reloc_ceiling, "PATH", path), \
                    mock.patch.object(reloc_ceiling, "CLASSES_PATH", table), contextlib.redirect_stdout(out):
                rises = check.unchecked_ratchet(unchecked, unresolved_of, {FN: ("O", "fn_7100001000", 1.0)}, args,
                                                failed=False, classes_of=classes_of)
            return rises, out.getvalue(), reloc_ceiling.read(path), reloc_ceiling.read_rows(path)

    def test_new_unresolved_fails_with_its_target(self):
        rises, out, written, _ = self.run_ratchet({}, update=True)
        self.assertEqual(rises, [(FN, "unresolved", 1, 0)])
        self.assertIn("UNCHECKED  0x7100001000  fn_7100001000  unresolved 1 > ceiling 0: call MadeUpFn", out)
        self.assertIn("name that resolves to its address", out)
        # its class is named, and not approved: no command offered
        self.assertIn("  0x7100001000: other 1; not allowed: 1 reference(s) of class other", out)
        self.assertNotIn("--raise-reloc-ceiling", out)
        self.assertEqual(written, {})  # --update did not raise it
        # an approved class gets the exact command, class and all
        _r, out, _w, _ = self.run_ratchet({}, update=False, found=Counter({"own-static": 1}))
        self.assertIn("  0x7100001000: own-static 1: python tools/check.py --version 2.1.0 --update "
                      "--raise-reloc-ceiling 0x7100001000 --reloc-class own-static --raise-why", out)

    def test_equal_passes_and_fall_is_written(self):
        rises, out, written, _ = self.run_ratchet({(FN, "unresolved"): 1}, update=False)
        self.assertEqual((rises, written), ([], {(FN, "unresolved"): 1}))
        rises, out, written, _ = self.run_ratchet({(FN, "unresolved"): 3}, update=False)
        self.assertEqual(rises, [])
        self.assertIn("--update` lowers", out)
        self.assertEqual(written, {(FN, "unresolved"): 3})
        rises, out, written, _ = self.run_ratchet({(FN, "unresolved"): 3}, update=True)
        self.assertEqual((rises, written), ([], {(FN, "unresolved"): 1}))
        self.assertIn("CEILING  0x7100001000  unresolved 3 -> 1", out)   # the row --update changed, by name

    def test_raise_of_an_approved_class_writes_the_reason(self):
        rises, out, written, rows = self.run_ratchet({}, update=True, raise_scopes=[FN], named=["own-static"],
                                                     found=Counter({"own-static": 1}))
        self.assertEqual((rises, written), ([], {(FN, "unresolved"): 1}))
        reason = rows[(FN, "unresolved")][1]
        self.assertTrue(reason.startswith("classes: own-static 1; by: coordinator; on: "), reason)
        self.assertTrue(reason.endswith("; why: #1 evidence"), reason)
        self.assertNotIn("REFUSED", out)

    def test_raise_is_refused_for_a_class_not_approved_not_named_or_failing_a_site(self):
        for found, named, problems, why in (
                (Counter({"other": 1}), ["other"], [], "does not approve"),
                (Counter({"own-static": 1}), ["inline-static"], [], "not named in --reloc-class"),
                (Counter({"own-static": 1}), ["own-static"], ["own static M()::t: shared address"], "shared address")):
            rises, out, written, _ = self.run_ratchet({}, update=True, raise_scopes=[FN], named=named, found=found,
                                                      problems=problems)
            self.assertEqual((rises, written), ([(FN, "unresolved", 1, 0)], {}), why)
            self.assertIn("REFUSED  0x7100001000  fn_7100001000: its ceiling is not raised: ", out)
            self.assertIn(why, out)

    def test_own_table_is_refused_without_evidence_and_records_it(self):
        own = Counter({"own-table": 1})
        # the listing prints the manual conditions, not a ready-made command
        _r, out, _w, _ = self.run_ratchet({}, update=False, found=own)
        self.assertIn("  0x7100001000: own-table 1; not allowed: ", out)
        self.assertIn("every entry's target is the original's", out)
        self.assertNotIn("--raise-reloc-ceiling 0x7100001000", out)
        rises, out, written, _ = self.run_ratchet({}, update=True, raise_scopes=[FN], named=["own-table"], found=own)
        self.assertEqual((rises, written), ([(FN, "unresolved", 1, 0)], {}))
        self.assertIn("REFUSED", out)
        rises, out, written, rows = self.run_ratchet({}, update=True, raise_scopes=[FN], named=["own-table"],
                                                     found=own, compared="the 6 targets match the original's")
        self.assertEqual((rises, written), ([], {(FN, "unresolved"): 1}))
        self.assertIn("own-table compared: the 6 targets match the original's; by: coordinator",
                      rows[(FN, "unresolved")][1])

    def test_a_committed_reason_must_match_the_references_now(self):
        ok = {(FN, "unresolved"): "classes: own-static 1; by: a; on: b; why: c"}
        rises, out, _w, _ = self.run_ratchet({(FN, "unresolved"): 1}, update=False, found=Counter({"own-static": 1}),
                                             reasons=ok)
        self.assertEqual(rises, [])
        self.assertNotIn("CEILING-REASON", out)
        # the references are now of another class: fails, update or not
        for update in (False, True):
            rises, out, _w, rows = self.run_ratchet({(FN, "unresolved"): 1}, update=update,
                                                    found=Counter({"template-call": 1}), reasons=ok)
            self.assertEqual(rises, [(FN, "reason of unresolved", 0, 0)])
            self.assertIn("CEILING-REASON  0x7100001000  unresolved: the reason says own-static 1; the references "
                          "are now template-call 1", out)
        # an unapproved class or an item it cannot read fails
        for reason, why in (("classes: other 1; by: a; on: b; why: c", "not approved"),
                            ("classes: own-static 1, by hand; by: a", "cannot read")):
            rises, out, _w, _ = self.run_ratchet({(FN, "unresolved"): 1}, update=False, found=Counter({"other": 1}),
                                                 reasons={(FN, "unresolved"): reason})
            self.assertEqual(len(rises), 1, reason)
            self.assertIn(why, out)

    def test_a_fall_rewrites_the_classes_under_update(self):
        reasons = {(FN, "unresolved"): "classes: own-static 3; by: a; on: b; why: c"}
        rises, out, written, rows = self.run_ratchet({(FN, "unresolved"): 3}, update=True,
                                                     found=Counter({"own-static": 1}), reasons=reasons)
        self.assertEqual(rises, [])
        self.assertEqual(rows[(FN, "unresolved")], (1, "classes: own-static 1; by: a; on: b; why: c"))
        # without --update the stale reason fails (the self-hosted check also fails the stale file)
        rises, out, _w, _ = self.run_ratchet({(FN, "unresolved"): 3}, update=False,
                                             found=Counter({"own-static": 1}), reasons=reasons)
        self.assertEqual(rises, [(FN, "reason of unresolved", 0, 0)])

    def test_the_split_of_the_pool_writes_no_reasons(self):
        unchecked = Counter({(G1, "unresolved"): 6, (G2, "unresolved"): 4})
        args = argparse.Namespace(update=True, raise_reloc_ceiling=None, version="2.1.0", reloc_class=None,
                                  raise_why=None, raised_by=None)
        with tempfile.TemporaryDirectory() as d:
            path = Path(d) / "reloc_ceiling.csv"
            reloc_ceiling.write({(GEN, "unresolved"): 10}, path)
            with mock.patch.object(reloc_ceiling, "PATH", path), contextlib.redirect_stdout(io.StringIO()):
                rises = check.unchecked_ratchet(unchecked, {}, {}, args, failed=False,
                                                classes_of={G1: (Counter({"own-static": 6}), [])})
            self.assertEqual(rises, [])
            self.assertEqual(reloc_ceiling.read_rows(path), {(G1, "unresolved"): (6, ""), (G2, "unresolved"): (4, "")})

    def test_arguments(self):
        self.assertEqual(check.raise_scopes("7100001000,generated,generated:7100005000"), [FN, GEN, G1])
        with self.assertRaises(argparse.ArgumentTypeError):
            check.raise_scopes("fn_x")
        self.assertEqual(check.reloc_classes_arg("own-static, own-table"), ["own-static", "own-table"])
        with self.assertRaises(argparse.ArgumentTypeError):
            check.reloc_classes_arg("own-local-static")


if __name__ == "__main__":
    unittest.main()
