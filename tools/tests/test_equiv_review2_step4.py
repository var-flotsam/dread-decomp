"""The second review's step 4 (2026-12-10): R2-18 (a `proved` row says its proof and how its cross-check ended, and
nothing is recorded without today's rules or from --prove-only), R2-17 (the small-body exception only for a body that
calls no helper of its own file), the emulator half of R2-16 (a function-local static's initial value: in the digest,
"a3", and compared with the original's before a verdict) and R2-4 (the re-judge's two halves). No game files: objects
are written by hand, the original is mocked."""
import tempfile
import unittest
from pathlib import Path
from types import SimpleNamespace
from unittest import mock

from tools.tests import _path  # noqa: F401
import asmdiff
import equiv_audit
import equiv_test
import progress
from tools.tests.test_equiv_digest_rodata import ADD_LO12, ADRP, ALLOC, CODE, EXEC, WRITE, write_elf

RULES = equiv_test.RULES


def entry(verdict="behaves", **kw):
    o = {"file": "src/a.cpp", "address": "0x7100000100", "digest": "a3:x", "verdict": verdict, "detail": "d",
         "rules": RULES}
    o.update(kw)
    return o


class Evidence(unittest.TestCase):
    """R2-18: evidence_ok() fails closed."""

    def test_an_entry_of_today_s_rules_is_taken(self):
        self.assertIsNone(equiv_test.evidence_ok(entry()))
        for c in ("pass", "inconclusive", "not completed (time limit; 300 s)"):
            self.assertIsNone(equiv_test.evidence_ok(entry("proved", proof="walk", crosscheck=c)), c)
        self.assertIsNone(equiv_test.evidence_ok(entry("proved", proof="symbolic", crosscheck="pass")))

    def test_the_output_of_prove_only_is_refused(self):
        self.assertIn("--prove-only", equiv_test.evidence_ok(entry("proved", proof="walk", crosscheck="pass",
                                                                   prove_only=True)))
        self.assertIsNotNone(equiv_test.evidence_ok(entry(prove_only=True)))

    def test_other_or_missing_rules_are_refused(self):
        self.assertIn("rules 13", equiv_test.evidence_ok(entry(rules=RULES - 1)))
        o = entry()
        del o["rules"]
        self.assertIn("none recorded", equiv_test.evidence_ok(o))

    def test_a_proved_entry_needs_its_proof_and_its_cross_check(self):
        self.assertIn("no proof", equiv_test.evidence_ok(entry("proved", crosscheck="pass")))
        self.assertIn("no proof", equiv_test.evidence_ok(entry("proved", proof="guess", crosscheck="pass")))
        for c in ("", "fail", "not completed", "contradiction"):
            self.assertIsNotNone(equiv_test.evidence_ok(entry("proved", proof="walk", crosscheck=c)), c)

    def test_record_writes_nothing_it_refuses(self):
        with tempfile.TemporaryDirectory() as tmp, mock.patch("builtins.print"):
            path = Path(tmp) / "equivalence.csv"
            old = {"address": "0x7100000100", "digest": "a3:old", "verdict": "tested", "rules": str(RULES),
                   "detail": "", "proof": "", "crosscheck": ""}
            equiv_test.write_table({0x7100000100: old}, path)
            out = [entry("proved", digest="a3:new", proof="walk", crosscheck="pass", prove_only=True),
                   entry("behaves", address="0x7100000200", rules=RULES - 1),
                   entry("proved", address="0x7100000300", proof="walk")]
            self.assertEqual(equiv_test.record(out, path), 1)
            table = equiv_test.read_table(path)
            self.assertEqual(sorted(table), [0x7100000100])
            self.assertEqual(table[0x7100000100]["digest"], "a3:old")

    def test_record_writes_the_two_columns_of_a_proved_row_only(self):
        with tempfile.TemporaryDirectory() as tmp, mock.patch("builtins.print"):
            path = Path(tmp) / "equivalence.csv"
            out = [entry("proved", proof="symbolic", crosscheck="not completed (memory)"),
                   entry("behaves", address="0x7100000200", proof="walk", crosscheck="pass")]
            self.assertEqual(equiv_test.record(out, path), 0)
            table = equiv_test.read_table(path)
            self.assertEqual((table[0x7100000100]["proof"], table[0x7100000100]["crosscheck"]),
                             ("symbolic", "not completed (memory)"))
            self.assertEqual((table[0x7100000200]["proof"], table[0x7100000200]["crosscheck"]), ("", ""))

    def test_evidence_of_reads_a_full_detail_only(self):
        walk = equiv_test.PROOFS["walk"]
        self.assertEqual(equiv_test.evidence_of(f"walk: {walk}; emulator test: pass"), ("walk", "pass"))
        self.assertEqual(equiv_test.evidence_of(f"walk: {walk}; emulator test: inconclusive (x)"),
                         ("walk", "inconclusive"))
        got = equiv_test.evidence_of(f"walk: cross-check not completed (time limit; 300 s); {walk}")
        self.assertEqual(got, ("walk", "not completed (time limit; 300 s)"))
        self.assertIsNone(equiv_test.evidence_of(f"walk: {walk}; emulator test: fail"))
        self.assertIsNone(equiv_test.evidence_of("2 of 2 mutants rejected"))

    def test_evidence_plan_takes_only_the_entry_that_is_exactly_the_row(self):
        walk = equiv_test.PROOFS["walk"]
        detail = f"walk: {walk}; emulator test: pass"
        row = {"address": "0x10", "digest": "a2:x", "verdict": "proved", "rules": "13",
               "detail": equiv_test.short(detail), "proof": "", "crosscheck": ""}
        good = {"address": "0x10", "digest": "a2:x", "verdict": "proved", "detail": detail, "rules": 13}
        self.assertEqual(equiv_test.evidence_plan({0x10: row}, [good]), {0x10: ("walk", "pass")})
        for bad in (dict(good, digest="a2:y"), dict(good, rules=12), dict(good, prove_only=True),
                    dict(good, verdict="tested"), dict(good, detail="symbolic: other")):
            self.assertEqual(equiv_test.evidence_plan({0x10: row}, [bad]), {}, bad)
        filled = dict(row, proof="walk", crosscheck="inconclusive")
        self.assertEqual(equiv_test.evidence_plan({0x10: filled}, [good]), {})   # (never overwrites a filled row)

    def test_crosscheck_apart_lists_the_proved_rows_not_completed_or_unrecorded(self):
        def r(a, verdict, c):
            return {"address": f"{a:#x}", "digest": "a3:x", "verdict": verdict, "rules": str(RULES), "detail": "",
                    "proof": "walk" if c else "", "crosscheck": c}
        table = {1: r(1, "proved", "pass"), 2: r(2, "proved", "not completed (memory)"), 3: r(3, "proved", ""),
                 4: r(4, "behaves", "")}
        got = equiv_test.crosscheck_apart(table)
        self.assertEqual(got, {"not completed": frozenset({2}), "unrecorded": frozenset({3})})

    def test_progress_lists_them_apart_and_still_counts_them(self):
        rows = [{"address": "0x2", "size": "8", "status": "m"}, {"address": "0x3", "size": "8", "status": "m"}]
        with mock.patch.object(progress, "CROSSCHECK_APART", {"not completed": frozenset({2})}):
            t = progress.tally(rows, verified=frozenset({2, 3}), tested=frozenset())
        self.assertEqual(t["verified"]["functions"], 2)
        self.assertEqual(t["verified_apart"], {"not completed": ["0x2"]})


