"""tools/progress.py --quality: the name figures, generated code that reads as source, and data/family_reads.csv
(made-up sources, no game data); its default output and its memo."""
import contextlib
import io
import subprocess
import tempfile
import unittest
from pathlib import Path
from unittest import mock

from tools.tests import _path  # noqa: F401
import progress


def found(code: str) -> list[str]:
    return progress.placeholders(progress.code_only(code))


class Tokens(unittest.TestCase):
    def test_each_placeholder_form(self):
        self.assertEqual(found("fn_7100123456(); UnkStruct_0x40 a; p->field_0x18 = 1; x = unk_710b372d68; "
                               "y = p->unk_0x8; g_unk_7101d47108 = 0; p->vf_0x48(); q->vf_12();"),
                         ["fn_7100123456", "UnkStruct_0x40", "field_0x18", "unk_710b372d68", "unk_0x8",
                          "g_unk_7101d47108", "vf_0x48", "vf_12"])

    def test_names_that_are_not_placeholders(self):
        self.assertEqual(found("f(UnkNoArg()); Unknown u; refl_GetClass(); s.pad_0x8; field_0x18_count = 1; "
                               "vf_OnHit(); myfn_7100123456(); CUnkFoo c; DoFn_710012345a();"), [])

    def test_comments_strings_and_preprocessor_lines_do_not_count(self):
        self.assertEqual(found('#include "base/reflection/UnkClassGetters.h"\n'
                               "// calls fn_7100123456\n/* UnkStruct_0x40\n field_0x8 */\n"
                               'const char* s = "g_unk_7101d47108"; char c = \'x\';\nint ok;'), [])

    def test_loose_allows_references_to_other_functions_only(self):
        code = progress.code_only("fn_7100123456(a); atexit(fn_7100abcdef); p->vf_0x10(); UnkFoo::fn_7100fedcba(p); "
                                  "UnkBar(x); p->field_0x8; g_unk_7101d47108;")
        self.assertEqual(progress.placeholders(code, loose=True), ["UnkBar", "field_0x8", "g_unk_7101d47108"])


SOURCE = """\
#include "game/Thing.h"

// the original calls fn_7100000001 here
void CThing::Update(CActor* actor) {
    if (actor->IsAlive()) {
        fn_7100000002(actor);
    }
}

void CThing::Reset() { m_count = 0; }

u32 CThing::Count() const;

CThing::CThing(int n) : m_count{n}, m_owner(nullptr) { m_flags = 0; }

void CThing::Poke(CActor* actor) { actor->field_0x18 = 1; }

void fn_7100000003(CThing* self) { self->Reset(); }
"""


