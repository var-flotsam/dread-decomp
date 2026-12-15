"""tools/decl_check.py on small hand-written sources (no game data)."""

import unittest

from tools.tests import _path  # noqa: F401
import decl_check


def sigs(text: str) -> dict[str, list[str]]:
    out: dict[str, list[str]] = {}
    for d in decl_check.scan(text, "src/x.cpp"):
        out.setdefault(d.name, []).append(d.signature)
    return out


class Normalisation(unittest.TestCase):
    def test_parameter_names_and_defaults_dropped(self):
        a = sigs("void fn_7100000010(int count, char* p = nullptr);")
        b = sigs("void fn_7100000010(int, char*);")
        self.assertEqual(a, b)

    def test_void_parameter_list(self):
        self.assertEqual(sigs("int fn_7100000020(void);"), sigs("int fn_7100000020();"))

    def test_extern_variable_counts_definition_does_not(self):
        self.assertIn("g_unk_7100000030", sigs("extern int g_unk_7100000030;"))
        self.assertNotIn("g_unk_7100000030", sigs("int g_unk_7100000030;"))

    def test_definitions_and_members_skipped(self):
        self.assertEqual(sigs("void fn_7100000040(int a) { (void)a; }"), {})
        self.assertEqual(sigs("void CFoo::fn_7100000050(int);"), {})

    def test_namespace_scope(self):
        found = decl_check.scan("namespace a { void fn_7100000060(int); }", "src/x.cpp")
        self.assertEqual([(d.name, d.scope) for d in found], [("fn_7100000060", "a")])

    def test_asm_label_names_the_symbol(self):
        self.assertIn("fn_7100000070", sigs('void Ctor(void* self) asm("fn_7100000070");'))


class Counting(unittest.TestCase):
    def test_conflict_and_header_redeclared(self):
        r = decl_check.Report({
            "include/game/A.h": "void fn_7100000080(int);",
            "src/game/b.cpp": "void fn_7100000080(long);",
            "src/game/c.cpp": "void fn_7100000090(int);",
        })
        self.assertEqual(r.conflicting, ["fn_7100000080"])
        self.assertEqual(r.header_redeclared, ["fn_7100000080"])
        self.assertEqual(r.counts()["declared"], 2)


