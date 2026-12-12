"""tools/progress.py --quality: the name figures, generated code that reads as source, and data/family_reads.csv
(made-up sources, no game data)."""
import tempfile
import unittest
from pathlib import Path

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


CURRENT = lambda row: ("current", "")  # noqa: E731
CHANGED = lambda row: ("changed", f"tools/gen_reflection.py changed since {row['generator_commit']}")  # noqa: E731


class FamilyReads(unittest.TestCase):
    def write(self, root: Path, rows: list[str]) -> Path:
        p = root / "family_reads.csv"
        p.write_text(",".join(progress.FAMILY_COLUMNS) + "\n" + "".join(r + "\n" for r in rows), encoding="utf-8")
        return p

    def test_the_tracked_file_has_the_header_and_rows_that_read(self):
        lines = progress.FAMILY_READS.read_text(encoding="utf-8").splitlines()
        self.assertEqual(lines[0], ",".join(progress.FAMILY_COLUMNS))
        for row in progress.read_family_reads():
            self.assertTrue(row["family"] and row["scope"] and row["date"])
            self.assertIn(row["verdict"], ("pass", "fail", "pending"))
            self.assertTrue(row["sample_size"].isdigit())
            # every recorded read says how many functions failed, and the verdict agrees
            if row["verdict"] != "pending":
                self.assertTrue(row["failed"].isdigit(), row["date"])
                self.assertEqual(row["verdict"] == "pass", int(row["failed"]) == 0, row["date"])

    def test_upper_bound_clopper_pearson(self):
        # one-sided 95%: 0 of n is 1 - 0.05 ** (1/n); the review's 5 of 160 is 6.5%
        self.assertAlmostEqual(progress.upper_bound(0, 20), 1 - 0.05 ** (1 / 20), places=6)
        self.assertAlmostEqual(progress.upper_bound(0, 40), 0.0722, places=4)
        self.assertAlmostEqual(progress.upper_bound(5, 160), 0.0646, places=4)
        self.assertAlmostEqual(progress.upper_bound(1, 20), 0.2161, places=4)
        self.assertEqual(progress.upper_bound(None, 20), 1.0)
        self.assertEqual(progress.upper_bound(0, 0), 1.0)
        self.assertEqual(progress.upper_bound(20, 20), 1.0)
        # the owner's 10% (2026-12-10): with no failure it needs 29 functions, so one clean read of 20 is not enough
        # and two are
        self.assertEqual(progress.READ_THRESHOLD, 0.10)
        self.assertGreater(progress.upper_bound(0, 20), progress.READ_THRESHOLD)
        self.assertGreater(progress.upper_bound(0, 28), progress.READ_THRESHOLD)
        self.assertLessEqual(progress.upper_bound(0, 29), progress.READ_THRESHOLD)
        self.assertLessEqual(progress.upper_bound(0, 40), progress.READ_THRESHOLD)

    def test_reads_of_a_release_are_pooled_up_to_the_first_failed_one(self):
        row = lambda date, size, verdict, failed="": {  # noqa: E731
            "family": "lifted", "scope": "src/lifted/*", "generator_commit": "abc", "date": date,
            "sample_size": str(size), "verdict": verdict, "failed": failed}
        p = progress.pooled([row("1", 20, "pass", "0"), row("2", 20, "pass"), row("3", 20, "pending"),
                             row("4", 20, "fail", "1"), row("5", 20, "pass", "0")])
        self.assertEqual([r["date"] for r in p["counted"]], ["1", "2", "4"])
        self.assertEqual([(r["date"], why) for r, why in p["uncounted"]],
                         [("3", "drawn, not recorded yet"), ("5", "after a failed read of the same release")])
        self.assertEqual((p["sampled"], p["failed"]), (60, 1))
        self.assertAlmostEqual(p["bound"], progress.upper_bound(1, 60))
        # a fail that does not record its count bounds nothing
        self.assertEqual(progress.pooled([row("1", 20, "fail")])["bound"], 1.0)
        # family_states: three clean reads of the current release pass, a re-read after a fail does not save it
        reads = [row("1", 20, "pass", "0"), row("2", 20, "fail", "3"), row("3", 20, "pass", "0")]
        st = progress.family_states(reads, state=CURRENT)["lifted"]
        self.assertEqual((st["state"], st["sampled"], st["failed"], st["reads"], st["date"]),
                         ("failed", 40, 3, 2, "2"))
        clean = [row(str(i), 20, "pass", "0") for i in range(3)]
        st = progress.family_states(clean, state=CURRENT)["lifted"]
        self.assertEqual((st["state"], st["sampled"]), ("passed", 60))
        # reads of an earlier release do not pool with the current one's
        older = {**row("0", 20, "fail", "9"), "generator_commit": "old"}
        st = progress.family_states([older, *clean], state=lambda r: (
            ("changed", "x") if r["generator_commit"] == "old" else ("current", "")))["lifted"]
        self.assertEqual((st["state"], st["sampled"]), ("passed", 60))
        # a pending draw alone is no read
        self.assertEqual(progress.family_states([row("1", 20, "pending")], state=CURRENT), {})
        # the review's two cases: [pass 0/20, fail 1/20] fails (1 of 40, bound 11.3%), and so does [fail 1/20, pass
        # 0/20] (the pass after the fail does not count); main's rule (the latest read decides) failed the first too
        for reads in ([row("1", 20, "pass", "0"), row("2", 20, "fail", "1")],
                      [row("1", 20, "fail", "1"), row("2", 20, "pass", "0")]):
            st = progress.family_states(reads, state=CURRENT)["lifted"]
            self.assertEqual(st["state"], "failed", [r["verdict"] for r in reads])
        self.assertAlmostEqual(progress.upper_bound(1, 40), 0.1130, places=3)
        # one clean read of 20 (13.9%) is not enough at 10%, and says so rather than calling the read failed
        st = progress.family_states([row("1", 20, "pass", "0")], state=CURRENT)["lifted"]
        self.assertEqual(st["state"], "failed")
        self.assertTrue(progress.read_state(st).startswith("read, none failed, too few sampled (1 read"))
        # every read passed but the bound is above the threshold (0 of 10 bounds the share at 25.9%): failed
        self.assertEqual(progress.family_states([row("1", 10, "pass", "0")], state=CURRENT)["lifted"]["state"],
                         "failed")

    def test_a_cleared_failed_read_restarts_the_pool(self):
        # owner, 2026-12-12: a failed read whose cause file changed is cleared; it stays recorded, and it and the reads
        # before it leave the pool, so the release needs its usual two clean reads after it
        row = lambda date, verdict, failed, cause="": {  # noqa: E731
            "family": "lifted", "scope": "src/lifted/*", "generator_commit": "abc", "date": date,
            "sample_size": "20", "verdict": verdict, "failed": failed, "cause": cause}
        moved = lambda r: ["include/x.h"] if "include/x.h" in progress.cause_paths(r) else []  # noqa: E731
        reads = [row("1", "pass", "0"), row("2", "fail", "1", "include/x.h"), row("3", "pass", "0")]
        p = progress.pooled(reads, moved)
        self.assertEqual([r["date"] for r in p["counted"]], ["3"])
        self.assertEqual([(r["date"], why) for r, why in p["uncounted"]],
                         [("1", "before a cleared failed read of the same release"),
                          ("2", "a failed read cleared: include/x.h changed since abc")])
        self.assertEqual([(r["date"], files) for r, files in p["cleared"]], [("2", ["include/x.h"])])
        self.assertEqual((p["sampled"], p["failed"]), (20, 0))
        # one clean read after it is too few; two pass
        st = progress.family_states(reads, state=CURRENT, cleared=moved)["lifted"]
        self.assertEqual((st["state"], st["sampled"], st["reads"], st["cleared"]),
                         ("failed", 20, 1, [("2", ["include/x.h"])]))
        self.assertIn("the failed read of 2 cleared (include/x.h changed)", progress.pool_text(st))
        st = progress.family_states([*reads, row("4", "pass", "0")], state=CURRENT, cleared=moved)["lifted"]
        self.assertEqual((st["state"], st["sampled"], st["failed"]), ("passed", 40, 0))
        # no read since it: the family is "cleared", waiting for a new read
        st = progress.family_states(reads[:2], state=CURRENT, cleared=moved)["lifted"]
        self.assertEqual((st["state"], st["date"], st["sampled"]), ("cleared", "2", 0))
        self.assertIn("include/x.h changed since abc", st["detail"])
        self.assertTrue(st["detail"].endswith("a new read of this release counts"))   # no failed functions recorded
        # with them recorded, the detail names them: the new read re-judges them first (tools/family_read.py)
        named = [reads[0], {**reads[1], "failed_functions": "C1::refl_Equals | C2::refl_Hash"}]
        st = progress.family_states(named, state=CURRENT, cleared=moved)["lifted"]
        self.assertIn("a new read of this release counts, and passes only if it re-judges first, and passes, the "
                      "failed functions C1::refl_Equals, C2::refl_Hash", st["detail"])
        self.assertTrue(progress.read_state(st).startswith("read and failed, cleared, not counted until a new read"))
        # the cause unchanged (or changed and taken back): the fail stands, and nothing after it counts
        st = progress.family_states(reads, state=CURRENT, cleared=lambda r: [])["lifted"]
        self.assertEqual((st["state"], st["sampled"], st["failed"]), ("failed", 40, 1))
        # a fail with no cause keeps the old rule (cause_changed gives nothing for it; asks nothing of git)
        st = progress.family_states([row("1", "fail", "1"), row("2", "pass", "0")], state=CURRENT)["lifted"]
        self.assertEqual((st["state"], st["failed"]), ("failed", 1))
        # a cleared read after a fail that stands clears nothing: the first fail still counts
        later = [row("1", "fail", "1", "include/y.h"), row("2", "fail", "1", "include/x.h"), row("3", "pass", "0")]
        p = progress.pooled(later, moved)
        self.assertEqual(([r["date"] for r in p["counted"]], p["cleared"]), (["1"], []))

    def test_the_release_includes_the_generators_data(self):
        import sys
        sys.path.insert(0, str(progress.ROOT / "tools" / "tests"))
        from test_decomp_paths import data_files
        self.assertEqual(set(progress.GENERATOR_DATA), set(progress.GENERATORS))
        for d, gens in progress.GENERATORS.items():
            named = {f for g in gens for f in data_files(progress.ROOT / g)
                     if not f.startswith("data/functions/") and f != "data/family_reads.csv"}
            self.assertEqual(sorted(named - set(progress.GENERATOR_DATA[d])), [], d)
            for f in progress.GENERATOR_DATA[d]:
                self.assertTrue((progress.ROOT / f).is_file(), f)
        self.assertIn("data/class_members.csv", progress.release_paths({"family": "reflection-declared",
                                                                         "scope": "src/reflection/*.cpp"}))

    def test_the_release_includes_the_modules_the_reflection_generators_import(self):
        # every module of tools/ (or tools/recon/, tools/dread/) that gen_reflection.py or gen_classes.py imports,
        # at the top or inside a function, shapes their output, so it is part of the release
        # (GENERATOR_IMPORTS), with the data files those modules name
        import ast
        import sys
        sys.path.insert(0, str(progress.ROOT / "tools" / "tests"))
        from test_decomp_paths import data_files
        tools = progress.ROOT / "tools"
        listed = set(progress.GENERATORS["reflection"]) | set(progress.GENERATOR_IMPORTS["reflection"])
        modules = set()
        for gen in ("gen_reflection.py", "gen_classes.py"):
            for node in ast.walk(ast.parse((tools / gen).read_text(encoding="utf-8"))):
                names = ([a.name for a in node.names] if isinstance(node, ast.Import)
                         else [node.module] if isinstance(node, ast.ImportFrom) and node.module and not node.level
                         else [])
                for name in names:
                    rel = name.replace(".", "/") + ".py"
                    found = [f"tools/{d}{rel}" for d in ("", "recon/") if (tools / d / rel).is_file()]
                    if found:
                        self.assertIn(found[0], listed, f"{gen} imports {name}")
                        modules.add(found[0])
        self.assertIn("tools/refl_attrs.py", modules)
        named = {f for m in modules for f in data_files(progress.ROOT / m)
                 if not f.startswith("data/functions/") and f != "data/family_reads.csv"}
        self.assertEqual(sorted(named - listed - set(progress.GENERATOR_DATA["reflection"])), [])
        for f in progress.GENERATOR_IMPORTS["reflection"]:
            self.assertTrue((progress.ROOT / f).is_file(), f)
        # the release a row is about lists them; a seed drawn before they joined is derived without them
        row = {"family": "reflection-declared", "scope": "src/reflection/*.cpp"}
        self.assertIn("tools/refl_attrs.py", progress.release_paths(row))
        self.assertNotIn("tools/refl_attrs.py", progress.release_paths(row, imports=False))

    def test_a_failed_read_of_the_release_fails_the_family(self):
        # counted rows with their counts: lifted's 1 failed of 80 bounds the share at 5.8%, under the threshold, and
        # still fails, because one of its reads failed (never looser than the latest read alone); the others' two
        # clean reads of 20 pass
        with tempfile.TemporaryDirectory() as d:
            root = Path(d)
            (root / "list.txt").write_text("# sampled\nsrc/tables/a.cpp\n0x7100000010\n", encoding="utf-8")
            p = self.write(root, [
                "reflection,src/reflection/*,abc123,2026-11-20,20,pass,reader,,0,1",
                "reflection,src/reflection/*,abc123,2026-11-20,20,pass,reader,,0,11",
                "lifted,src/lifted/*,abc123,2026-11-20,20,pass,reader,,0,2",
                "lifted,src/lifted/*,abc123,2026-11-20,20,pass,reader,,0,21",
                "lifted,src/lifted/*,abc123,2026-11-20,20,pass,reader,,0,22",
                "lifted,src/lifted/*,abc123,2026-11-21,20,fail,reader,one reads as machine code,1,3",
                "tables,list.txt,abc123,2026-11-21,20,pass,reader,,0,4",
                "tables,list.txt,abc123,2026-11-21,20,pass,reader,,0,41"])
            reads = progress.read_family_reads(p)
            states = progress.family_states(reads, root, CURRENT)
            scopes = progress.passed_scopes(reads, root, CURRENT)
        self.assertLess(states["lifted"]["bound"], progress.READ_THRESHOLD)
        self.assertEqual((states["lifted"]["state"], states["lifted"]["sampled"], states["lifted"]["failed"]),
                         ("failed", 80, 1))
        self.assertTrue(progress.covered(scopes, "src/reflection/x/y.cpp", 1))
        self.assertFalse(progress.covered(scopes, "src/lifted/z.cpp", 1))             # one of its reads failed
        self.assertTrue(progress.covered(scopes, "src/tables/a.cpp", 1))
        self.assertTrue(progress.covered(scopes, "src/tables/b.cpp", 0x7100000010))   # by address
        self.assertFalse(progress.covered(scopes, "src/tables/b.cpp", 0x7100000011))

    def test_no_reads_cover_nothing(self):
        self.assertEqual(progress.passed_scopes([]), [])

    def test_a_pass_counts_only_while_its_generator_is_unchanged(self):
        reads = [{"family": "lifted", "scope": "src/lifted/*", "generator_commit": "abc123", "date": "2026-11-20",
                  "sample_size": "40", "verdict": "pass"},
                 {"family": "reflection", "scope": "src/reflection/*", "generator_commit": "def456",
                  "date": "2026-11-21", "sample_size": "20", "verdict": "fail"}]
        states = progress.family_states(reads, state=CHANGED)
        self.assertEqual(states["lifted"]["state"], "changed")
        self.assertEqual(states["reflection"]["state"], "failed")     # a fail asks nothing of git
        self.assertEqual(progress.passed_scopes(reads, state=CHANGED), [])
        self.assertEqual(progress.passed_scopes(reads, state=CURRENT), [(["src/lifted/*"], set())])

    def test_the_family_s_generator(self):
        row = lambda fam, scope: {"family": fam, "scope": scope}  # noqa: E731
        self.assertEqual(progress.family_dir(row("reflection", "list.txt")), "reflection")
        self.assertEqual(progress.family_dir(row("refl", "src/reflection_types/*.cpp")), "reflection_types")
        self.assertIsNone(progress.family_dir(row("refl", "list.txt")))
        self.assertIsNone(progress.family_dir(row("game", "src/game/*.cpp")))
        self.assertEqual(set(progress.GENERATORS), progress.GENERATED_DIRS)
        for gens in progress.GENERATORS.values():
            for g in gens:
                self.assertTrue((progress.ROOT / g).is_file(), g)

    def test_generator_state_asks_git_what_differs_since(self):
        calls = []

        def git(*args, changed="", known=True):
            calls.append(args)
            if args[0] == "rev-parse":
                return (0, "x") if known else (1, "")
            return 0, changed
        row = {"family": "lifted", "scope": "src/lifted/*", "generator_commit": "abc123"}
        self.assertEqual(progress.generator_state(row, git=git), ("current", ""))
        self.assertEqual(calls[-1], ("diff", "--no-renames", "--name-only", "abc123", "HEAD", "--",
                                     "tools/gen_lift.py"))
        self.assertEqual(progress.generator_state(row, git=lambda *a: git(*a, changed="tools/gen_lift.py")),
                         ("changed", "tools/gen_lift.py changed since abc123"))
        # the data a generator reads is part of the release
        refl = {"family": "reflection-declared", "scope": "src/reflection/*.cpp", "generator_commit": "abc123"}
        progress.generator_state(refl, git=git)
        self.assertIn("data/reflection_fields.csv", calls[-1])
        self.assertEqual(progress.generator_state(refl, git=lambda *a: git(*a, changed="data/class_members.csv")),
                         ("changed", "data/class_members.csv changed since abc123"))
        st, why = progress.generator_state(row, git=lambda *a: git(*a, known=False))
        self.assertEqual((st, why), ("unchecked", "generator commit abc123 is not in this clone"))
        self.assertEqual(progress.generator_state({**row, "generator_commit": ""}, git=git)[0], "unchecked")
        self.assertEqual(progress.generator_state({"family": "x", "scope": "x.txt", "generator_commit": "abc"},
                                                  git=git), ("unchecked", "no generator known for this family"))

    def test_generator_state_on_this_repository(self):
        head = progress._git("rev-parse", "HEAD")
        if head[0] != 0:
            self.skipTest("no git here")
        row = {"family": "lifted", "scope": "src/lifted/*", "generator_commit": head[1][:12]}
        self.assertEqual(progress.generator_state(row), ("current", ""))