class Definitions(unittest.TestCase):
    def setUp(self):
        self.code = progress.code_only(SOURCE)

    def test_finds_multi_line_one_line_and_constructor_definitions(self):
        self.assertEqual(len(progress.definitions(self.code, "Update")), 1)
        self.assertIn("m_count = 0", progress.definitions(self.code, "Reset")[0][1])
        sig, body = progress.definitions(self.code, "CThing")[0]
        self.assertTrue(body.startswith("{ m_flags"))
        self.assertEqual(progress.definitions(self.code, "Count"), [])   # a declaration

    def test_loose_and_strict_on_the_function_s_own_text(self):
        self.assertEqual(progress.names_of(self.code, "CThing::Update"), (True, False, False))   # a placeholder callee
        self.assertEqual(progress.names_of(self.code, "CThing::Reset"), (True, True, False))
        self.assertEqual(progress.names_of(self.code, "CThing::Poke"), (False, False, False))    # a placeholder member
        self.assertEqual(progress.names_of(self.code, "fn_7100000003"), (False, False, False))   # its own name

    def test_by_file_when_the_definition_is_not_found(self):
        self.assertEqual(progress.names_of(self.code, "CThing::Missing"), (False, False, True))
        clean = progress.code_only("#define F(x) void x() {}\nF(Go)\n")
        self.assertEqual(progress.names_of(clean, "Go"), (True, True, True))

    def test_first_reason_loose_fails(self):
        code = progress.code_only(SOURCE + "void UnkHolder::Run() {}\nvoid Go(UnkArg* a) {}\n"
                                  "void Load(CThing* t) { g_unk_7101d47108 = t; }\n"
                                  "void Make() { UnkLocal x; }\nvoid Both(CThing* t) { t->field_0x8 = g_unk_7101d47108; }\n")
        reason = lambda n: progress.loose_reason(code, n)  # noqa: E731
        self.assertEqual(reason("fn_7100000003"), "own_name")
        self.assertEqual(reason("base::CClass::CClass<UnkRefl_fn_7100e7e428>"), "own_name")   # template arguments
        self.assertEqual(reason("UnkHolder::Run"), "own_class")
        self.assertEqual(reason("UnkHolder::~UnkHolder"), "own_class")   # named for its class
        self.assertEqual(reason("Go"), "signature_type")
        self.assertEqual(reason("CThing::Poke"), "member")
        self.assertEqual(reason("Both"), "member")                       # the first reason in the order
        self.assertEqual(reason("Load"), "global")
        self.assertEqual(reason("Make"), "body_type")
        self.assertIsNone(reason("CThing::Update"))                      # a placeholder callee is allowed

    def test_short_name(self):
        self.assertEqual(progress.short_name("bool base::C<int, ns::T>::Find(int) const"), "Find")
        self.assertEqual(progress.short_name("fn_7100000003"), "fn_7100000003")
        self.assertEqual(progress.short_name("CThing::~CThing"), "~CThing")


FAM = "reflection-declared"
KEY_A, KEY_B = "a" * 64, "b" * 64


def read(date: str = "2026-12-16", verdict: str = "pass", failed: str = "0", key: str = KEY_A,
         family: str = FAM, size: str = "20") -> dict:
    return {"family": family, "scope": "src/reflection/*.cpp", "generator_commit": "c0ffee000000", "date": date,
            "sample_size": size, "verdict": verdict, "reader": "r", "notes": "n", "failed": failed, "seed": "1",
            "key": key}


