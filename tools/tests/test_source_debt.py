"""tools/source_debt.py: what counts as source debt, and the report against a base (and --enforce) in temporary
repositories."""

import contextlib
import io
import subprocess
import tempfile
import unittest
from pathlib import Path
from unittest import mock

from tools.tests import _path  # noqa: F401
import source_debt as sd


def names(text: str) -> dict[str, int]:
    return dict(sd.type_definitions(text))


class TypeDefinitionsTest(unittest.TestCase):
    def test_a_definition_with_a_body_counts_a_declaration_does_not(self):
        self.assertEqual(names("struct UnkFoo;\nstruct UnkFoo {\n    u32 a;\n};\nUnkFoo* p;\n"), {"UnkFoo": 1})

    def test_every_kind_of_definition(self):
        src = ("struct alignas(8) UnkA { u64 x; };\n"
               "struct __attribute__((packed)) UnkB {\n    u8 y;\n};\n"
               "class UnkC final : public Base<int, 2> {\n};\n"
               "union UnkD\n{\n    u32 a;\n    f32 b;\n};\n"
               "enum class UnkE : u8 { A, B };\n"
               "template <class T> struct UnkF {};\n"
               "template <> struct UnkF<int> {};\n"
               "template <class T> struct UnkF<T*> {};\n"
               "template <> struct base::UnkDtorTraits<Tag> { static void Run(); };\n"
               "namespace game { struct UnkG { int z; }; }\n"
               "struct game::UnkH { int w; };\n"
               "using UnkI = base::CStrId;\n"
               "template <class T> using UnkJ = T*;\n"
               "typedef u32 UnkK;\n"
               "typedef u8 UnkL[16];\n"
               "typedef void (*UnkM)(void*, int);\n"
               "typedef UnkA* __attribute__((aligned(4))) UnkN;\n")
        self.assertEqual(names(src), {"UnkA": 1, "UnkB": 1, "UnkC": 1, "UnkD": 1, "UnkE": 1, "UnkF": 1, "UnkG": 1,
                                      "UnkH": 1, "UnkI": 1, "UnkJ": 1, "UnkK": 1, "UnkL": 1, "UnkM": 1, "UnkN": 1})

    def test_real_names_uses_comments_and_strings_do_not_count(self):
        src = ("struct CActor { UnkFoo* foo; };\n"
               "// struct UnkOld { int a; };\n"
               "/* struct UnkOlder {\n   int b;\n}; */\n"
               "const char* s = \"struct UnkText { }\";\n"
               "typedef UnkFoo CReal;\n"
               "using CAlias = UnkFoo;\n"
               "UnkFoo make() { return UnkFoo{}; }\n"
               "void f(struct UnkFoo* p) { if (p) { } }\n"
               "static_cast<UnkFoo*>(nullptr);\n"
               "struct UnkOuter::Inner { int c; };\n")
        self.assertEqual(names(src), {})

    def test_unknown_and_lower_case_names_are_not_placeholders(self):
        self.assertEqual(names("struct Unknown { int a; };\nstruct Unknot {};\nstruct Unk_1 {};\nstruct Unk2 {};\n"),
                         {"Unk_1": 1, "Unk2": 1})

    def test_a_digit_separator_is_not_a_character_literal(self):
        src = "constexpr u32 kBig = 1'000'000;\nstruct UnkAfter { int a; };\nu64 m = 0xFFFF'FFFF; struct UnkB {};\n"
        self.assertEqual(names(src), {"UnkAfter": 1, "UnkB": 1})
        self.assertEqual(names("char c = 'x'; struct UnkC {};\nauto w = u8'y'; struct UnkD {};\n"),
                         {"UnkC": 1, "UnkD": 1})
        self.assertEqual(names("char q = '\\''; struct UnkE {};\n"), {"UnkE": 1})

    def test_if_0_blocks_do_not_count_their_else_does(self):
        src = ("#if 0\nstruct UnkDead { int a; };\n#if FOO\nstruct UnkDeadToo {};\n#else\nstruct UnkDead3 {};\n"
               "#endif\n#else\nstruct UnkLive { int b; };\n#endif\n"
               "#if 0 // old\nstruct UnkOld {};\n#elif BAR\nstruct UnkElif {};\n#endif\n"
               "#if 1\nstruct UnkOne {};\n#endif\n#ifdef X\nstruct UnkX {};\n#endif\n")
        self.assertEqual(names(src), {"UnkLive": 1, "UnkElif": 1, "UnkOne": 1, "UnkX": 1})

    def test_a_file_defining_one_name_twice_counts_twice(self):
        self.assertEqual(names("#if A\nstruct UnkFoo { int a; };\n#else\nstruct UnkFoo { long a; };\n#endif\n"),
                         {"UnkFoo": 2})