def gate(rejected, helpers=(), **kw):
    g = equiv_test.Gate(where="src/a.cpp", made=rejected, tried=rejected, rejected=rejected, exhausted=True, **kw)
    g.own_helpers = list(helpers)
    return g


class SmallBody(unittest.TestCase):
    """R2-17: two rejected mutants suffice for a small body only when it calls no helper of its own file."""

    def test_a_small_body_without_a_helper_keeps_the_exception(self):
        for n in (2, 3):
            self.assertTrue(gate(n).small_body())
            self.assertIsNone(gate(n).refusal())

    def test_a_small_body_that_calls_a_helper_of_its_file_needs_the_full_count(self):
        for n in (2, 3):
            g = gate(n, ["Assign"])
            self.assertFalse(g.small_body())
            self.assertIn("no small-body exception, as it calls Assign", g.refusal())
        self.assertIsNone(gate(equiv_test.MIN_REJECTED, ["Assign"]).refusal())   # (the full count still suffices)

    def test_the_exception_is_no_wider_than_before(self):
        self.assertFalse(gate(1).small_body())                                   # below MIN_REJECTED_SMALL
        self.assertFalse(equiv_test.Gate(where="a", made=3, tried=3, rejected=2, exhausted=True).small_body())
        self.assertFalse(equiv_test.Gate(where="a", made=9, tried=2, rejected=2, exhausted=False).small_body())

    def span(self, text, name):
        start = text.index("{", text.index(f"void {name}(")) + 1
        depth, i = 1, start
        while depth:
            depth += {"{": 1, "}": -1}.get(text[i], 0)
            i += 1
        return start, i - 1

    def test_own_file_helpers_finds_a_function_the_file_defines(self):
        text = ("struct R { int a; void Set(int v) { a = v; } };\n"
                "static inline void Assign(R* s, const R* o) { s->a = o->a; }\n"
                "void Other(R* s);\n"
                "void fn_7100000100(R* s, const R* o) {\n"
                "    Assign(s, o);  // not Fake(s)\n"
                "    Other(s);\n"
                "    s->Set(\"Quoted(\"[0]);\n"
                "    if (s) fn_7100000100(s, o);\n"
                "}\n")
        got = equiv_test.own_file_helpers(text, self.span(text, "fn_7100000100"))
        self.assertEqual(got, ["Assign", "Set"])   # not a declaration only, a comment, a literal or itself

    def test_a_body_with_no_helper_of_its_file(self):
        text = "void Other(int*);\nvoid fn_7100000100(int* p) {\n    Other(p);\n    *p = 1;\n}\n"
        self.assertEqual(equiv_test.own_file_helpers(text, self.span(text, "fn_7100000100")), [])
        self.assertFalse(equiv_test.defined_in(text, "Other"))
        self.assertTrue(equiv_test.defined_in(text, "fn_7100000100"))