class FamilyReads(unittest.TestCase):
    """A read stands until its sub-family's text or membership changes (owner, 2026-12-15, the friction audit's
    2.8): family_states on the keys now."""

    def test_the_tracked_file_has_the_header_and_rows_that_read(self):
        lines = progress.FAMILY_READS.read_text(encoding="utf-8").splitlines()
        self.assertEqual(lines[0], ",".join(progress.FAMILY_COLUMNS))
        for row in progress.read_family_reads():
            self.assertTrue(row["family"] and row["scope"] and row["date"])
            self.assertIn(row["verdict"], ("pass", "fail"))
            self.assertTrue(row["sample_size"].isdigit())
            # every recorded read says how many functions failed, and the verdict agrees
            self.assertTrue(row["failed"].isdigit(), row["date"])
            self.assertEqual(row["verdict"] == "pass", int(row["failed"]) == 0, row["date"])

    def test_a_read_counts_while_its_key_is_the_family_s_key(self):
        st = progress.family_states([read()], {FAM: KEY_A})[FAM]
        self.assertEqual((st["state"], st["sampled"], st["failed"], st["key"]), ("passed", 20, 0, KEY_A))
        self.assertEqual(progress.read_state({**st, "date": st["date"]}),
                         "read and passed (2026-12-16: 0 of 20 failed), counted")
        st = progress.family_states([read()], {FAM: KEY_B})[FAM]
        self.assertEqual(st["state"], "changed")
        self.assertIn("generated text or membership changed since", st["detail"])
        self.assertIn("not counted", progress.read_state(st))

    def test_one_clean_read_of_20_is_enough(self):
        # the pooled bound of 2026-12-10 wanted two; a read now stands on its own
        self.assertEqual(progress.family_states([read()], {FAM: KEY_A})[FAM]["state"], "passed")

    def test_a_smaller_pass_counts_only_when_it_is_the_whole_family(self):
        # decision 8 replaced the pooled bound with one read of 20, not with one read of any size
        for size, whole, state in (("1", None, "short"), ("5", 13177, "short"), ("19", 20, "short"),
                                   ("5", 5, "passed"), ("20", 13177, "passed"), ("25", None, "passed")):
            sizes = None if whole is None else {FAM: whole}
            st = progress.family_states([read(size=size)], {FAM: KEY_A}, sizes)[FAM]
            self.assertEqual(st["state"], state, (size, whole))
        st = progress.family_states([read(size="1")], {FAM: KEY_A}, {FAM: 13177})[FAM]
        self.assertIn("a pass of 1 of its 13177 functions: a pass counts only on 20 or on all of them", st["detail"])
        self.assertIn("not counted", progress.read_state(st))
        # a smaller pass beside one of 20 of the same key: the read of 20 counts
        reads = [read(size="5"), read("2026-12-17")]
        self.assertEqual(progress.family_states(reads, {FAM: KEY_A}, {FAM: 30})[FAM]["state"], "passed")

    def test_any_fail_of_today_s_key_decides(self):
        # fail-closed: a later pass of the same key never hides a fail (check refuses the second read, but two read
        # pull requests can each pass it alone)
        for reads in ([read(verdict="fail", failed="1"), read("2026-12-17")],
                      [read(), read("2026-12-17", verdict="fail", failed="1")]):
            st = progress.family_states(reads, {FAM: KEY_A}, {FAM: 30})[FAM]
            self.assertEqual((st["state"], st["failed"]), ("failed", 1))

    def test_a_failed_read_stands_until_the_key_changes(self):
        reads = [read(verdict="fail", failed="2")]
        st = progress.family_states(reads, {FAM: KEY_A})[FAM]
        self.assertEqual((st["state"], st["failed"]), ("failed", 2))
        self.assertIn("not counted until its text or membership changes", progress.read_state(st))
        self.assertEqual(progress.family_states(reads, {FAM: KEY_B})[FAM]["state"], "changed")
        # the next key's read decides for it; the failed read still decides for its own key
        reads.append(read("2026-12-17", key=KEY_B))
        self.assertEqual(progress.family_states(reads, {FAM: KEY_B})[FAM]["state"], "passed")
        self.assertEqual(progress.family_states(reads, {FAM: KEY_A})[FAM]["state"], "failed")

    def test_history_counts_nothing(self):
        # a row with no key (the reads before 2026-12-15), a pending draw of the old columns, a whole directory
        old = read("2026-12-14", key="")
        st = progress.family_states([old], {FAM: KEY_A})[FAM]
        self.assertEqual(st["state"], "changed")
        self.assertIn("read before reads were keyed", st["detail"])
        self.assertEqual(progress.family_states([read(verdict="pending", failed="")], {FAM: KEY_A}), {})
        states, history = progress.split_states(progress.family_states(
            [read(family="reflection", key=""), read()], {FAM: KEY_A}))
        self.assertEqual((sorted(states), history), ([FAM], ["reflection"]))
        self.assertEqual(progress.family_states([], {FAM: KEY_A}), {})

    def test_the_sub_families_are_the_rule_s(self):
        import refl_families
        self.assertEqual(progress.subfamilies(), {s: "reflection" for s in refl_families.SUBFAMILIES})

    def test_keys_by_directory(self):
        rows = [("src/reflection/a.cpp", 0x10, "C::refl_Equals", FAM, "h" * 64),
                ("src/reflection/a.cpp", 0x20, "C::refl_Hash", "reflection-open", "i" * 64)]
        keys = progress.split_keys(rows)
        self.assertEqual(sorted(keys), [FAM, "reflection-open"])
        self.assertNotEqual(keys[FAM], keys["reflection-open"])
        self.assertEqual(progress.split_keys(rows[:1])[FAM], keys[FAM])   # another family's change: the same key