class NamesOfPathsTest(unittest.TestCase):
    def test_address_files(self):
        for p, want in (("fn_7100331700.cpp", True), ("fn_71003317.h", True), ("CClass_Invoke_l095774.cpp", False),
                        ("UnkStruct_7100fe1050.h", False), ("fn_helpers.cpp", False)):
            self.assertEqual(bool(sd.ADDRESS_FILE.match(p)), want, p)

    def test_address_dirs(self):
        self.assertEqual(sd.address_dirs("src/game_s1/UnkUnit168/fn_7100000000.cpp"), ["src/game_s1"])
        self.assertEqual(sd.address_dirs("include/game_s2/x.h"), ["include/game_s2"])
        self.assertEqual(sd.address_dirs("src/game/7100abc000/x.cpp"), ["src/game/7100abc000"])
        self.assertEqual(sd.address_dirs("drafts/game_s1/UnkTU3/fn_7100000000.cpp"), ["src/game_s1"])
        for p in ("src/game_aca57c/a.cpp", "src/game_71001e2acc/a.cpp", "src/game_lo/a.cpp", "src/game_hi/a.cpp"):
            self.assertEqual(len(sd.address_dirs(p)), 1, p)
        for p in ("src/game/UnkColorFade1159/a.cpp", "src/game/UnkTU1036/a.cpp", "src/game/CModel3D/a.cpp",
                  "src/game/deadbeefcafe/a.cpp", "src/game_s1.cpp"):
            self.assertEqual(sd.address_dirs(p), [], p)

    def test_generated_sources(self):
        self.assertTrue(sd.generated("src/reflection/x.cpp"))
        self.assertTrue(sd.generated("include/reflected/x.h"))
        self.assertTrue(sd.generated("include/base/reflection/UnkClassGetters.h"))
        self.assertFalse(sd.generated("src/game/x.cpp"))
        self.assertFalse(sd.generated("src/reflection.cpp"))


FUNCTIONS = "address,size,name,name_source,subsystem,status\n"