class Carry(unittest.TestCase):
    """--carry keeps only rows whose verdict rules 14 cannot change."""

    def row(self, verdict, detail):
        return {"address": "0x10", "digest": "a3:x", "verdict": verdict, "rules": str(RULES - 1), "detail": detail}

    def test_what_is_carried(self):
        self.assertTrue(equiv_test.carried(self.row("proved", "walk: ..."), None))
        self.assertTrue(equiv_test.carried(self.row("tested", "8 inputs"), None))
        self.assertTrue(equiv_test.carried(self.row("behaves", "5 of 5 mutants rejected; similarity 40%"), None))
        self.assertTrue(equiv_test.carried(self.row("behaves", "rules D relaxed; 4 of 6 mutants rejected"), None))

    def test_what_is_not(self):
        self.assertFalse(equiv_test.carried(self.row("proved", "walk: ..."), "static s does not start with ..."))
        self.assertFalse(equiv_test.carried(self.row("behaves", "2 of 2 mutants rejected (a small body: ...)"), None))
        self.assertFalse(equiv_test.carried(self.row("behaves", "rules D relaxed; 3 of 3 mutants rejected"), None))
        self.assertFalse(equiv_test.carried(self.row("behaves", "no count"), None))


class Statics(unittest.TestCase):
    """R2-16, the emulator half: our statics' initial values, in the digest and against the original's."""

    def obj(self, value: bytes, name="_ZZ3fooE1s"):
        with tempfile.TemporaryDirectory() as tmp:
            path = Path(tmp) / "a.o"
            write_elf(path, [{"name": ".text", "flags": ALLOC | EXEC, "data": CODE},
                             {"name": ".data", "flags": ALLOC | WRITE, "data": value}],
                      [(name, 0, len(value), 1, 0, ".data"), ("foo", 0, 12, 2, 1, ".text")],
                      {".text": [(0, 1, ADRP, 0), (4, 1, ADD_LO12, 0)]})
            return {f.symbol: f for f in asmdiff.read_object(path)}["foo"]

    def test_read_object_names_the_function_s_statics(self):
        f = self.obj(b"\x07\0\0\0")
        self.assertEqual([s for s, _ in f.statics], ["_ZZ3fooE1s"])
        self.assertEqual((f.statics[0][1].kind, f.statics[0][1].data), ("data", b"\x07\0\0\0"))

    def test_the_digest_covers_the_initial_value(self):
        a, b = self.obj(b"\x07\0\0\0"), self.obj(b"\x05\0\0\0")
        self.assertEqual(a.code, b.code)
        self.assertTrue(equiv_test.digest_of(a).startswith(equiv_test.DIGEST + ":"))
        self.assertNotEqual(equiv_test.digest_of(a), equiv_test.digest_of(b))
        self.assertEqual(equiv_test.digest_a2(a), equiv_test.digest_a2(b))   # ("a2" did not see it)

    def test_restamp_moves_an_a2_row_of_this_code(self):
        f = self.obj(b"\x07\0\0\0")
        row = {"address": "0x10", "digest": equiv_test.digest_a2(f), "verdict": "proved", "rules": str(RULES),
               "detail": "x"}
        new, same, refused = equiv_test.restamp_plan({0x10: row}, {0x10: [f]})
        self.assertEqual((new, same, refused), ({0x10: equiv_test.digest_of(f)}, [], []))

    def verdict(self, why):
        f = SimpleNamespace(statics=(("_ZZ3fooE1s", asmdiff.ObjStatic("data", b"\x07\0\0\0", {})),))
        names = ({}, None, lambda s: None, {"_ZZ3fooE1s": 0x7101000000})
        with mock.patch.object(equiv_test, "object_names", lambda *a: names), \
                mock.patch.object(asmdiff, "compare_static", lambda *a: why):
            return equiv_test.static_verdict(SimpleNamespace(orig=None), Path("a.o"), 0x7100000100, f)

    def test_a_static_that_agrees_changes_nothing(self):
        self.assertIsNone(self.verdict(None))

    def test_a_static_of_another_value_fails_without_naming_the_bytes(self):
        v, d = self.verdict("its bytes differ: ours 07000000, the original's 05000000")
        self.assertEqual(v, "fail")
        self.assertIn("_ZZ3fooE1s", d)
        self.assertNotIn("05000000", d)
        self.assertNotIn("07000000", d)

    def test_a_static_that_cannot_be_compared_is_inconclusive(self):
        self.assertEqual(self.verdict("a field at 8 whose address nothing gives")[0], "inconclusive")

    def test_a_static_not_placed_is_left_to_the_test(self):
        f = SimpleNamespace(statics=(("_ZZ3fooE1s", asmdiff.ObjStatic("data", b"\x07", {})),))
        with mock.patch.object(equiv_test, "object_names", lambda *a: ({}, None, lambda s: None, {})), \
                mock.patch.object(asmdiff, "compare_static", lambda *a: "differs"):
            self.assertIsNone(equiv_test.static_verdict(SimpleNamespace(orig=None), Path("a.o"), 1, f))