class Report(unittest.TestCase):
    """names_report over a made-up cache and tree. Its generated directory is one not read as sub-families (`tables`):
    a directory read as sub-families (`reflection`, progress.SPLIT) is in tools/tests/test_refl_families.py."""

    def test_rows(self):
        with tempfile.TemporaryDirectory() as d:
            root = Path(d)
            (root / "src" / "game").mkdir(parents=True)
            (root / "src" / "tables").mkdir(parents=True)
            (root / "src" / "game" / "Thing.cpp").write_text(SOURCE, encoding="utf-8")
            (root / "src" / "tables" / "Clean.cpp").write_text("// fn_7100000001\nvoid CA::refl_Get() {}\n",
                                                                     encoding="utf-8")
            (root / "src" / "tables" / "Dirty.cpp").write_text("void fn_7100000020() {}\n", encoding="utf-8")
            reads = root / "family_reads.csv"
            reads.write_text(",".join(progress.FAMILY_COLUMNS) + "\n", encoding="utf-8")
            rows = [{"address": f"{a:x}", "size": "16"} for a in range(0x10, 0x16)]
            rows[0].update(name="CThing::Update", name_source="rtti")
            rows[1].update(name="CThing::Reset", name_source="inferred")
            progress._CACHE_OBJECTS["test"] = [
                (Path("game/Thing.o.diff.json"), [{"address": 0x10, "name": "CThing::Update"},
                                                  {"address": 0x11, "name": "CThing::Reset"},
                                                  {"address": 0x12, "name": "CThing::Poke"}]),
                (Path("tables/Clean.o.diff.json"), [{"address": 0x13, "name": "CA::refl_Get"},
                                                        {"address": 0x13, "name": "CA::refl_Get"}]),
                (Path("tables/Dirty.o.diff.json"), [{"address": 0x14, "name": "fn_7100000020"},
                                                        {"address": 0x15, "name": "fn_7100000021"}])]
            qa = {0x10: ("complete", False), 0x11: ("complete", False), 0x12: ("complete", False),
                  0x13: ("match_generated", False), 0x14: ("match_generated", False), 0x15: ("unproven", False)}
            old = progress.ROOT
            progress.ROOT = root
            try:
                n = progress.names_report("test", rows, qa, reads)
                # a read of a directory not read as sub-families: history, it counts nothing
                reads.write_text(",".join(progress.FAMILY_COLUMNS) + "\nrefl,src/tables/Clean.cpp,abc,2026-11-23,"
                                 "40,pass,reader,,0,,\n", encoding="utf-8")
                after = progress.names_report("test", rows, qa, reads)
            finally:
                progress.ROOT = old
                del progress._CACHE_OBJECTS["test"]
        self.assertEqual(n["loose"], {"functions": 2, "bytes": 32})
        self.assertEqual(n["strict"], {"functions": 1, "bytes": 16})
        self.assertEqual(n["generated"]["tables"]["matching"]["functions"], 2)
        self.assertEqual(n["generated"]["tables"]["clean"], {"functions": 1, "bytes": 16})
        self.assertEqual(n["read_passed"]["functions"], 0)
        self.assertEqual(after["read_history"], ["refl"])
        for k in n:
            if k != "read_history":
                self.assertEqual((k, after[k]), (k, n[k]))
        self.assertEqual(n["named_sourced"], {"functions": 1, "bytes": 16})
        self.assertEqual(n["named_inferred"], {"functions": 1, "bytes": 16})
        self.assertEqual(n["named_unlisted"]["functions"], 0)
        self.assertEqual(progress.named(n), {"functions": 2, "bytes": 32})
        q = {k: {"functions": 0, "bytes": 0} for k in progress.QUALITIES}
        q["complete"] = {"functions": 2, "bytes": 32}
        self.assertEqual(progress.headline(q, after), {"functions": 2, "bytes": 32})
        self.assertIn("matched, clean code **8.33%** (2 functions;",
                      progress.quality_line(q, {"bytes": 384}, after))
        line = progress.names_line(n, q, {"bytes": 384})
        self.assertTrue(line.startswith("Names, whole binary"))
        self.assertIn("named **8.33%** (2 functions) = own name from a source 4.17% (1) + own name inferred 4.17% (1)",
                      line)
        self.assertNotIn("readable and matching", line.lower())
        self.assertIn("Names are a floor a tool can see, not a reading.", line)
        self.assertIn("**8.33%** (2 functions) = from a source 4.17% (1) + inferred 4.17% (1)",
                      progress.named_line(n, {"bytes": 384}))
        self.assertIn("generated, clean, not yet read 4.17% (1); generated, counted by the same checks 0.00% (0); "
                      "generated, read and passed 0.00% (0).", line)

    def test_documented_unknowns(self):
        """A member data/documented_unknowns.csv lists for its class is not a placeholder (owner, 2026-12-05), and
        the loose functions that touch one are their own figure; the same name elsewhere still fails. Made-up
        table."""
        code = ("using ns::CVar;\n"
                "void CThing::Set(CVar* v) {\n    v->field_0xa9 = true;\n}\n"
                "void CThing::Other(COther* o) {\n    o->field_0xa9 = true;\n}\n"
                "void CThing::Plain(int x) {\n    x = 1;\n}\n")
        table = {"ns::CVar": frozenset({"field_0xa9"})}
        here = "src/game/Thing.cpp"
        uses = {("ns::CVar", "field_0xa9"): frozenset({here})}   # the variable use's file, acknowledged
        with tempfile.TemporaryDirectory() as d, mock.patch.object(progress.documented_unknowns, "_DEFAULT", table), \
                mock.patch.object(progress.documented_unknowns, "_DEFAULT_USES", uses):
            root = Path(d)
            (root / "src" / "game").mkdir(parents=True)
            (root / "src" / "game" / "Thing.cpp").write_text(code, encoding="utf-8")
            rows = [{"address": f"{a:x}", "size": "16", "name": n, "name_source": "inferred"}
                    for a, n in ((0x10, "CThing::Set"), (0x11, "CThing::Other"), (0x12, "CThing::Plain"))]
            progress._CACHE_OBJECTS["doc"] = [(Path("game/Thing.o.diff.json"), [
                {"address": 0x10, "name": "CThing::Set"}, {"address": 0x11, "name": "CThing::Other"},
                {"address": 0x12, "name": "CThing::Plain"}])]
            qa = {a: ("complete", False) for a in (0x10, 0x11, 0x12)}
            old = progress.ROOT
            progress.ROOT = root
            try:
                n = progress.names_report("doc", rows, qa, root / "none.csv")
                s = progress.code_only(code)
                self.assertEqual(progress.names_of(s, "CThing::Set", here), (True, True, False))
                self.assertEqual(progress.names_of(s, "CThing::Other", here), (False, False, False))
                self.assertEqual(progress.loose_reason(s, "CThing::Other", here), "member")
                # the file's using-declaration ties it: the rule runs on the whole file, not the definition alone
                self.assertEqual(progress.documented_of(s, "CThing::Set", here), ["ns::CVar::field_0xa9"])
                self.assertEqual(progress.documented_of(s, "CThing::Plain", here), [])
                # not found: nothing counted, rather than the whole file's
                self.assertEqual(progress.documented_of(s, "CThing::Missing", here), [])
                # a use through a variable in a file the row does not acknowledge (or no file) stays a placeholder
                self.assertEqual(progress.names_of(s, "CThing::Set", "src/game/Other.cpp"), (False, False, False))
                self.assertEqual(progress.names_of(s, "CThing::Set"), (False, False, False))
                self.assertEqual(progress.loose_reason(s, "CThing::Set", "src/game/Other.cpp"), "member")
            finally:
                progress.ROOT = old
                del progress._CACHE_OBJECTS["doc"]
        self.assertEqual(n["loose"], {"functions": 2, "bytes": 32})
        self.assertEqual(n["documented"], {"functions": 1, "bytes": 16})
        self.assertIn("names loose touching a documented unknown 4.17% (1).", progress.named_line(n, {"bytes": 384}))
        q = {k: {"functions": 0, "bytes": 0} for k in progress.QUALITIES}
        self.assertIn("touching a documented unknown 4.17%, 1)", progress.names_line(n, q, {"bytes": 384}))
        # without the row the member is a placeholder again
        s = progress.code_only(code)
        self.assertEqual(progress.names_of(s, "CThing::Set"), (False, False, False))

    def test_name_tiers(self):
        self.assertEqual(progress.name_tier({"name": "CThing::Update", "name_source": "reflection"}), "named_sourced")
        self.assertEqual(progress.name_tier({"name": "nn::os::Lock", "name_source": "library"}), "named_sourced")
        self.assertEqual(progress.name_tier({"name": "CStrId_Construct", "name_source": "inferred"}), "named_inferred")
        # the source spells a real name, the function list does not: shown apart, not counted as named
        self.assertEqual(progress.name_tier({"name": "fn_7100000010", "name_source": "unknown"}), "named_unlisted")
        self.assertEqual(progress.name_tier({"name": "fn_7100000010", "name_source": "inferred"}), "named_unlisted")
        self.assertEqual(progress.name_tier({"name": "CThing::Reset", "name_source": "unknown"}), "named_unlisted")

    def test_handoff_writes_the_line_and_keeps_it_when_not_computed(self):
        overall = {"functions": 1, "bytes": 100, "matching_bytes_pct": 1.0, "usable_bytes_pct": 1.0,
                   "by_status": {s: {"functions": 0, "bytes": 0} for s in progress.STATUSES}}
        with tempfile.TemporaryDirectory() as d:
            p = Path(d) / "HANDOFF.md"
            p.write_text(f"top\n{progress.BEGIN}\nold\n{progress.END}\nbottom\n", encoding="utf-8")
            progress.update_handoff(p, overall, None, "Completeness, whole binary x", None,
                                    "Names, whole binary y")
            progress.update_handoff(p, overall, None)
            text = p.read_text(encoding="utf-8")
            self.assertIn("\nCompleteness, whole binary x\n\nNames, whole binary y\n", text)
            # a names line written before 2026-11-23 is kept too, until a run with the cache replaces it
            p.write_text(f"top\n{progress.BEGIN}\nReadable and matching, whole binary z\n{progress.END}\n",
                         encoding="utf-8")
            progress.update_handoff(p, overall, None)
            self.assertIn("\nReadable and matching, whole binary z\n", p.read_text(encoding="utf-8"))