class RatchetTest(unittest.TestCase):
    """A base commit on `main`, a branch from it, and tools/source_debt.py run as CI runs it (a report) and with
    --enforce (a gate)."""

    def setUp(self):
        self._tmp = tempfile.TemporaryDirectory()
        self.root = Path(self._tmp.name)
        figure = mock.patch.object(sd, "TRAILING_PER_MATCH", 5.0)   # the tests' own trailing figure
        figure.start()
        self.addCleanup(figure.stop)
        self.git("init", "-q", "-b", "main")
        self.write("src/game/CFoo/CFoo.cpp", "struct UnkA { int a; };\nvoid f(UnkA*) {}\n")
        self.write("src/game_s1/fn_7100000000.cpp", "void fn_7100000000() {}\n")
        self.write("src/reflection/r.cpp", "struct UnkGen { int g; };\n")
        self.write("include/game/CBar.h", "struct CBar { int b; };\n")
        self.write("drafts/game/CFoo/fn_7100000200.cpp", "struct UnkDraft { int d; };\nvoid fn_7100000200() {}\n")
        self.statuses({"0x7100000000": "O", "0x7100000100": "U", "0x7100000200": "U", "0x7100000300": "U"})
        self.commit("base")
        self.git("checkout", "-q", "-b", "topic")

    def tearDown(self):
        self._tmp.cleanup()

    def git(self, *args: str) -> str:
        return subprocess.run(["git", "-c", "user.name=t", "-c", "user.email=t@example.com", "-c", "core.hooksPath=",
                               *args], cwd=self.root, check=True, capture_output=True, text=True).stdout

    def write(self, rel: str, text: str) -> None:
        p = self.root / rel
        p.parent.mkdir(parents=True, exist_ok=True)
        p.write_text(text, encoding="utf-8")

    def statuses(self, table: dict[str, str]) -> None:
        self.write("data/functions/main_00.csv",
                   FUNCTIONS + "".join(f"{a},4,fn_{a[2:]},auto,game,{st}\n" for a, st in table.items()))

    def proved(self, *addresses: str) -> None:
        """data/equivalence.csv with a `proved` row for each address (and a `tested` one that grants nothing)."""
        self.write("data/equivalence.csv", "address,digest,verdict,rules,detail,proof,crosscheck\n"
                   + "".join(f"{a},a3:00,proved,13,,,\n" for a in addresses) + "0x7100000300,a3:00,tested,13,,,\n")

    def commit(self, msg: str) -> None:
        self.git("add", "-A")
        self.git("commit", "-q", "-m", msg)

    def run_tool(self, *args: str) -> tuple[int, str]:
        out = io.StringIO()
        with mock.patch.object(sd, "ROOT", self.root), contextlib.redirect_stdout(out), \
                contextlib.redirect_stderr(out):
            code = sd.main(list(args))
        return code, out.getvalue()

    def ratchet(self, commit: bool = True) -> tuple[int, str]:
        """--base main --enforce (the gate); the plain report must exit 0 on the same tree."""
        if commit:
            self.commit("change")
        code, out = self.run_tool("--base", "main")
        self.assertEqual(code, 0, out)
        self.assertIn("REPORT source debt against main", out)
        return self.run_tool("--base", "main", "--enforce")

    def test_counts_of_the_base(self):
        code, out = self.run_tool()
        self.assertEqual(code, 0)
        self.assertIn("| placeholder-types | 2 | 1 |", out)   # UnkA and the draft's UnkDraft; UnkGen generated
        self.assertIn("| address-files | 2 | 0 |", out)
        self.assertIn("| address-dirs | 1 | 0 |", out)

    def test_bad_argument_warns_in_report_mode_and_fails_under_enforce(self):
        for bad in (("--bogus",), ("--list", "bogus")):
            code, out = self.run_tool(*bad)
            self.assertEqual(code, 0, out)
            self.assertIn("WARNING source_debt", out)
        with self.assertRaises(SystemExit) as cm:
            self.run_tool("--base", "main", "--enforce", "--bogus")
        self.assertEqual(cm.exception.code, 2)

    def test_unchanged_passes(self):
        code, out = self.run_tool("--base", "main", "--enforce")
        self.assertEqual(code, 0, out)
        self.assertIn("PASS source debt", out)

    def test_the_report_exits_0_on_growth_and_says_where(self):
        self.write("src/game/CFoo/CFoo_Update.cpp", "struct UnkB { int b; };\n")
        self.write("src/game/CFoo/fn_7100000100.cpp", "void fn_7100000100() {}\n")
        self.commit("grow")
        code, out = self.run_tool("--base", "main")
        self.assertEqual(code, 0, out)
        self.assertIn("GREW placeholder-types: 2 hand-written at main", out)
        self.assertIn("src/game/CFoo/CFoo_Update.cpp: +UnkB", out)
        self.assertIn("placeholder-types +1, address-files +1, address-dirs +0", out)
        self.assertIn("a report, not a gate", out)
        self.assertIn("WOULD FAIL source debt: new address-named files in src/ or include/ (1): "
                      "src/game/CFoo/fn_7100000100.cpp", out)
        self.assertNotIn("\nFAIL", out)

    def test_enforce_needs_a_base(self):
        with self.assertRaises(SystemExit):
            self.run_tool("--enforce")

    def test_a_new_placeholder_type_is_refused(self):
        self.write("src/game/CFoo/CFoo_Update.cpp", "struct UnkB { int b; };\n")
        code, out = self.ratchet()
        self.assertEqual(code, 1, out)
        self.assertIn("GREW placeholder-types: 2 hand-written at main", out)
        self.assertIn("src/game/CFoo/CFoo_Update.cpp: +UnkB", out)

    def test_a_specialisation_of_a_template_is_not_a_new_type(self):
        self.write("include/game/CBar.h", "struct CBar { int b; };\ntemplate <> struct UnkA<CBar> { int s; };\n")
        code, out = self.ratchet()
        self.assertEqual(code, 0, out)

    def test_another_files_local_view_of_a_known_placeholder_is_refused(self):
        self.write("src/game/CFoo/CFoo_Update.cpp", "struct UnkA { int a; int b; };\n")
        code, out = self.ratchet()
        self.assertEqual(code, 1, out)
        self.assertIn("src/game/CFoo/CFoo_Update.cpp: +UnkA", out)

    def test_a_new_address_named_file_is_refused(self):
        self.write("src/game/CFoo/fn_7100000100.cpp", "void fn_7100000100() {}\n")
        code, out = self.ratchet()
        self.assertEqual(code, 1, out)
        self.assertIn("GREW address-files", out)
        self.assertIn("  + src/game/CFoo/fn_7100000100.cpp", out)

    def test_a_new_address_named_directory_is_refused(self):
        self.write("src/game_s9/CFoo_Init.cpp", "void Init() {}\n")
        code, out = self.ratchet()
        self.assertEqual(code, 1, out)
        self.assertIn("GREW address-dirs", out)
        self.assertIn("  + src/game_s9", out)

    def test_a_new_draft_is_reported_and_passes_the_gate(self):
        self.write("drafts/game_s9/UnkTU3/fn_7100000300.cpp", "struct UnkView { int v; };\n")
        code, out = self.ratchet()
        self.assertEqual(code, 0, out)
        self.assertIn("placeholder-types +1, address-files +1, address-dirs +1", out)

    def test_a_promotion_changes_nothing_and_counts_as_a_new_function(self):
        self.git("mv", "drafts/game/CFoo/fn_7100000200.cpp", "src/game/CFoo/fn_7100000200.cpp")
        self.statuses({"0x7100000000": "O", "0x7100000100": "U", "0x7100000200": "O", "0x7100000300": "U"})
        code, out = self.ratchet()
        self.assertEqual(code, 0, out)
        self.assertIn("placeholder-types +0, address-files +0, address-dirs +0", out)
        self.assertIn("1 functions newly done", out)

    def test_a_draft_promoted_into_an_address_slice_changes_nothing(self):
        self.write("drafts/game_s1/fn_7100000300.cpp", "void fn_7100000300() {}\n")
        self.commit("draft")
        self.git("branch", "-f", "main", "HEAD")
        self.git("mv", "drafts/game_s1/fn_7100000300.cpp", "src/game_s1/fn_7100000300.cpp")
        self.statuses({"0x7100000000": "O", "0x7100000100": "U", "0x7100000200": "U", "0x7100000300": "O"})
        code, out = self.ratchet()
        self.assertEqual(code, 0, out)
        self.assertIn("address-dirs +0", out)

    def test_growth_per_newly_done_function(self):
        # Two matches land, one bringing two local views; a function already done does not count again.
        self.write("src/game/CFoo/CFoo_Update.cpp", "struct UnkB { int b; };\nstruct UnkC { int c; };\n")
        self.statuses({"0x7100000000": "O", "0x7100000100": "O", "0x7100000200": "U", "0x7100000300": "M",
                       "0x7100000400": "m"})
        code, out = self.ratchet()
        self.assertEqual(code, 0, out)   # a pull request that matches is never failed for its placeholders
        self.assertIn("3 functions newly done, placeholder-types change in the whole tree / new functions +0.67", out)
        self.assertIn("1 newly matched or verified", out)   # the `m` has no proved row
        self.assertIn("| placeholder-types | 2 | 4 | +2 | +0.67 |", out)

    def test_the_figure_per_function_only_with_new_functions_and_whole_tree(self):
        # A pull request that joins two views beside one new function reads -1.00: a whole-tree change.
        self.write("src/game/CFoo/CFoo.cpp", "void f(void*) {}\n")
        self.statuses({"0x7100000000": "O", "0x7100000100": "O", "0x7100000200": "U", "0x7100000300": "U"})
        code, out = self.ratchet()
        self.assertEqual(code, 0, out)
        self.assertIn("| placeholder-types | 2 | 1 | -1 | -1.00 |", out)
        self.statuses({"0x7100000000": "O", "0x7100000100": "U", "0x7100000200": "U", "0x7100000300": "U"})
        code, out = self.ratchet()
        self.assertIn("| placeholder-types | 2 | 1 | -1 | - |", out)
        self.assertIn("no function newly done", out)
        self.assertNotIn("/ new functions -", out)

    def test_an_error_in_the_report_is_a_warning_and_exit_0(self):
        self.write("data/functions/main_00.csv", FUNCTIONS + "0x7100000100,4,fn,auto,game,O\n")
        self.commit("change")
        with mock.patch.object(sd, "newly_done", side_effect=ValueError("bad row")):
            code, out = self.run_tool("--base", "main")
        self.assertEqual(code, 0, out)
        self.assertIn("WARNING source_debt: ValueError: bad row", out)
        self.assertNotIn("Traceback", out)

    def test_an_error_after_the_counting_is_caught_too(self):
        for target in ("compare", "table"):
            with self.subTest(target), mock.patch.object(sd, target, side_effect=KeyError("boom")):
                code, out = self.run_tool("--base", "main")
            self.assertEqual(code, 0, out)
            self.assertIn("WARNING source_debt: KeyError: 'boom'", out)
        code, out = self.run_tool("--base", "main", "--summary", str(self.root / "no" / "such" / "dir" / "s.md"))
        self.assertEqual(code, 0, out)
        self.assertIn("WARNING source_debt: FileNotFoundError", out)

    def test_an_error_under_enforce_is_a_message_and_exit_2(self):
        for target in ("newly_done", "compare"):
            with self.subTest(target), mock.patch.object(sd, target, side_effect=ValueError("bad row")):
                code, out = self.run_tool("--base", "main", "--enforce")
            self.assertEqual(code, 2, out)
            self.assertIn("source debt: ValueError: bad row", out)
            self.assertNotIn("WARNING", out)
            self.assertNotIn("Traceback", out)

    def test_generated_sources_are_their_own_figure_outside_the_gate(self):
        self.write("src/reflection/r2.cpp", "struct UnkGen2 { int g; };\n")
        code, out = self.ratchet()
        self.assertEqual(code, 0, out)
        self.assertIn("generated placeholder-types +1", out)
        self.assertIn("| placeholder-types | 2 | 2 | +0 | - | 2 | +1 |", out)

    def test_kinds_do_not_pay_for_each_other(self):
        self.write("src/game/CFoo/CFoo.cpp", "void f(void*) {}\n")
        self.write("src/game/CFoo/fn_7100000100.cpp", "void fn_7100000100() {}\n")
        code, out = self.ratchet()
        self.assertEqual(code, 1, out)
        self.assertIn("placeholder-types -1, address-files +1", out)

    def test_shrinking_passes(self):
        self.write("src/game/CFoo/CFoo.cpp", "struct CFooState { int a; };\nvoid f(CFooState*) {}\n")
        self.git("rm", "-q", "src/game_s1/fn_7100000000.cpp")
        self.write("src/game/CFoo/CFoo_Run.cpp", "void Run() {}\n")
        code, out = self.ratchet()
        self.assertEqual(code, 0, out)
        self.assertIn("placeholder-types -1, address-files -1, address-dirs -1", out)

    def test_renames_and_moves_pass(self):
        # A file out of an address slice into its unit, a placeholder from a source into a header, a directory renamed.
        self.git("mv", "src/game_s1/fn_7100000000.cpp", "src/game/CFoo/fn_7100000000.cpp")
        self.write("include/game/UnkA.h", "struct UnkA { int a; };\n")
        self.write("src/game/CFoo/CFoo.cpp", "#include \"game/UnkA.h\"\nvoid f(UnkA*) {}\n")
        self.git("mv", "src/game/CFoo", "src/game/CFooUnit")
        code, out = self.ratchet()
        self.assertEqual(code, 0, out)
        self.assertIn("placeholder-types +0, address-files +0, address-dirs -1", out)

    def test_an_address_directory_renamed_passes_and_a_second_one_does_not(self):
        self.git("mv", "src/game_s1", "src/game_s2")
        code, out = self.ratchet()
        self.assertEqual(code, 0, out)
        self.write("src/game_s2/CFoo_Init.cpp", "void Init() {}\n")
        code, out = self.ratchet()
        self.assertEqual(code, 0, out)   # a file added to an address directory that is there already
        self.write("src/game_s3/x.cpp", "int x;\n")
        code, out = self.ratchet()
        self.assertEqual(code, 1, out)

    def test_the_working_tree_counts_untracked_and_non_ascii_files(self):
        self.write("src/game/CFoo/Ünk.cpp", "struct UnkB { int b; };\n")
        code, out = self.ratchet(commit=False)
        self.assertEqual(code, 1, out)
        self.assertIn("src/game/CFoo/Ünk.cpp: +UnkB", out)

    def test_head_revision(self):
        self.write("src/game/CFoo/CFoo_Update.cpp", "struct UnkB { int b; };\n")
        self.commit("grow")
        self.write("src/game/CFoo/CFoo_Update.cpp", "struct CFooB { int b; };\n")   # not committed
        self.assertEqual(self.run_tool("--base", "main", "--enforce")[0], 0)
        self.assertEqual(self.run_tool("--base", "main", "--head", "HEAD", "--enforce")[0], 1)

    def test_compared_with_the_merge_base_not_the_base_tip(self):
        # main drops a placeholder after the branch left it; the branch did nothing. Against main's tip the branch
        # would read as growth; against the merge base it is unchanged.
        self.git("checkout", "-q", "main")
        self.write("src/game/CFoo/CFoo.cpp", "struct CFooA { int a; };\n")
        self.commit("main shrinks")
        self.git("checkout", "-q", "topic")
        self.write("src/game/CFoo/CFoo_Run.cpp", "void Run() {}\n")
        code, out = self.ratchet()
        self.assertEqual(code, 0, out)

    def test_a_revision_git_cannot_read_stops_the_run(self):
        code, out = self.run_tool("--base", "no-such-branch")
        self.assertEqual(code, 0, out)   # the report: a warning
        self.assertIn("WARNING source_debt: no commit no-such-branch", out)
        code, out = self.run_tool("--base", "no-such-branch", "--enforce")
        self.assertEqual(code, 2, out)
        self.assertIn("source debt: no commit no-such-branch", out)

    def test_summary_and_list(self):
        summary = self.root / "summary.md"
        code, out = self.run_tool("--base", "main", "--summary", str(summary), "--list", "placeholder-types")
        self.assertEqual(code, 0, out)
        self.assertIn("src/game/CFoo/CFoo.cpp  UnkA", out)
        self.assertIn("drafts/game/CFoo/fn_7100000200.cpp  UnkDraft", out)
        text = summary.read_text(encoding="utf-8")
        self.assertIn("### Source debt", text)
        self.assertIn("| address-dirs | 1 | 1 | +0 | - | 0 | +0 |", text)
        self.assertIn("Functions newly done", text)