def claim(a, verdict="proved", digest="a3:x"):
    return {"address": f"{a:#x}", "digest": digest, "verdict": verdict, "rules": "14", "detail": ""}


class Halves(unittest.TestCase):
    """R2-4: a pull request that changes a proof tool judges a bounded sample of unchanged rows; the nightly judges
    one part in seven; the workflow has a switch for each."""

    def test_the_unchanged_sample_is_bounded_seeded_and_unchanged_only(self):
        base = {a: claim(a) for a in range(0x100, 0x100 + 100 * 4, 4)}
        head = {**base, 0x100: claim(0x100, digest="a3:new"), 0x104: claim(0x104, "inconclusive")}
        got = equiv_audit.unchanged_sample(head, base, 12, "abc")
        self.assertEqual(len(got), 12)
        self.assertNotIn(0x100, got)                     # changed: judged anyway as a changed row
        self.assertNotIn(0x104, got)                     # not a claim
        self.assertEqual(got, equiv_audit.unchanged_sample(head, base, 12, "abc"))
        self.assertNotEqual(set(got), set(equiv_audit.unchanged_sample(head, base, 12, "def")))

    def test_the_rotation_covers_every_claim_once(self):
        table = {a: claim(a) for a in range(0x7100000000, 0x7100000000 + 300 * 4, 4)}
        table[1] = claim(1, "inconclusive")
        parts = [equiv_audit.rotation(table, p, 7) for p in range(7)]
        self.assertEqual(sum(len(p) for p in parts), 300)
        self.assertEqual(set().union(*parts), {a for a in table if a != 1})
        self.assertTrue(all(parts))
        self.assertEqual({equiv_audit.todays_part(7, d) for d in range(700000, 700007)}, set(range(7)))

    def test_tools_changed_needs_a_seed(self):
        with tempfile.TemporaryDirectory() as tmp, mock.patch("sys.stderr"), mock.patch("builtins.print"), \
                mock.patch("sys.argv", [
                "equiv_audit.py", "changed", "--base", str(Path(tmp) / "b.csv"), "--head", str(Path(tmp) / "h.csv"),
                "--tools-changed"]):
            with self.assertRaises(SystemExit) as e:
                equiv_audit.main()
            self.assertEqual(e.exception.code, 2)

    def test_rotate_judges_tonight_s_part_only(self):
        with tempfile.TemporaryDirectory() as tmp:
            table = Path(tmp) / "eq.csv"
            rows = {a: claim(a) for a in range(0x7100000000, 0x7100000000 + 70 * 4, 4)}
            equiv_test.write_table(rows, table)
            seen = []
            with mock.patch.object(equiv_audit, "run", lambda v, t, only, *a: seen.append(only) or 0), \
                    mock.patch("builtins.print"), mock.patch("sys.argv", [
                        "equiv_audit.py", "run", "--version", "2.1.0", "--table", str(table), "--rotate", "7",
                        "--day", "700003"]):
                self.assertEqual(equiv_audit.main(), 0)
        part = equiv_audit.todays_part(7, 700003)
        self.assertEqual(seen, [equiv_audit.rotation(rows, part, 7)])

    def test_the_workflow_has_a_switch_for_each_half(self):
        text = (Path(__file__).resolve().parents[2] / ".github" / "workflows" / "check-local.yml").read_text(
            encoding="utf-8")
        self.assertIn("vars.SELF_HOSTED_EQUIV_PR == 'true'", text)
        self.assertIn("vars.SELF_HOSTED_EQUIV_NIGHTLY == 'true'", text)
        self.assertNotRegex(text, r"vars\.SELF_HOSTED_EQUIV\b(?!_)")
        self.assertIn("EQUIV_TOOLS:", text)
        self.assertIn("--tools-changed --seed", text)
        self.assertIn("--rotate 7", text)
        nightly = text.index("vars.SELF_HOSTED_EQUIV_NIGHTLY == 'true'")
        self.assertIn("github.event_name == 'schedule'", text[nightly - 80:nightly])


if __name__ == "__main__":
    unittest.main()