ROWS = [{"address": "7100000000", "size": "100", "status": "O", "subsystem": "game", "name": "a", "name_source": "rtti"},
        {"address": "7100000100", "size": "50", "status": "m", "subsystem": "game", "name": "b", "name_source": "rtti"},
        {"address": "7100000200", "size": "30", "status": "U", "subsystem": "gui?", "name": "c", "name_source": "rtti"},
        {"address": "7100000300", "size": "20", "status": "M", "subsystem": "gui", "name": "d", "name_source": "rtti"},
        {"address": "7100000400", "size": "10", "status": "L", "subsystem": "nn", "name": "e", "name_source": "library"}]


class DefaultOutput(unittest.TestCase):
    """The default output leads with done, the headline and U left (owner, 2026-12-15, the friction audit's 2.10);
    the rest is behind flags."""

    def run_main(self, *argv: str) -> str:
        out = io.StringIO()
        with tempfile.TemporaryDirectory() as d, \
                mock.patch("sys.argv", ["progress.py", "--version", "9.9.9", *argv]), \
                mock.patch.object(progress, "ROOT", Path(d)), \
                mock.patch.object(progress, "load", return_value=ROWS), \
                mock.patch.object(progress, "verified_addresses", return_value=frozenset({0x7100000100})), \
                mock.patch.object(progress, "tested_addresses", return_value=frozenset()), \
                mock.patch.object(progress, "functional_addresses", return_value=frozenset()), \
                mock.patch.object(progress, "VERIFIED", frozenset()), mock.patch.object(progress, "TESTED", frozenset()), \
                mock.patch.object(progress, "FUNCTIONAL", frozenset()), \
                mock.patch.object(progress, "CROSSCHECK_APART", {}), \
                mock.patch("equiv_test.crosscheck_apart", return_value={}), contextlib.redirect_stdout(out):
            self.assertEqual(progress.main(), 0)
        return out.getvalue()

    def test_the_default_output(self):
        lines = self.run_main().splitlines()
        self.assertEqual(len(lines), 5, lines)
        self.assertTrue(lines[0].startswith("main: 5 functions; 1 library (L, excluded); 4 counted, 200 bytes"))
        self.assertEqual(lines[1], "done (O, or m proved equivalent): 75.0000% of code (2 functions)")
        self.assertEqual(lines[2], "headline: not computed (no check.py cache for 9.9.9: run tools/check.py --version "
                                   "9.9.9)")
        self.assertIn("read and right", lines[3])
        self.assertEqual(lines[4], "U left (not decompiled): 1 functions, 30 bytes, 15.0000% of code")

    def test_the_rest_behind_flags(self):
        out = self.run_main("--no-headline")
        self.assertIn("headline: not computed (--no-headline)", out)
        self.assertNotIn("matching (O):", out)
        self.assertNotIn("| Subsystem |", out)
        out = self.run_main("--status", "--no-headline")
        self.assertIn("matching (O): 1 functions, 50.0000% of code; usable (O+m): 75.0000%", out)
        self.assertIn("| `U` not decompiled | 1 | 30 |", out)
        self.assertNotIn("| Subsystem |", out)
        out = self.run_main("--subsystems", "--top", "1")
        self.assertIn("| Subsystem | Functions | Bytes | O | m+M+W |", out)
        self.assertIn("| game | 2 | 150 | 1 | 1 |", out)
        self.assertNotIn("| gui |", out)
        # `--top N` alone (the form before 2026-12-15) still asks for the table
        self.assertEqual(self.run_main("--top", "1", "--no-headline"), self.run_main("--subsystems", "--top", "1",
                                                                                      "--no-headline"))
        self.assertIn("| gui |", self.run_main("--subsystems", "--no-headline"))   # 15 rows by default

    def test_run_as_a_script_it_is_the_progress_the_tools_it_imports_see(self):
        # refl_families imports progress: run as __main__, it must find this run's module (its FRESH, its memo
        # digest), not import a second copy whose --fresh stays off
        import runpy
        import sys
        out = io.StringIO()
        with mock.patch.dict(sys.modules), mock.patch("sys.argv", ["progress.py", "--help"]), \
                contextlib.redirect_stdout(out):
            sys.modules.pop("progress", None)
            with self.assertRaises(SystemExit):
                runpy.run_path(progress.__file__, run_name="__main__")
            ran = sys.modules["progress"]
            self.assertIsNot(ran, progress)
            self.assertEqual(ran.__name__, "__main__")
            self.assertTrue(hasattr(ran, "FRESH"))
        self.assertIn("--fresh", out.getvalue())

    def test_summary_lines_with_a_headline(self):
        overall = progress.tally([r for r in ROWS if r["status"] != "L"], verified=frozenset(), tested=frozenset())
        lines = progress.summary_lines(overall, {"functions": 1, "bytes": 50})
        self.assertEqual(lines[0], "done (O, or m proved equivalent): 50.0000% of code (1 functions)")
        self.assertTrue(lines[1].startswith("headline (matched, clean code: "))
        self.assertTrue(lines[1].endswith("25.0000% of code (1 functions)"))