class Split(unittest.TestCase):
    """The owner's decision 5 (2026-12-15, "split"): against a base, a symbol declared with other types than
    elsewhere is a conflict (`--conflicts` fails on it); one more identical copy is reported only."""
    BASE = {"include/game/A.h": "struct UnkA;\nvoid fn_7100000080(UnkA*);\n",
            "src/game/a.cpp": "struct UnkB;\nvoid fn_7100000090(UnkB*);\n",
            "src/game/b.cpp": "struct UnkB;\nvoid fn_7100000090(UnkB*);\n"}

    def judged(self, added: dict[str, str]):
        cur = {**self.BASE, **added}
        r, b = decl_check.Report(cur), decl_check.Report(self.BASE)
        return decl_check.judge(r, b, "base", decl_check.definition_mismatches(cur, r), {},
                                decl_check.definition_type_differences(cur, r), {})

    def test_copies_are_reported(self):
        conflicts, copies = self.judged({"src/game/c.cpp": "struct UnkA;\nvoid fn_7100000080(UnkA*);\n"
                                                          "struct UnkB;\nvoid fn_7100000090(UnkB*);\n"})
        self.assertEqual(conflicts, [])
        self.assertEqual(len(copies), 2)
        self.assertIn("extra copies 1 -> 3", copies[0])
        self.assertIn("1 new copies of declarations that include/ has: fn_7100000080 in src/game/c.cpp", copies[1])

    def test_other_types_are_conflicts(self):
        conflicts, copies = self.judged({"src/game/c.cpp": "struct UnkC;\nvoid fn_7100000080(UnkC*);\n"})
        self.assertEqual(len(conflicts), 2)
        self.assertIn("1 symbols declared with a signature they had no declaration with at base (conflicting "
                      "symbols 0 -> 1, extra signatures 0 -> 1): fn_7100000080 (+ void fn_7100000080(UnkC*))",
                      conflicts[0])
        self.assertIn("with other types than the header's: fn_7100000080 in src/game/c.cpp", conflicts[1])
        conflicts, _ = self.judged({"src/game/c.cpp": "struct UnkC;\nvoid fn_7100000090(UnkC* self) {\n}\n"})
        self.assertEqual(len(conflicts), 1)
        self.assertIn("newly name a type differently", conflicts[0])

    def test_conflicts_are_judged_symbol_by_symbol_never_by_the_totals(self):
        """A pull request that ends one conflict and starts another keeps both totals; so does one that swaps one of
        a conflicting symbol's two signatures for a third. Both add a signature a symbol did not have."""
        base = {**self.BASE, "src/game/c.cpp": "struct UnkC;\nvoid fn_7100000090(UnkC*);\n"}   # fn_..90: B and C

        def judged(changes: dict[str, str]):
            cur = {**base, **changes}
            r, b = decl_check.Report(cur), decl_check.Report(base)
            return decl_check.compare(r, b, "base")
        # offset_fix_one_add_one: c.cpp's conflict on fn_..90 ends, d.cpp starts one on fn_..80
        conflicts, _ = judged({"src/game/c.cpp": "struct UnkB;\nvoid fn_7100000090(UnkB*);\n",
                               "src/game/d.cpp": "struct UnkD;\nvoid fn_7100000080(UnkD*);\n"})
        self.assertEqual(len(conflicts), 2)
        self.assertIn("1 symbols declared with a signature they had no declaration with at base (conflicting "
                      "symbols 1 -> 1, extra signatures 1 -> 1): fn_7100000080 (+ void fn_7100000080(UnkD*))",
                      conflicts[0])
        self.assertIn("with other types than the header's: fn_7100000080 in src/game/d.cpp", conflicts[1])
        # offset_swap_signature_same_symbol: fn_..90 had UnkB and UnkC, now UnkB and UnkE
        conflicts, _ = judged({"src/game/c.cpp": "struct UnkE;\nvoid fn_7100000090(UnkE*);\n"})
        self.assertEqual(conflicts, ["1 symbols declared with a signature they had no declaration with at base "
                                     "(conflicting symbols 1 -> 1, extra signatures 1 -> 1): "
                                     "fn_7100000090 (+ void fn_7100000090(UnkE*))"])
        # ending a conflict, or giving a symbol one new signature everywhere, adds none
        self.assertEqual(judged({"src/game/c.cpp": "struct UnkB;\nvoid fn_7100000090(UnkB*);\n"})[0], [])
        self.assertEqual(judged({f"src/game/{f}.cpp": "struct UnkF;\nvoid fn_7100000090(UnkF*);\n"
                                 for f in "abc"})[0], [])

    def test_strict_names_every_symbol(self):
        cur = {**self.BASE, **{f"src/game/n{i}.cpp": f"struct UnkN;\nvoid fn_71000001{i:02x}(UnkN*);\n"
                               f"void fn_71000001{i:02x}(int);\n" for i in range(7)}}
        r, b = decl_check.Report(cur), decl_check.Report(self.BASE)
        few = decl_check.compare(r, b, "base")[0][0]
        every = decl_check.compare(r, b, "base", None)[0][0]
        self.assertEqual(few.count("fn_71000001"), 5 * 3)
        self.assertTrue(few.endswith(" ..."))
        self.assertEqual(every.count("fn_71000001"), 7 * 3)
        self.assertFalse(every.endswith(" ..."))

    def test_base_fails_on_a_conflict_and_never_on_a_copy(self):
        from unittest import mock
        copied = {**self.BASE, "src/game/c.cpp": "struct UnkA;\nvoid fn_7100000080(UnkA*);\n"
                                                 "struct UnkB;\nvoid fn_7100000090(UnkB*);\n"}
        conflicting = {**self.BASE, "src/game/c.cpp": "struct UnkC;\nvoid fn_7100000080(UnkC*);\n"}

        def run(argv, tree):
            with mock.patch.object(decl_check, "tree_files", lambda ref: tree if ref is None else self.BASE), \
                    mock.patch.object(decl_check, "base_names", lambda ref, path="data/names.csv": []), \
                    mock.patch("sys.argv", ["decl_check.py", *argv]), \
                    mock.patch("builtins.print") as said:
                code = decl_check.main()
            return code, "\n".join(" ".join(map(str, c.args)) for c in said.call_args_list)
        for flags in ([], ["--conflicts"], ["--strict"]):
            code, out = run([*flags, "--base", "base"], copied)
            self.assertEqual(code, 0, flags)
            self.assertIn("COPY decl_check:", out)
            self.assertIn("PASS decl_check: vs base: no conflict new, 2 copies reported", out)
            code, out = run([*flags, "--base", "base"], conflicting)
            self.assertEqual(code, 1, flags)
            self.assertIn("CONFLICT decl_check:", out)
            self.assertIn("FAIL decl_check: vs base: 2 conflicts new", out)
            self.assertEqual(run([*flags, "--base", "base", "--json"], conflicting)[0], 1, flags)
            self.assertEqual(run([*flags, "--base", "base", "--json"], copied)[0], 0, flags)
        # without a base it reports and passes; --conflicts without one is refused
        self.assertEqual(run([], conflicting)[0], 0)
        code, out = run(["--conflicts"], conflicting)
        self.assertEqual(code, 2)
        self.assertIn("--conflicts compares with a base and needs --base <ref>", out)


