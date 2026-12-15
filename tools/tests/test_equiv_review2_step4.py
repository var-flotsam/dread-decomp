"""The second review's step 4 (2026-12-10): R2-18 (a `proved` row says its proof and how its cross-check ended, and
nothing is recorded without today's rules or from --prove-only), R2-17 (the small-body exception only for a body that
calls no helper of its own file), the emulator half of R2-16 (a function-local static's initial value: in the digest,
"a3", and compared with the original's before a verdict) and R2-4 (the re-judge's two halves). No game files: objects
are written by hand, the original is mocked."""
import re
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
                   entry("behaves", address="0x7100000200", proof="", crosscheck=""),
                   entry("behaves", address="0x7100000300", proof="walk", crosscheck="pass")]
            self.assertEqual(equiv_test.record(out, path), 1)          # (the third: refused)
            table = equiv_test.read_table(path)
            self.assertEqual((table[0x7100000100]["proof"], table[0x7100000100]["crosscheck"]),
                             ("symbolic", "not completed (memory)"))
            self.assertEqual((table[0x7100000200]["proof"], table[0x7100000200]["crosscheck"]), ("", ""))
            self.assertNotIn(0x7100000300, table)

    def test_a_verdict_other_than_proved_with_evidence_is_refused(self):
        for v in ("behaves", "tested", "inconclusive", "fail"):
            self.assertIn("a `proved` row's only", equiv_test.evidence_ok(entry(v, proof="walk")), v)
            self.assertIsNotNone(equiv_test.evidence_ok(entry(v, crosscheck="pass")), v)
            self.assertIsNone(equiv_test.evidence_ok(entry(v, proof="", crosscheck="")), v)
        b = dict(claim(1, verdict="behaves", digest="a2:x"), proof="", crosscheck="")
        self.assertTrue(equiv_audit.format_only(b, dict(b, digest="a3:y")))
        self.assertFalse(equiv_audit.format_only(b, dict(b, digest="a3:y", proof="walk")))
        self.assertFalse(equiv_audit.format_only(b, dict(b, digest="a3:y", crosscheck="pass")))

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
        no_rules = dict(good)
        del no_rules["rules"]
        for bad in (no_rules, dict(good, digest="a2:y"), dict(good, rules=12), dict(good, prove_only=True),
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
            g = gate(n, ["a function body (line 2)"])
            self.assertFalse(g.small_body())
            self.assertIn("no small-body exception, as its own file has a function body (line 2)", g.refusal())
        self.assertIsNone(gate(equiv_test.MIN_REJECTED, ["a function body (line 2)"]).refusal())   # (full count)

    def test_the_exception_is_no_wider_than_before(self):
        self.assertFalse(gate(1).small_body())                                   # below MIN_REJECTED_SMALL
        self.assertFalse(equiv_test.Gate(where="a", made=3, tried=3, rejected=2, exhausted=True).small_body())
        self.assertFalse(equiv_test.Gate(where="a", made=9, tried=2, rejected=2, exhausted=False).small_body())

    def span(self, text, name):
        start = text.index("{", text.index(f" {name}(")) + 1
        depth, i = 1, start
        while depth:
            depth += {"{": 1, "}": -1}.get(text[i], 0)
            i += 1
        return start, i - 1

    def test_own_file_helpers_says_what_the_file_holds(self):
        text = ("struct R { int a; void Set(int v) { a = v; } };\n"
                "static inline void Assign(R* s, const R* o) { s->a = o->a; }\n"
                "#define TWICE(x) ((x) * 2)\n"
                "void Other(R* s);\n"
                "void fn_7100000100(R* s, const R* o) {\n"
                "    Assign(s, o);\n"
                "}\n")
        got = equiv_test.own_file_helpers(text, self.span(text, "fn_7100000100"))
        self.assertEqual(got, ["the macro TWICE (line 3)", "a struct with a member function (line 1)",
                               "a function body (line 2)"])

    # Files that hold only this function and data: the exception stands.
    CLEAN = {
        "declarations only": ("#include \"a.h\"\nstruct Fwd;\nvoid Other(int*);\n// Helper(p) { }\n"
                              "extern \"C\" int Ext(int);\n",
                              "void fn_7100000100(int* p, Fwd* f) {\n    Other(p);\n    *p = 1 + *p;\n}"),
        "header includes and data": ("#include \"types.h\"\n#include \"game/CActor.hpp\"\n#include <cstring>\n"
                                     "static const unsigned char kBytes[] = {1, 2, 3};\n",
                                     "int fn_7100000100(int a) { return kBytes[a % 3]; }"),
        "tables and constants": ("namespace {\nconst int kT[4] = {1, 2, 3, 4};\n"
                                 "struct Pair { int a; int b; };\nconstexpr Pair kP[] = {{1, 2}, {3, 4}};\n}\n"
                                 "static int (*const kFn)(int) = &Ext;\n",
                                 "int fn_7100000100(int a) { return kT[a & 3] + kP[a & 1].b; }"),
        "plain structs and an alias": ("typedef struct { int a; } A;\nstruct S { int a; A b[2]; };\n"
                                       "using T = S;\nenum class E : int { X = 1, Y };\n#if 0\nint G(int);\n#endif\n",
                                       "int fn_7100000100(const T* s) { return s->a + s->b[1].a; }"),
    }

    def test_a_file_of_only_this_function_and_data_keeps_the_exception(self):
        for k, (pre, fn) in self.CLEAN.items():
            text = pre + fn + "\n"
            self.assertEqual(equiv_test.own_file_helpers(text, self.span(text, "fn_7100000100")), [], k)

    # The reviews of #1163's probes: each of these may run code of its own file and must not get the exception.
    MISSES = {
        "macro-defined function": ("#define DEFINE_HELPER(name) static inline int name(int x){ return x*3+1; }\n"
                                   "DEFINE_HELPER(H)\n", "int fn_7100000100(int a){ return H(a); }"),
        "macro-defined function, separated": ("#define DEFINE_HELPER(name) static inline int name(int x){ return x; }\n"
                                              "DEFINE_HELPER(H)\nint other;\n",
                                              "int fn_7100000100(int a){ return H(a); }"),
        "macro-defined destructor": ("#define DECL(n) struct n { int* p; ~n(){ *p = 3; } };\nDECL(S)\nS Make(int* q);\n",
                                     "void fn_7100000100(int* q){ auto s = Make(q); }"),
        "a macro invocation alone": ("HELPERS_FROM_A_HEADER(H)\n", "int fn_7100000100(int a){ return H(a); }"),
        "+lambda": ("static const auto H = +[](int x) { return x*3+1; };\n",
                    "int fn_7100000100(int a){ return H(a); }"),
        "lambda in a wrapper": ("template<class T> struct Fn;\nstatic Fn<int(int)> H = [](int x) { return x*3+1; };\n",
                                "int fn_7100000100(int a){ return H(a); }"),
        "function pointer": ("static inline int G(int x){ return x*3+1; }\nstatic int (*const H)(int) = &G;\n",
                             "int fn_7100000100(int a){ return H(a); }"),
        "function reference": ("static inline int G(int x){ return x*3+1; }\nstatic int (&H)(int) = G;\n",
                               "int fn_7100000100(int a){ return H(a); }"),
        "unnamed type's destructor": ("struct S { int* p; ~S(){ *p = 3; } };\nS Make(int* q);\n",
                                      "void fn_7100000100(int* q){ auto s = Make(q); }"),
        "unnamed type's member": ("struct S { int a; int Get() const { return a*3; } };\nconst S* Find(int);\n",
                                  "int fn_7100000100(int k){ return Find(k)->Get(); }"),
        "unnamed namespace": ("namespace { int H(int x){ return x*3+1; } }\n", "int fn_7100000100(int a){ return H(a); }"),
        "using-declaration": ("namespace n { int H(int x){ return x*3+1; } }\nusing n::H;\n",
                              "int fn_7100000100(int a){ return H(a); }"),
        "trailing return": ("static inline auto H(int x) -> int { return x*3+1; }\n",
                            "int fn_7100000100(int a){ return H(a); }"),
        "member initializer": ("struct S { int a = Init(); static int Init(); };\nint S::Init(){ return 3; }\n",
                               "void fn_7100000100(void* p){ new (p) S(); }"),
        "object-like macro with code (SCALE)": ("#define SCALE a*3+1\n", "int fn_7100000100(int a){ return SCALE; }"),
        "object-like macro calling (CALLH)": ("#include \"h.h\"\n#define CALLH H(3)\n",
                                              "int fn_7100000100(int a){ return CALLH + a; }"),
        "constant macro": ("#define COUNT 4\n", "int fn_7100000100(int a){ return a * COUNT; }"),
        "an .inc include": ("#include \"helpers.inc\"\n", "int fn_7100000100(int a){ return H(a); }"),
        "a .cpp include": ("#include \"other.cpp\"\n", "int fn_7100000100(int a){ return H(a); }"),
        "an include through a macro": ("#define F \"x.h\"\n#include F\n", "int fn_7100000100(int a){ return a; }"),
        "inside a conditional": ("#if 0\nstatic inline int H(int x){ return x; }\n#endif\n",
                                 "int fn_7100000100(int a){ return a; }"),
        "plain": ("static inline int H(int x){ return x*3+1; }\n", "int fn_7100000100(int a){ return H(a); }"),
        "template call": ("template <class T> static inline T H(T x){ return x*3+1; }\n",
                          "int fn_7100000100(int a){ return H<int>(a); }"),
        "template specialised": ("template <int N> void SetX(int* p);\ntemplate <> void SetX<0>(int* p) { *p = 3; }\n",
                                 "void fn_7100000100(int* p){ SetX<0>(p); }"),
        "attribute before": ("static __attribute__((always_inline)) int H(int x){ return x*3; }\n",
                             "int fn_7100000100(int a){ return H(a); }"),
        "operator=": ("struct R { int a,b; R& operator=(const R& o){ if(this!=&o){a=o.b;b=o.a;} return *this; } };\n",
                      "void fn_7100000100(R* s, const R* o){ *s = *o; }"),
        "operator+": ("struct V { int x; };\nstatic inline V operator+(V a, V b){ V r; r.x=a.x*2+b.x; return r; }\n",
                      "V fn_7100000100(V a, V b){ return a + b; }"),
        "default ctor no parens": ("struct S { int a; S(){ a = 7; } };\n", "void fn_7100000100(S* s){ new (s) S; }"),
        "brace ctor": ("struct S { int a; S(int x){ a = x*3; } };\n", "S fn_7100000100(int x){ return S{x}; }"),
        "member call": ("struct S { int a; int Get() const { return a*3; } };\n",
                        "int fn_7100000100(const S* s){ return s->Get(); }"),
        "macro": ("#define H(x) ((x)*3+1)\n", "int fn_7100000100(int a){ return H(a); }"),
        "object macro": ("#define K (3)\n", "int fn_7100000100(int a){ return a * K; }"),
        "file lambda": ("static auto H = [](int x) { return x*3+1; };\n", "int fn_7100000100(int a){ return H(a); }"),
        "destructor": ("struct S { int* p; ~S(){ *p = 3; } };\n", "void fn_7100000100(int* q){ S s{q}; }"),
        "out-of-line member": ("struct S { int a; int Get() const; };\nint S::Get() const { return a*3; }\n",
                               "int fn_7100000100(const S* s){ return s->Get(); }"),
        "conversion op": ("struct S { int a; operator int() const { return a*3; } };\n",
                          "int fn_7100000100(const S* s){ return *s; }"),
        "template class member": ("template<class T> struct S { T a; T Get() const { return a*3; } };\n",
                                  "int fn_7100000100(const S<int>* s){ return s->Get(); }"),
        "after the body": ("struct S;\nint Get(const S* s);\n",
                           "int fn_7100000100(const S* s){ return Get(s); }\nint Get(const S* s) { return 3; }"),
    }

    def test_every_form_of_using_code_of_its_file_withholds_the_exception(self):
        for k, (pre, fn) in self.MISSES.items():
            text = pre + fn + "\n"
            i = text.index("{", len(pre)) + 1
            depth, j = 1, i
            while depth:
                depth += {"{": 1, "}": -1}.get(text[j], 0)
                j += 1
            self.assertTrue(equiv_test.own_file_helpers(text, (i, j - 1)), k)

    def test_the_form_of_the_two_rows_kept_before_the_review_is_caught(self):
        # (src/game/GUI/CDisplayObject.cpp's form: a template specialised in the file, called with its argument)
        text = ("template <int N> static void SetX(float* p, float v);\n"
                "template <> void SetX<0>(float* p, float v) { p[0] = v; }\n"
                "void fn_71011cc65c(float* p, float v) { SetX<0>(p, v); }\n")
        self.assertEqual(equiv_test.own_file_helpers(text, self.span(text, "fn_71011cc65c")),
                         ["a function body (line 2)"])


class Carry(unittest.TestCase):
    """--carry keeps only rows whose verdict rules 14 cannot change."""

    def row(self, verdict, detail):
        return {"address": "0x10", "digest": "a3:x", "verdict": verdict, "rules": str(equiv_test.CARRY_FROM),
                "detail": detail}

    AGREE = equiv_test.STATICS_AGREE

    def test_what_is_carried(self):
        self.assertEqual((equiv_test.CARRY_FROM, equiv_test.CARRY_TO), (13, 14))
        self.assertTrue(equiv_test.carried(self.row("proved", "walk: ..."), self.AGREE))
        self.assertTrue(equiv_test.carried(self.row("tested", "8 inputs"), self.AGREE))
        self.assertTrue(equiv_test.carried(self.row("behaves", "5 of 5 mutants rejected; similarity 40%"), self.AGREE))
        self.assertTrue(equiv_test.carried(self.row("behaves", "rules D relaxed; 4 of 6 mutants rejected"), self.AGREE))

    def test_what_is_not(self):
        self.assertFalse(equiv_test.carried(self.row("proved", "walk: ..."), "static s does not start with ..."))
        self.assertFalse(equiv_test.carried(self.row("proved", "walk: ..."), None))   # (statics not checked)
        self.assertFalse(equiv_test.carried(self.row("behaves", "2 of 2 mutants rejected (a small body: ...)"),
                                            self.AGREE))
        self.assertFalse(equiv_test.carried(self.row("behaves", "rules D relaxed; 3 of 3 mutants rejected"),
                                            self.AGREE))
        self.assertFalse(equiv_test.carried(self.row("behaves", "no count"), self.AGREE))
        for rules in ("12", "14", "15"):
            self.assertFalse(equiv_test.carried(dict(self.row("proved", "walk: ..."), rules=rules), self.AGREE))

    def test_carry_refuses_any_other_rise(self):
        with mock.patch.object(equiv_test, "RULES", equiv_test.CARRY_TO + 1), mock.patch("builtins.print") as out, \
                mock.patch.object(equiv_test, "read_table", side_effect=AssertionError("read")):
            self.assertEqual(equiv_test.carry("2.1.0", True), 2)
        self.assertIn("must write its own predicate", out.call_args[0][0])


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
        self.assertIn("--seed $base:$PR_NUMBER", text)                      # (not the head commit)
        self.assertIn("pr-rows", text)
        self.assertIn(f"--budget {equiv_audit.PR_BUDGET:g} --limit {equiv_audit.PR_LIMIT:g}", text)
        self.assertIn("if ($env:CHANGES -ne 'success')", text)              # (unknown rows fail, not skip)
        step = text.index("- name: Verdicts this pull request adds or changes")
        self.assertNotIn("equiv_rows != ''", text[step:step + 300])         # (runs with no changed row too)

    def test_the_worst_case_fits_the_step_s_timeout(self):
        text = (Path(__file__).resolve().parents[2] / ".github" / "workflows" / "check-local.yml").read_text(
            encoding="utf-8")
        step = text[text.index("- name: Verdicts this pull request adds or changes"):]
        minutes = int(step.split("timeout-minutes:", 1)[1].split()[0])
        rows = equiv_audit.CAP + equiv_audit.SAMPLE
        worst = rows * (equiv_audit.PR_LIMIT + 2 * equiv_audit.PR_LIMIT) / 60
        self.assertLessEqual(worst + 10, minutes)                           # (10: pr-rows' build)
        self.assertLess(5 * equiv_audit.PR_BUDGET, equiv_audit.PR_LIMIT)    # (the cross-check stops first)


class PullRequestRows(unittest.TestCase):
    """R2-4, fail-closed (the review of #1163): past the cap the pull-request half fails; a row counts as unchanged
    only when its change is format-only and the restamp is verified on the code."""

    def test_format_only(self):
        b = dict(claim(1, digest="a2:x"), proof="", crosscheck="")
        self.assertTrue(equiv_audit.format_only(b, dict(b, digest="a3:y", proof="walk", crosscheck="pass")))
        self.assertTrue(equiv_audit.format_only(b, dict(b, proof="walk", crosscheck="pass")))
        self.assertFalse(equiv_audit.format_only(b, dict(b, digest="a2:z")))          # (same format: new code)
        self.assertFalse(equiv_audit.format_only(b, dict(b, digest="a3:y", detail="other")))
        self.assertFalse(equiv_audit.format_only(b, dict(b, digest="a3:y", rules="13")))
        self.assertFalse(equiv_audit.format_only(b, dict(b, digest="a3:y", verdict="tested")))
        self.assertFalse(equiv_audit.format_only(None, b))
        base = {1: b, 2: dict(claim(2), proof="", crosscheck="")}
        head = {1: dict(b, digest="a3:y"), 2: dict(base[2], detail="new")}
        self.assertEqual(equiv_audit.changed(base, head), ([2], [1]))

    HEAD = "0123456789abcdef0123456789abcdef01234567"

    def run_of(self, head=HEAD, conclusion="success", event="workflow_dispatch", job="success"):
        return {"databaseId": 7, "headSha": head, "event": event, "conclusion": conclusion,
                "jobs": [{"name": "check", "conclusion": "success"},
                         {"name": equiv_audit.REJUDGE_JOB, "conclusion": job}]}

    def test_the_label_counts_only_with_a_full_re_judge_of_the_head(self):
        ok = equiv_audit.over_cap_accepted
        self.assertTrue(ok(self.HEAD, True, [self.run_of()])[0])
        self.assertFalse(ok(self.HEAD, False, [self.run_of()])[0])                    # (no label)
        self.assertFalse(ok(self.HEAD, True, [])[0])                                  # (no run)
        other = "f" * 40
        self.assertFalse(ok(other, True, [self.run_of()])[0])                         # (a push after the label)
        self.assertFalse(ok(self.HEAD, True, [self.run_of(job="skipped")])[0])        # (`rejudge` not ticked)
        self.assertFalse(ok(self.HEAD, True, [self.run_of(job="failure")])[0])
        self.assertFalse(ok(self.HEAD, True, [self.run_of(conclusion="failure")])[0])
        self.assertFalse(ok(self.HEAD, True, [self.run_of(event="pull_request")])[0])
        self.assertFalse(ok(self.HEAD, True, [dict(self.run_of(), jobs=None)])[0])
        self.assertFalse(ok("", True, [self.run_of(head="")])[0])                    # (no head to tie it to)

    def pr_rows(self, changed, formats=None, verified=(), accepted=False, sample=(), runs=None):
        with tempfile.TemporaryDirectory() as tmp:
            t = Path(tmp)
            table = t / "eq.csv"
            equiv_test.write_table({a: claim(a) for a in range(1, 100)}, table)
            equiv_audit.write_addresses(t / "rows.txt", changed)
            (t / "formats.txt").write_text("".join(f"{a:#x} a2:old\n" for a in formats or ()), encoding="utf-8")
            equiv_audit.write_addresses(t / "sample.txt", list(sample))
            argv = ["equiv_audit.py", "pr-rows", "--version", "2.1.0", "--table", str(table), "--rows",
                    str(t / "rows.txt"), "--formats", str(t / "formats.txt"), "--sample", str(t / "sample.txt"),
                    "--out", str(t / "out.txt"), "--head", self.HEAD, "--repo", "o/r"] + \
                (["--over-cap-label"] if accepted else [])
            runs = [self.run_of()] if runs is None else runs
            with mock.patch("sys.argv", argv), mock.patch("builtins.print") as out, \
                    mock.patch.object(equiv_audit, "restamp_verified", lambda v, pairs, head: set(verified)), \
                    mock.patch.object(equiv_audit, "dispatch_runs", lambda repo, head, branch="": runs), \
                    mock.patch.object(equiv_audit, "older_head_clean",     # (no git here: an earlier commit refused)
                                      lambda *a: (False, "not an ancestor (test)")), \
                    mock.patch.object(equiv_audit, "same_inputs", lambda *a: (True, "same (test)")):
                rc = equiv_audit.main()
            got = sorted(equiv_audit.read_addresses([f"@{t / 'out.txt'}"])) if (t / "out.txt").is_file() else None
        return rc, got, " ".join(str(c[0][0]) for c in out.call_args_list if c[0])

    def test_at_the_cap_every_row_is_judged(self):
        rc, got, _ = self.pr_rows(list(range(1, 13)), sample=[50])
        self.assertEqual((rc, got), (0, list(range(1, 13)) + [50]))

    def test_past_the_cap_it_fails_and_samples_nothing(self):
        rc, got, said = self.pr_rows(list(range(1, 14)))
        self.assertEqual((rc, got), (1, None))
        self.assertIn("a full re-judge is required", said)
        self.assertIn(equiv_audit.OVER_CAP_LABEL, said)

    def test_with_the_label_past_the_cap_a_fixed_sample_is_still_judged(self):
        rc, got, _ = self.pr_rows(list(range(1, 30)), accepted=True)
        self.assertEqual((rc, len(got)), (0, equiv_audit.CAP))

    def test_with_the_label_but_no_re_judge_of_the_head_it_still_fails(self):
        rc, got, said = self.pr_rows(list(range(1, 30)), accepted=True, runs=[self.run_of(head="e" * 40)])
        self.assertEqual((rc, got), (1, None))
        self.assertIn("not accepted", said)
        rc, _, _ = self.pr_rows(list(range(1, 30)), accepted=True, runs=[self.run_of(job="skipped")])
        self.assertEqual(rc, 1)

    def test_the_workflow_ties_the_label_to_the_head(self):
        text = (Path(__file__).resolve().parents[2] / ".github" / "workflows" / "check-local.yml").read_text(
            encoding="utf-8")
        check = text[text.index("\n  check:"):text.index("\n  rejudge:")]
        self.assertIn("actions: read", check)
        # (granted by job, never to the whole workflow: the `changes` job has it too since 2026-12-15, for the record
        # of the pull request a push merged, friction audit A16)
        self.assertNotIn("actions: read", text[text.index("\npermissions:"):text.index("\njobs:")])
        granted, job = set(), None
        for ln in text[text.index("\njobs:"):].splitlines():
            m = re.fullmatch(r"  ([\w-]+):\s*", ln)
            if m:
                job = m.group(1)
            elif ln.strip() == "actions: read":
                granted.add(job)
        self.assertEqual(granted, {"changes", "check"})
        self.assertIn("--head $env:PR_HEAD --repo $env:REPO", check)
        self.assertIn("GH_TOKEN: ${{ github.token }}", check)
        self.assertNotIn("--over-cap-accepted", text)
        self.assertIn(f"name: {equiv_audit.REJUDGE_JOB}", text)

    def test_the_step_clears_its_inputs_and_writes_them_from_arrays(self):
        # Set-Content fed nothing leaves the file of the last run on the persistent runner (#1216 over #1218).
        text = (Path(__file__).resolve().parents[2] / ".github" / "workflows" / "check-local.yml").read_text(
            encoding="utf-8")
        check = text[text.index("\n  check:"):text.index("\n  rejudge:")]
        step = check[check.index("Verdicts this pull request adds or changes"):]
        self.assertIn("'changed.txt', 'formats.txt', 'sample.txt', 'rows.txt'", step)
        self.assertIn("Remove-Item -Force -ErrorAction SilentlyContinue", step)
        for name in ("changed", "formats", "sample"):
            self.assertRegex(step, rf"Set-Content [^\n]*{name}\.txt' -Value @\(")
        self.assertNotRegex(step, r"\| Set-Content")

    def test_the_over_cap_label_reaches_the_script_as_one_argument(self):
        # A bare `if` yielding one string is unrolled, and splatting a string passes its characters (#1216).
        import os
        import re
        import shutil
        import subprocess
        import sys
        text = (Path(__file__).resolve().parents[2] / ".github" / "workflows" / "check-local.yml").read_text(
            encoding="utf-8")
        check = text[text.index("\n  check:"):text.index("\n  rejudge:")]
        step = check[check.index("Verdicts this pull request adds or changes"):]
        line = re.search(r"^\s*(\$accept = [^\n]*)$", step, re.M).group(1)
        self.assertIn("@(if", line)
        ps = shutil.which("powershell.exe")
        if ps is None:
            self.skipTest("powershell.exe is not available")
        with tempfile.TemporaryDirectory() as tmp:
            # A native stub: a PowerShell function would bind a splatted string whole and hide the bug.
            stub = Path(tmp) / "stub.py"
            stub.write_text("import sys\nfor a in sys.argv[1:]:\n    print('arg=' + a)\n", encoding="ascii")
            script = Path(tmp) / "accept.ps1"
            script.write_text(
                f"$py = '{sys.executable}'\n" + line + f"\n& $py '{stub}' one @accept two\n", encoding="ascii")
            for accepted, want in (("true", ["arg=one", "arg=--over-cap-label", "arg=two"]),
                                   ("false", ["arg=one", "arg=two"])):
                env = dict(os.environ, ACCEPTED=accepted)
                done = subprocess.run([ps, "-NoProfile", "-NonInteractive", "-File", str(script)],
                                      capture_output=True, text=True, env=env)
                self.assertEqual(done.returncode, 0, done.stderr)
                self.assertEqual(done.stdout.split(), want)

    def test_format_only_counts_a_changed_proof_or_cross_check(self):
        b = dict(claim(1, digest="a2:x"), proof="walk", crosscheck="pass")
        self.assertTrue(equiv_audit.format_only(b, dict(b, digest="a3:y")))         # (the restamp alone)
        self.assertFalse(equiv_audit.format_only(b, dict(b, digest="a3:y", crosscheck="not completed (time)")))
        self.assertFalse(equiv_audit.format_only(b, dict(b, digest="a3:y", proof="symbolic")))
        self.assertFalse(equiv_audit.format_only(b, dict(b, proof="", crosscheck="")))
        half = dict(b, crosscheck="")
        self.assertFalse(equiv_audit.format_only(half, dict(half, crosscheck="pass")))   # (only both empty)
        empty = dict(b, proof="", crosscheck="")
        self.assertTrue(equiv_audit.format_only(empty, dict(b, digest="a3:y")))     # (the one-time fill)

    def test_an_unverified_restamp_counts_as_changed(self):
        rc, got, _ = self.pr_rows([1, 2], formats=list(range(10, 30)), verified=range(10, 30))
        self.assertEqual((rc, got), (0, [1, 2]))
        rc, got, _ = self.pr_rows([1, 2], formats=list(range(10, 30)), verified=range(10, 25))
        self.assertEqual((rc, got), (0, [1, 2, 25, 26, 27, 28, 29]))
        rc, _, _ = self.pr_rows([1, 2], formats=list(range(10, 30)), verified=())
        self.assertEqual(rc, 1)

    def test_restamp_verified_takes_only_an_older_format_of_today_s_code(self):
        f = SimpleNamespace(code=CODE, relocs={}, rodata=(), statics=())
        head = {1: claim(1, digest=equiv_test.digest_of(f)), 2: claim(2, digest=equiv_test.digest_of(f)),
                3: claim(3, digest="a3:forged")}
        pairs = {1: equiv_test.digest_a2(f), 2: "a2:" + "0" * 32, 3: equiv_test.digest_a2(f)}
        with mock.patch.object(equiv_test, "table_functions", lambda orig, rows, who: {a: [(None, f)] for a in rows}), \
                mock.patch.object(asmdiff, "Original", lambda v: None):
            self.assertEqual(equiv_audit.restamp_verified("2.1.0", pairs, head), {1})

    def test_a_function_stopped_at_the_limit_is_not_reproduced(self):
        # (since #1248: the time limit is TIMED OUT in both passes, never a disagreement, and run() decides what a
        # row still timed out means; the memory limit is still not reproduced, then a disagreement)
        table = {1: claim(1, "proved")}
        fresh = {1: {"address": "0x1", "verdict": "inconclusive", "limit": "time", "digest": "a3:x"}}
        self.assertEqual(equiv_audit.compare(table, fresh, [1])[0].outcome, "TIMED OUT")
        self.assertEqual(equiv_audit.compare(table, fresh, [1], final=True)[0].outcome, "TIMED OUT")
        fresh = {1: {"address": "0x1", "verdict": "inconclusive", "limit": "memory", "digest": "a3:x"}}
        self.assertEqual(equiv_audit.compare(table, fresh, [1])[0].outcome, "not reproduced")
        self.assertEqual(equiv_audit.compare(table, fresh, [1], final=True)[0].outcome, "DISAGREES")

    def test_the_limit_reaches_equiv_test_and_doubles_in_pass_2(self):
        calls = []
        with tempfile.TemporaryDirectory() as tmp:
            table = Path(tmp) / "eq.csv"
            equiv_test.write_table({0x10: claim(0x10, "behaves")}, table)

            def rejudge(version, only, work, json_path, budget, shard, python=None, limit=None):
                calls.append((budget, limit))
            with mock.patch.object(equiv_audit, "rejudge", rejudge), mock.patch("builtins.print"), \
                    mock.patch.object(equiv_audit, "missing_inputs", lambda version: []):
                equiv_audit.run("2.1.0", table, None, 1, Path(tmp) / "w", 40.0, 240.0)
        self.assertEqual(calls, [(40.0, 240.0), (80.0, 480.0)])


if __name__ == "__main__":
    unittest.main()