class Report(unittest.TestCase):
    """names_report over a made-up cache and tree. Its generated directory is one read whole (`tables`): a
    directory read as sub-families (`reflection`, progress.SPLIT) is in tools/tests/test_refl_families.py."""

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
                reads.write_text(",".join(progress.FAMILY_COLUMNS) + "\nrefl,src/tables/Clean.cpp,abc,2026-11-23,"
                                 "40,pass,reader,\n", encoding="utf-8")   # 0 of 40: 7.2%, under 10%
                passed = progress.names_report("test", rows, qa, reads, CURRENT)
                changed = progress.names_report("test", rows, qa, reads, CHANGED)
                reads.write_text(",".join(progress.FAMILY_COLUMNS) + "\nrefl,src/tables/Clean.cpp,abc,2026-11-23,"
                                 "20,pass,reader,\nrefl,src/tables/*.cpp,def,2026-11-24,12,fail,reader,\n",
                                 encoding="utf-8")
                failed = progress.names_report("test", rows, qa, reads, CURRENT)
            finally:
                progress.ROOT = old
                del progress._CACHE_OBJECTS["test"]
        self.assertEqual(n["loose"], {"functions": 2, "bytes": 32})
        self.assertEqual(n["strict"], {"functions": 1, "bytes": 16})
        self.assertEqual(n["generated"]["tables"]["matching"]["functions"], 2)
        self.assertEqual(n["generated"]["tables"]["clean"], {"functions": 1, "bytes": 16})
        self.assertEqual(n["read_passed"]["functions"], 0)
        self.assertEqual(passed["read_passed"], {"functions": 1, "bytes": 16})
        self.assertEqual(passed["generated"]["tables"]["clean"]["functions"], 0)
        # a pass whose generator changed since: its own row, not counted, not "not yet read" either
        self.assertEqual(changed["read_passed"]["functions"], 0)
        self.assertEqual(changed["generated"]["tables"]["clean"]["functions"], 0)
        self.assertEqual(changed["read_stale"]["refl"]["functions"], 1)
        self.assertEqual(changed["read_stale"]["refl"]["state"], "changed")
        # the family's later read failed: its own row with the pooled reads (the pass of 20 and the fail of 12, whose
        # count is not recorded), out of "not yet read"
        self.assertEqual(failed["read_passed"]["functions"], 0)
        self.assertEqual(failed["generated"]["tables"]["clean"]["functions"], 0)
        self.assertEqual({k: failed["read_failed"]["refl"][k] for k in ("functions", "bytes", "date", "sample_size",
                                                                         "reads", "bound")},
                         {"functions": 1, "bytes": 16, "date": "2026-11-24", "sample_size": "32", "reads": 2,
                          "bound": 1.0})
        self.assertEqual(failed["read_stale"], {})
        # every other figure is the one the report gave before
        for k in n:
            if k not in ("generated", "read_failed", "read_stale", "read_passed", "read_passed_families"):
                self.assertEqual((k, failed[k]), (k, n[k]))
                self.assertEqual((k, changed[k]), (k, n[k]))
        self.assertEqual(failed["generated"]["tables"]["matching"], n["generated"]["tables"]["matching"])
        self.assertEqual(n["named_sourced"], {"functions": 1, "bytes": 16})
        self.assertEqual(n["named_inferred"], {"functions": 1, "bytes": 16})
        self.assertEqual(n["named_unlisted"]["functions"], 0)
        self.assertEqual(progress.named(n), {"functions": 2, "bytes": 32})
        q = {k: {"functions": 0, "bytes": 0} for k in progress.QUALITIES}
        q["complete"] = {"functions": 2, "bytes": 32}
        self.assertEqual(progress.headline(q, passed), {"functions": 3, "bytes": 48})
        self.assertIn("matching and clean in form **12.50%** (3 functions;",
                      progress.quality_line(q, {"bytes": 384}, passed))
        line = progress.names_line(passed, q, {"bytes": 384})
        self.assertTrue(line.startswith("Names, whole binary"))
        self.assertIn("named **8.33%** (2 functions) = own name from a source 4.17% (1) + own name inferred 4.17% (1)",
                      line)
        self.assertNotIn("readable and matching", line.lower())
        self.assertIn("Names are a floor a tool can see, not a reading.", line)
        self.assertIn("**8.33%** (2 functions) = from a source 4.17% (1) + inferred 4.17% (1)",
                      progress.named_line(passed, {"bytes": 384}))
        self.assertIn("generated, clean, not yet read 0.00% (0); generated, read and failed (refl, 2026-11-24: ? of 32 "
                      "failed over 2 reads, 95% upper bound 100.0% against 10%) 4.17% (1); "
                      "generated, read and passed 0.00% (0).", progress.names_line(failed, q, {"bytes": 384}))
        self.assertIn("generated, read and passed 4.17% (1; refl, 2026-11-23: 0 of 40 failed over 1 read, 95% upper "
                      "bound 7.2% against 10%)", progress.names_line(passed, q, {"bytes": 384}))
        self.assertIn("read and passed, not counted (refl: tools/gen_reflection.py changed since abc) 4.17% (1).",
                      progress.names_line(changed, q, {"bytes": 384}))
        self.assertEqual(progress.headline(q, changed), progress.headline(q, n))

    def test_documented_unknowns(self):
        """A member data/documented_unknowns.csv lists for its class is not a placeholder (owner, 2026-12-05), and
        the loose functions that touch one are their own figure; the same name elsewhere still fails. Made-up
        table."""
        from unittest import mock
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


if __name__ == "__main__":
    unittest.main()