class GateTest(RatchetTest):
    """The owner's narrow gate (2026-12-14, "Block narrowly"), with --enforce as CI runs it."""

    def match(self, *addresses: str) -> None:
        table = {"0x7100000000": "O", "0x7100000100": "U", "0x7100000200": "U", "0x7100000300": "U"}
        table.update({a: "O" for a in addresses})
        self.statuses(table)

    def enforce(self) -> tuple[int, str]:
        self.commit("change")
        return self.run_tool("--base", "main", "--enforce")

    # Rule 1: no new address-named file or directory in hand-written src/ or include/.
    def test_a_new_address_named_file_fails_even_with_a_match(self):
        self.write("src/game/CFoo/fn_7100000100.cpp", "void fn_7100000100() {}\n")
        self.match("0x7100000100")
        code, out = self.enforce()
        self.assertEqual(code, 1, out)
        self.assertIn("FAIL source debt: new address-named files in src/ or include/ (1): "
                      "src/game/CFoo/fn_7100000100.cpp", out)

    def test_a_match_in_a_file_named_for_its_unit_passes(self):
        self.write("src/game/CFoo/CFoo_Update_l000100.cpp", "void Update() {}\n")
        self.match("0x7100000100")
        code, out = self.enforce()
        self.assertEqual(code, 0, out)
        self.assertIn("PASS source debt", out)

    def test_a_promoted_draft_keeps_its_name_and_passes(self):
        self.git("mv", "drafts/game/CFoo/fn_7100000200.cpp", "src/game/CFoo/fn_7100000200.cpp")
        self.match("0x7100000200")
        code, out = self.enforce()
        self.assertEqual(code, 0, out)

    def test_a_moved_address_named_file_passes(self):
        self.git("mv", "src/game_s1/fn_7100000000.cpp", "src/game/CFoo/fn_7100000000.cpp")
        code, out = self.enforce()
        self.assertEqual(code, 0, out)

    def test_a_new_address_named_draft_passes(self):
        self.write("drafts/game_s9/fn_7100000300.cpp", "struct UnkDraftView { int v; };\n")
        code, out = self.enforce()
        self.assertEqual(code, 0, out)

    def test_a_new_address_named_directory_fails_and_a_renamed_one_passes(self):
        self.git("mv", "src/game_s1", "src/game_s2")
        code, out = self.enforce()
        self.assertEqual(code, 0, out)
        self.write("src/game_s7/CFoo_Init.cpp", "void Init() {}\n")
        code, out = self.enforce()
        self.assertEqual(code, 1, out)
        self.assertIn("FAIL source debt: new address-named directories in src/ or include/: src/game_s7\n", out)

    def test_a_draft_promoted_into_its_address_directory_passes(self):
        self.write("drafts/game_s5/CFoo_Init_l000300.cpp", "void Init() {}\n")
        self.commit("draft")
        self.git("branch", "-f", "main", "HEAD")
        (self.root / "src/game_s5").mkdir(parents=True)
        self.git("mv", "drafts/game_s5/CFoo_Init_l000300.cpp", "src/game_s5/CFoo_Init_l000300.cpp")
        self.match("0x7100000300")
        code, out = self.enforce()
        self.assertEqual(code, 0, out)

    # Rule 2: no debt added in src/ or include/ without a new match.
    def test_a_new_placeholder_without_a_match_fails(self):
        self.write("src/game/CFoo/CFoo_Update.cpp", "struct UnkB { int b; };\n")
        code, out = self.enforce()
        self.assertEqual(code, 1, out)
        self.assertIn("FAIL source debt: source debt in src/ and include/ rose (placeholder-types +1, "
                      "address-files +0) and no function was newly matched or verified", out)

    def test_a_match_that_adds_placeholders_passes(self):
        self.write("src/game/CFoo/CFoo_Update_l000100.cpp",
                   "struct UnkB_l000100 { int b; };\nstruct UnkC_l000100 { int c; };\nvoid Update() {}\n")
        self.match("0x7100000100")
        code, out = self.enforce()
        self.assertEqual(code, 0, out)
        self.assertIn("1 newly matched or verified", out)
        self.assertNotIn("WARNING", out)

    def test_a_minor_counts_only_with_a_proved_row_and_a_major_never(self):
        self.write("src/game/CFoo/CFoo_Update.cpp", "struct UnkB { int b; };\n")
        self.statuses({"0x7100000000": "O", "0x7100000100": "M", "0x7100000200": "U", "0x7100000300": "U"})
        self.proved("0x7100000100")
        self.assertEqual(self.enforce()[0], 1)
        self.statuses({"0x7100000000": "O", "0x7100000100": "m", "0x7100000200": "U", "0x7100000300": "m"})
        self.proved()   # the minor mark alone, and a `tested` row: not verified
        code, out = self.enforce()
        self.assertEqual(code, 1, out)
        self.assertIn("0 newly matched or verified", out)
        self.proved("0x7100000100")
        code, out = self.enforce()
        self.assertEqual(code, 0, out)
        self.assertIn("1 newly matched or verified", out)

    def test_a_minor_newly_proved_counts_and_one_proved_before_does_not(self):
        self.statuses({"0x7100000000": "O", "0x7100000100": "m", "0x7100000200": "U", "0x7100000300": "U"})
        self.commit("an unjudged minor")
        self.git("branch", "-f", "main", "HEAD")
        self.write("src/game/CFoo/CFoo_Update.cpp", "struct UnkB { int b; };\n")
        self.proved("0x7100000100")
        code, out = self.enforce()
        self.assertEqual(code, 0, out)
        self.assertIn("1 newly matched or verified", out)
        self.git("branch", "-f", "main", "HEAD")   # enforce() committed it
        self.write("src/game/CFoo/CFoo_Update.cpp", "struct UnkB { int b; };\nstruct UnkC { int c; };\n")
        code, out = self.enforce()
        self.assertEqual(code, 1, out)
        self.assertIn("0 newly matched or verified", out)

    def test_a_copy_beside_a_kept_draft_is_new(self):
        (self.root / "src/game/CFoo/fn_7100000200.cpp").write_text(
            (self.root / "drafts/game/CFoo/fn_7100000200.cpp").read_text(encoding="utf-8"), encoding="utf-8")
        self.match("0x7100000200")
        code, out = self.enforce()
        self.assertEqual(code, 1, out)
        self.assertIn("new address-named files in src/ or include/ (1): src/game/CFoo/fn_7100000200.cpp", out)

    def test_a_copy_beside_a_kept_source_is_new_and_a_move_is_not(self):
        self.write("src/game/CFoo/fn_7100000000.cpp", "int y;\n")
        code, out = self.enforce()
        self.assertEqual(code, 1, out)
        self.assertIn("(1): src/game/CFoo/fn_7100000000.cpp", out)
        self.git("rm", "-q", "src/game_s1/fn_7100000000.cpp")
        code, out = self.enforce()
        self.assertEqual(code, 0, out)

    def test_a_promoted_draft_with_placeholders_passes_without_a_match(self):
        self.git("mv", "drafts/game/CFoo/fn_7100000200.cpp", "src/game/CFoo/fn_7100000200.cpp")
        code, out = self.enforce()
        self.assertEqual(code, 0, out)

    def test_placeholders_in_drafts_or_generated_sources_pass(self):
        self.write("drafts/game/CFoo/fn_7100000200.cpp", "struct UnkDraft { int d; };\nstruct UnkMore {};\n")
        self.write("src/reflection/r2.cpp", "struct UnkGen2 { int g; };\n")
        code, out = self.enforce()
        self.assertEqual(code, 0, out)

    def test_a_cleanup_without_a_match_passes(self):
        self.write("src/game/CFoo/CFoo.cpp", "struct CFooState { int a; };\n")
        code, out = self.enforce()
        self.assertEqual(code, 0, out)

    # Rule 3: a warning, never a failure, above twice the trailing figure per match.
    def test_many_placeholders_per_match_warn_and_pass(self):
        views = "".join(f"struct UnkV{i}_l000100 {{ int v; }};\n" for i in range(3))
        self.write("src/game/CFoo/CFoo_Update_l000100.cpp", views)
        self.match("0x7100000100")
        with mock.patch.object(sd, "TRAILING_PER_MATCH", 1.0), \
                mock.patch.dict("os.environ", {"GITHUB_ACTIONS": "true"}):
            code, out = self.enforce()
        self.assertEqual(code, 0, out)
        self.assertIn("WARNING source debt: +3 hand-written placeholder types in the whole tree for 1 function newly "
                      "matched or verified, +3.00 per match, above 2.00 (2 x the trailing 1,", out)
        self.assertIn("::warning title=Source debt::", out)
        self.assertIn("PASS source debt", out)

    def test_debt_in_drafts_counts_toward_the_warning_but_never_without_a_match(self):
        self.write("drafts/game/CFoo/fn_7100000200.cpp", "".join(f"struct UnkD{i} {{}};\n" for i in range(5)))
        with mock.patch.object(sd, "TRAILING_PER_MATCH", 1.0):
            code, out = self.enforce()
            self.assertEqual(code, 0, out)
            self.assertNotIn("WARNING", out)
            self.match("0x7100000100")
            code, out = self.enforce()
        self.assertEqual(code, 0, out)
        self.assertIn("WARNING source debt: +4 hand-written placeholder types", out)

    def test_twice_the_figure_exactly_does_not_warn(self):
        self.write("src/game/CFoo/CFoo_Update_l000100.cpp", "struct UnkV1 { int v; };\nstruct UnkV2 { int v; };\n")
        self.match("0x7100000100")
        with mock.patch.object(sd, "TRAILING_PER_MATCH", 1.0):
            code, out = self.enforce()
        self.assertEqual(code, 0, out)
        self.assertNotIn("WARNING", out)

    def test_trailing_replays_the_gate_over_merges(self):
        for branch, write in (("a", lambda: (self.write("src/game/CFoo/CFoo_A_l000100.cpp",
                                                        "struct UnkA1 {};\nstruct UnkA2 {};\n"),
                                             self.match("0x7100000100"))),
                              ("b", lambda: self.write("src/game/CFoo/fn_7100000300.cpp", "int x;\n"))):
            self.git("checkout", "-q", "-b", branch, "main")
            write()
            self.commit(branch)
            self.git("checkout", "-q", "main")
            self.git("merge", "-q", "--no-ff", "-m", f"Merge {branch}", branch)
        code, out = self.run_tool("--trailing", "5")
        self.assertEqual(code, 0, out)
        self.assertIn("trailing 2 merges to HEAD: 1 functions newly matched or verified, +2 hand-written placeholder "
                      "types in the whole tree in those merges, 2.00 per match; the gate would fail 1 and warn 0", out)
        self.assertIn("Merge b: FAIL new address-named files in src/ or include/ (1): src/game/CFoo/fn_7100000300.cpp",
                      out)

    def test_the_summary_holds_the_verdict(self):
        self.write("src/game/CFoo/fn_7100000100.cpp", "void fn_7100000100() {}\n")
        self.commit("change")
        summary = self.root / "summary.md"
        code, _ = self.run_tool("--base", "main", "--enforce", "--summary", str(summary))
        self.assertEqual(code, 1)
        self.assertIn("- FAIL source debt: new address-named files", summary.read_text(encoding="utf-8"))

if __name__ == "__main__":
    unittest.main()