class Memo(unittest.TestCase):
    """The memo of the expensive figures: read back on an unchanged tree, computed again when any input changes
    (package 11 of the friction audit)."""

    def setUp(self):
        self.tmp = tempfile.TemporaryDirectory()
        self.addCleanup(self.tmp.cleanup)
        self.root = Path(self.tmp.name)
        self.calls = 0
        progress._DIGESTS.clear()
        self.addCleanup(progress._DIGESTS.clear)

    def git(self, *args: str) -> None:
        subprocess.run(["git", "-c", "user.name=t", "-c", "user.email=t@t", *args], cwd=self.root, check=True,
                       capture_output=True)

    def compute(self):
        self.calls += 1
        return {"n": self.calls, "list": [1, (2, 3)]}

    def memo(self, label: str = "t"):
        progress._DIGESTS.clear()   # a new run
        return progress.memoised("9.9.9", label, self.compute, root=self.root)

    def test_read_back_until_an_input_changes(self):
        self.git("init", "-q")
        (self.root / ".gitignore").write_text("build/\n", encoding="utf-8")
        (self.root / "src").mkdir()
        (self.root / "src" / "a.cpp").write_text("int a;\n", encoding="utf-8")
        self.git("add", ".")
        self.git("commit", "-q", "-m", "one")
        first = self.memo()
        self.assertEqual(first, {"n": 1, "list": [1, [2, 3]]})   # as JSON has it, both ways
        self.assertEqual(self.memo(), first)
        self.assertEqual(self.calls, 1)
        self.assertEqual(self.memo("other")["n"], 2)   # another label is another value
        # a tracked file edited, then committed (the index's content hash); an untracked file
        (self.root / "src" / "a.cpp").write_text("int a = 1;\n", encoding="utf-8")
        self.assertEqual(self.memo()["n"], 3)
        self.assertEqual(self.memo()["n"], 3)
        self.git("commit", "-q", "-am", "two")
        self.assertEqual(self.memo()["n"], 4)
        (self.root / "src" / "b.cpp").write_text("int b;\n", encoding="utf-8")
        self.assertEqual(self.memo()["n"], 5)
        # check.py's cached diff of a source this tree has, though build/ is ignored
        cache = self.root / "build" / "check" / "9.9.9"
        cache.mkdir(parents=True)
        (cache / "a.o.diff.json").write_text('{"entries": []}', encoding="utf-8")
        self.assertEqual(self.memo()["n"], 6)
        (cache / "a.o.diff.json").write_text('{"entries": [{}]}', encoding="utf-8")
        self.assertEqual(self.memo()["n"], 7)
        (cache / "gone.o.diff.json").write_text("{}", encoding="utf-8")   # no source here: not read, not keyed
        self.assertEqual(self.memo()["n"], 7)
        # --fresh computes again
        with mock.patch.object(progress, "FRESH", True):
            self.assertEqual(self.memo()["n"], 8)
        self.assertEqual(self.memo()["n"], 8)

    def test_no_memo_outside_git_and_a_bounded_folder(self):
        self.assertIsNone(progress.inputs_digest("9.9.9", self.root))
        self.assertEqual([self.memo()["n"], self.memo()["n"]], [1, 2])
        self.git("init", "-q")
        (self.root / "f").write_text("x", encoding="utf-8")
        with mock.patch.object(progress, "MEMO_KEEP", 2):
            for label in ("a", "b", "c"):
                self.memo(label)
        self.assertEqual(len(list((self.root / "build" / "progress_memo" / "9.9.9").glob("*.json"))), 2)


if __name__ == "__main__":
    unittest.main()