class Definitions(unittest.TestCase):
    def mismatches(self, files):
        return {s: v[0] for s, v in decl_check.definition_mismatches(files, decl_check.Report(files)).items()}

    def test_call_shape(self):
        self.assertEqual(decl_check.call_shape("u32 fn_7100000100(UnkA*, const UnkB&, bool, f32, UnkC, ...)", "fn_7100000100"),
                         ("i32", ("pointer", "pointer", "bool", "f32", "by value", "...")))
        self.assertEqual(decl_check.call_shape("void fn_7100000100()", "fn_7100000100"), ("void", ()))
        self.assertIsNone(decl_check.call_shape('void Ctor(void*) asm("fn_7100000100")', "fn_7100000100"))

    def test_a_definition_is_compared_with_the_declarations_of_other_files(self):
        files = {
            "include/game/A.h": "struct UnkA;\nu32 fn_7100000110(UnkA* self, u32 kind);\nvoid fn_7100000120(UnkA*);\n"
                                "void fn_7100000130(UnkA*, u32);\nvoid fn_7100000140(void*, u32);\n"
                                "void fn_7100000150(int);\nvoid fn_7100000180(f32, UnkA*, u32);\n"
                                "u64 fn_7100000190(UnkA*, void*);\n",
            "src/game/a.cpp": "struct UnkLocal;\n"
                              "void fn_7100000110(UnkLocal* self, u32 kind) {\n}\n"          # void, declared u32
                              "void fn_7100000120(UnkLocal* self) {\n}\n"                    # another struct name: same call
                              "void fn_7100000130(UnkLocal* self) {\n}\n"                    # a parameter short
                              "void fn_7100000140(void* self, void* context) {\n}\n"         # a pointer for a u32
                              "static void fn_7100000150(long a) {\n}\n"                     # internal linkage: not compared
                              "void fn_7100000160(int) {\n}\n"                               # nobody declares it
                              "void fn_7100000180(UnkLocal* self, u32 n, f32 t) {\n}\n"    # the float moved
                              "void* fn_7100000190(u64 key, s64 n) {\n    return 0;\n}\n",   # 64-bit integers for pointers: one call
        }
        self.assertEqual(self.mismatches(files), {
            "fn_7100000110": "one returns a value, the other is void",
            "fn_7100000130": "the number of parameters",
            "fn_7100000140": "a parameter's class",
            "fn_7100000180": "the order of float and other parameters (one call on AArch64; not on Windows)",
        })

    def test_a_definition_whose_types_are_no_declaration_s_is_reported(self):
        files = {
            "include/game/A.h": "struct UnkA;\nnamespace base { struct CStrId; }\n"
                                "void fn_7100000210(UnkA* self);\nUnkA* fn_7100000220(u32 n);\n"
                                "void fn_7100000230(const base::CStrId& id);\nvoid fn_7100000240(UnkA* self, u32 n);\n"
                                "void fn_7100000250(UnkA* self);\n",
            "src/game/b.cpp": "void fn_7100000250(UnkOther* self);\n",                       # a second declaration
            "src/game/a.cpp": "struct UnkLocal;\nusing base::CStrId;\n"
                              "void fn_7100000210(UnkLocal* self) {\n}\n"                    # another struct name
                              "const char* fn_7100000220(u32 n) {\n    return 0;\n}\n"       # another result
                              "void fn_7100000230(const CStrId& id) {\n}\n"                  # the namespace left out
                              "void fn_7100000240(UnkA* self, s32 n) {\n}\n"                 # another parameter
                              "void fn_7100000250(UnkOther* self) {\n}\n"                    # one declaration's text
                              "void fn_7100000260(UnkLocal* self) {\n}\n",                   # nobody declares it
        }
        found = decl_check.definition_type_differences(files, decl_check.Report(files))
        self.assertEqual({s: v[0] for s, v in found.items()}, {
            "fn_7100000210": "the name of a pointed-to type",
            "fn_7100000220": "the result's type",
            "fn_7100000230": "a namespace written out",
            "fn_7100000240": "a parameter's type",
        })
        self.assertEqual(found["fn_7100000210"][1:], ("src/game/a.cpp", "void fn_7100000210(UnkLocal*)",
                                                      "void fn_7100000210(UnkA*)"))

    def test_the_global_scope_written_out_is_the_same_type(self):
        files = {"include/game/A.h": "struct UnkA;\nvoid fn_7100000280(UnkA* self);\n",
                 "src/game/a.cpp": "void fn_7100000280(::UnkA* self) {\n}\n"}
        found = decl_check.definition_type_differences(files, decl_check.Report(files))
        self.assertEqual({s: v[0] for s, v in found.items()}, {"fn_7100000280": decl_check.NAMESPACE_ONLY})
        self.assertEqual(decl_check.new_type_differences(found, {}), [])

    def test_a_declaration_in_the_defining_file_does_not_count(self):
        files = {"src/game/a.cpp": "struct UnkA;\nvoid fn_7100000270(void* self);\nvoid fn_7100000270(UnkA* self) {\n}\n"}
        self.assertEqual(decl_check.definition_type_differences(files, decl_check.Report(files)), {})

    def test_only_a_new_type_difference_fails_and_a_namespace_never_does(self):
        def found(*kinds):
            return {f"fn_71000003{n:02x}": (what, "src/a.cpp", "", "") for n, what in kinds}
        base = found((0, "the name of a pointed-to type"), (1, decl_check.NAMESPACE_ONLY))
        cur = found((0, "the result's type"),                      # was there already, under another kind
                    (1, "a parameter's type"),                     # was the same type before: new
                    (2, decl_check.NAMESPACE_ONLY),                # the same type: never counts
                    (3, "the name of a pointed-to type"))          # new
        self.assertEqual(decl_check.new_type_differences(cur, base), ["fn_7100000301", "fn_7100000303"])
        self.assertEqual(decl_check.new_type_differences(base, base), [])
        self.assertEqual(decl_check.beyond_namespace(cur), 3)

    def test_a_name_taken_back_brings_no_new_type_difference(self):
        """tools/rename.py --revert: the definition is fn_<addr> again, so a local declaration with another
        type, there since before the name, is compared with it again. The base is read with today's names."""
        def tree(name):
            return {"src/a.cpp": f"void {name}(UnkA* self) {{\n}}\n",
                    "src/b.cpp": f"void {name}(UnkB* self);\nvoid fn_7100000190() {{ {name}(nullptr); }}\n"}

        def differences(files):
            return decl_check.definition_type_differences(files, decl_check.Report(files))

        base, cur = tree("CFoo_Bar"), tree("fn_7100000180")
        named = [{"address": "0x7100000180", "name": "CFoo_Bar"}, {"address": "0x71000001a0", "name": "CFoo::Baz"}]
        renames = decl_check.renames_since(named, [])
        self.assertEqual(renames, {"CFoo_Bar": "fn_7100000180"})
        self.assertEqual(list(differences(cur)), ["fn_7100000180"])
        self.assertEqual(decl_check.new_type_differences(differences(cur), differences(base)), ["fn_7100000180"])
        base = decl_check.as_renamed(base, renames)
        self.assertEqual(base, cur)
        self.assertEqual(decl_check.new_type_differences(differences(cur), differences(base)), [])

    def test_names_given_and_changed_since_the_base(self):
        base = [{"address": "0x7100000180", "name": "Old"}, {"address": "0x7100000190", "name": "Kept"}]
        cur = [{"address": "0x7100000180", "name": "New"}, {"address": "0x7100000190", "name": "Kept"},
               {"address": "0x71000001a0", "name": "Given"}]
        renames = decl_check.renames_since(base, cur)
        self.assertEqual(renames, {"Old": "New", "fn_71000001a0": "Given"})
        files = {"src/a.cpp": "void Old(int);\nvoid OldOther(int);\nvoid fn_71000001a0();\n"}
        self.assertEqual(decl_check.as_renamed(files, renames),
                         {"src/a.cpp": "void New(int);\nvoid OldOther(int);\nvoid Given();\n"})
        self.assertIs(decl_check.as_renamed(files, {}), files)

    def test_the_definition_gets_its_line(self):
        found = decl_check.definitions("// a comment\n\nbool fn_7100000170(const char* name,\n    u32 n) {\n    return n;\n}\n", "src/x.cpp")
        self.assertEqual([(d.name, d.signature, d.line) for d in found], [("fn_7100000170", "bool fn_7100000170(const char*, u32)", 3)])


