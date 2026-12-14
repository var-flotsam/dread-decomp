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
        self.assertNotIn("FAIL", out)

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

    def test_a_new_draft_counts(self):
        self.write("drafts/game_s9/UnkTU3/fn_7100000300.cpp", "struct UnkView { int v; };\n")
        code, out = self.ratchet()
        self.assertEqual(code, 1, out)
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
        code, out = self.ratchet()
        self.assertEqual(code, 0, out)
        self.assertIn("address-dirs +0", out)

    def test_growth_per_newly_done_function(self):
        # Two matches land, one bringing two local views; a function already done does not count again.
        self.write("src/game/CFoo/CFoo_Update.cpp", "struct UnkB { int b; };\nstruct UnkC { int c; };\n")
        self.statuses({"0x7100000000": "O", "0x7100000100": "O", "0x7100000200": "U", "0x7100000300": "M",
                       "0x7100000400": "m"})
        code, out = self.ratchet()
        self.assertEqual(code, 1, out)
        self.assertIn("3 functions newly done, placeholder-types change in the whole tree / new functions +0.67", out)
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


if __name__ == "__main__":
    unittest.main()