class FileProblems(unittest.TestCase):
    TREE = {
        "include/game/UnkA.h": "struct UnkA;\nvoid fn_7100000010(UnkA* self);\n",
        "src/game/a.cpp": "struct UnkA;\nstruct UnkB;\nu32 fn_7100000020(UnkB* b);\n"
                          "bool fn_7100000030(UnkA* a, const s32* n) {\n    return a && n;\n}\n",
        "src/game/b.cpp": "struct UnkB;\nu32 fn_7100000020(UnkB* b);\nvoid fn_7100000040(UnkB* b);\n",
    }

    def problems(self, text):
        return decl_check.file_problems({"src/game/new.cpp"}, {**self.TREE, "src/game/new.cpp": text})

    def test_a_file_that_copies_what_exists_has_none(self):
        self.assertEqual(self.problems("struct UnkB;\nu32 fn_7100000020(UnkB* b);\n"
                                       "struct UnkA;\nbool fn_7100000030(UnkA* a, const s32* n);\n"), [])

    def test_a_symbol_a_header_declares(self):
        # An identical copy of the header's declaration is no problem (decision 5, 2026-12-15: copies are
        # reported, never failed); other types than the header's are a conflict.
        self.assertEqual(self.problems("struct UnkA;\nvoid fn_7100000010(UnkA* self);\n"), [])
        found = self.problems("struct UnkC;\nvoid fn_7100000010(UnkC* self);\n")
        self.assertEqual(len(found), 1)
        self.assertIn("declared in include/game/UnkA.h with other types: include that header", found[0])
        self.assertIn("void fn_7100000010(UnkA*)", found[0])

    def test_a_declaration_with_other_types_than_the_definition(self):
        found = self.problems("void fn_7100000030();\n")
        self.assertEqual(len(found), 1)
        self.assertIn("src/game/a.cpp defines it with other types", found[0])
        self.assertIn("bool fn_7100000030(UnkA*, const s32*)", found[0])

    def test_a_signature_no_other_file_uses(self):
        found = self.problems("struct UnkC;\nu32 fn_7100000020(UnkC* c);\n")
        self.assertEqual(len(found), 1)
        self.assertIn("copy one of these exactly", found[0])
        self.assertIn("(src/game/a.cpp)", found[0])

    def test_a_definition_other_files_declare_differently(self):
        found = self.problems("struct UnkMine;\nvoid fn_7100000040(UnkMine* m) {\n    (void)m;\n}\n")
        self.assertEqual(len(found), 1)
        self.assertIn("defined as void fn_7100000040(UnkMine*)", found[0])
        self.assertIn("void fn_7100000040(UnkB*)", found[0])

    def test_header_copies_are_also_given_as_data(self):
        tree = {**self.TREE, "src/game/new.cpp": "struct UnkA;\nstruct UnkB;\nvoid fn_7100000010(UnkA* self);\n"
                                                 "u32 fn_7100000020(UnkB* b);\n"}
        self.assertEqual(decl_check.header_copies({"src/game/new.cpp"}, tree),
                         [("src/game/new.cpp", 3, "fn_7100000010", "game/UnkA.h")])
        self.assertEqual(decl_check.header_copies({"src/game/a.cpp"}, tree), [])

    def test_only_the_named_files_are_judged(self):
        tree = {**self.TREE, "src/game/c.cpp": "void fn_7100000030();\n"}
        self.assertEqual(decl_check.file_problems({"src/game/b.cpp"}, tree), [])


class Symbols(unittest.TestCase):
    """SymbolPattern finds what the alternation `placeholder|\\bname\\b|...` it replaced finds."""
    NAMES = ["Init", "InitAll", "x", "Run2"]
    TEXTS = ["void Init(); void InitAll(); int Initx; x = fn_7100000010(Run2);",
             "xfn_7100abcdef12 fn_7100abcdef12x g_unk_7100000020 fn_710000002",
             "Init fn_7100000010Init _Init Init_ x", "", "nothing here", "Run2(Init)"]

    def setUp(self):
        import re
        self.new = decl_check.SymbolPattern(self.NAMES)
        self.old = re.compile("|".join([r"(?:fn|g_unk)_[0-9a-f]{10}"] + [rf"\b{re.escape(n)}\b" for n in self.NAMES]))

    def test_search_from_every_position(self):
        for text in self.TEXTS:
            for pos in range(len(text) + 1):
                a, b = self.old.search(text, pos), self.new.search(text, pos)
                self.assertEqual(a and (a.span(), a.group(0)), b and (b.span(), b.group(0)), (text, pos))

    def test_findall_and_fullmatch(self):
        for text in self.TEXTS:
            self.assertEqual(self.old.findall(text), self.new.findall(text), text)
            for word in text.replace("(", " ").replace(")", " ").replace(";", " ").split():
                self.assertEqual(bool(self.old.fullmatch(word)), bool(self.new.fullmatch(word)), word)

    def test_a_name_that_is_not_one_word_is_refused(self):
        with self.assertRaises(ValueError):
            decl_check.SymbolPattern(["operator=="])


if __name__ == "__main__":
    unittest.main()
