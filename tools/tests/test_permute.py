"""tools/permute.py: the text side (finding a body, the changes it tries, the search and the two passes that
keep a match readable). No compiler and no game data: `cost` and `matches` are stand-ins."""
import random
import tempfile
import unittest
from pathlib import Path

from tools.tests import _path  # noqa: F401
import permute

import buildcfg

try:
    import fetch_toolchains
    HAVE_COMPILER = fetch_toolchains.clang_path(buildcfg.COMPILER).is_file()
except Exception:  # pragma: no cover
    HAVE_COMPILER = False

SRC = """// A comment.
void fn_7100000100(UnkA* self);
// NON_MATCHING(minor): registers.
// The original loads b first.
void fn_7100000100(UnkA* self) {
    u32 a = self->a;
    u32 b = self->b;
    if (a < b) {
        self->c = a + b;
    }
    self->d = 0;
    return;
}

void fn_7100000200() {
    fn_7100000100(nullptr);
}
""".split("\n")


class Text(unittest.TestCase):
    def test_a_template_member_found_by_its_name(self):
        header = ["template <class T>", "struct CVec {",
                  "    explicit CVec(u32 flags) : m_flags(flags) {}",
                  "    CVec(const CVec& other) : m_flags(other.m_flags) {",
                  "        Reserve(other.m_n);",
                  "    }",
                  "    void Grow() {",
                  "        if (Reserve(m_n + 1)) {",
                  "            m_n++;",
                  "        }",
                  "    }",
                  "    bool Reserve(u32 n);",
                  "};",
                  "template <class T>",
                  "bool CVec<T>::Reserve(u32 n) {",
                  "    return n != 0;",
                  "}"]
        self.assertEqual(permute.body_span(header, "7100000900", "ns::CVec<int>::Reserve"), (15, 15))
        self.assertEqual(permute.body_span(header, "7100000900", "ns::CVec<int>::CVec"), (4, 4))
        self.assertEqual(permute.body_span(header, "7100000900", "ns::CVec<int>::Grow"), (7, 9))
        self.assertIsNone(permute.body_span(header, "7100000900"))

    def test_the_definition_is_found_not_the_declaration_or_the_call(self):
        self.assertEqual(permute.definition_line(SRC, "7100000100"), 4)
        self.assertEqual(permute.body_span(SRC, "7100000100"), (5, 11))
        self.assertEqual(permute.body_span(SRC, "7100000200"), (15, 15))
        self.assertIsNone(permute.body_span(SRC, "7100000300"))

    # the functions the --minor pass of #864 skipped with "no body found", one test per cause
    def test_a_constructor_named_by_an_alias_of_its_mangled_symbol(self):
        src = ["// NON_MATCHING(minor): scheduling.", "#if defined(__clang__)",
               "void fn_7100000100(Pool*, u32, Slot**)",
               '    __attribute__((alias("_ZN4base6global4PoolC1EjPP4Slot")));', "#endif", "",
               "Pool::Pool(u32 n) {", "    count = n;", "}",
               "Pool::Pool(u32 capacity, Slot** slot) {", "    count = capacity;", "    out = slot;", "}"]
        self.assertIsNone(permute.body_span(src, "7100000100"))
        name = permute.special_definition(src, "7100000100")
        self.assertEqual(name, "Pool::Pool(u32,Slot**)")
        self.assertEqual(permute.body_span(src, "7100000100", name), (10, 11))   # not the other constructor
        self.assertEqual(permute.demangled_special("_ZN4base6global4PoolD2Ev"), ("base::global::Pool", "dtor"))

    def test_a_constructor_named_by_its_declaration_s_address(self):
        header = "struct Atk {\n    Atk();  // fn_7100000200\n    ~Atk();\n};\n"
        src = ["Atk::~Atk() {", "    Stop();", "}", "Atk::Atk() {", "    list = &list;", "    Start();", "}"]
        name = permute.special_definition(src, "7100000200", [header])
        self.assertEqual(name, "Atk::Atk()")
        self.assertEqual(permute.body_span(src, "7100000200", name), (4, 5))   # not the destructor

    def test_a_body_on_its_definition_s_line_is_that_line(self):
        src = ["static inline bool Equal(const T* a, const T* b) {", "    return a->x == b->x;", "}",
               "bool fn_7100000300(const T* a, const T* b) { return Equal(a, b); }"]
        self.assertEqual(permute.body_span(src, "7100000300"), (3, 3))
        self.assertEqual(permute.rewrites.helper_spans(src, (3, 3)), [(1, 1)])

    def test_an_initializer_list_is_not_body_and_an_empty_one_says_so(self):
        src = ["Box::Box(Box&& o)", "    : a(o.a),", "      b(o.b) {}", "Box::Box(u32 n)", "    : a(n) {",
               "    Grow();", "}"]
        self.assertIsNone(permute.body_span(src, "7100000400", "Box::Box(Box&&)"))
        self.assertEqual(permute.no_body_reason(src, "7100000400", "Box::Box(Box&&)"),
                         "no body: empty {} (an initializer list is not permuted)")
        self.assertEqual(permute.body_span(src, "7100000400", "Box::Box(u32)"), (5, 5))

    def test_an_alias_of_a_library_template_says_there_is_no_body(self):
        src = ['extern "C" {', "void fn_7100000500()",
               '    __attribute__((alias("_ZNSt3__16__sortIRN12_GLOBAL__N_11CE1HEEvT0_S7_T_")));', "}"]
        self.assertIsNone(permute.special_definition(src, "7100000500"))
        self.assertEqual(permute.no_body_reason(src, "7100000500", "fn_7100000500"),
                         "no body: an alias of std::__1::__sort, not a definition of this text")
        self.assertEqual(permute.no_body_reason(SRC, "7100000300", None), "no body found")

    def test_what_may_be_moved(self):
        self.assertTrue(permute.simple("    u32 a = self->a;"))
        self.assertTrue(permute.simple("    self->d = 0;  // reset"))
        for line in ("    return;", "    if (a < b) {", "    }", "    for (u32 i = 0; i < n; ++i)", "    // a = b;",
                     "    break;", "#define X 1;"):
            self.assertFalse(permute.simple(line), line)

    def change(self, kind, seed=0, lines=SRC):
        lo, hi = permute.body_span(lines, "7100000100")
        return permute.mutate(lines, lo, hi, random.Random(seed), kind)

    def test_swap_exchanges_two_adjacent_statements_of_one_block(self):
        out = self.change("swap")
        self.assertEqual(out[5:7], ["    u32 b = self->b;", "    u32 a = self->a;"])
        self.assertEqual(len(out), len(SRC))

    def test_split_and_merge_are_each_other_s_reverse(self):
        out = self.change("split", seed=1)
        self.assertEqual(len(out), len(SRC) + 1)
        i = next(k for k, line in enumerate(out) if permute.DECL_BARE.match(line))
        name = permute.DECL_BARE.match(out[i]).group(3)
        self.assertEqual(out[i + 1].strip(), f"{name} = self->{name};")
        lo, hi = permute.body_span(out, "7100000100")
        self.assertEqual(permute.mutate(out, lo, hi, random.Random(0), "merge"), SRC)

    def test_commute_and_compare_rewrite_one_expression(self):
        self.assertEqual(self.change("commute")[8], "        self->c = b + a;")
        self.assertEqual(self.change("compare")[7], "    if (b > a) {")

    def test_scope_and_unscope_are_each_other_s_reverse(self):
        src = ["void fn_7100000100() {", "    u32 a = f();", "    u32 b = g(a);", "    h(b);", "    u32 c = k();",
               "    h(c);", "}"]
        out = next(o for seed in range(50) if (o := permute.mutate(src, 1, 5, random.Random(seed), "scope")))
        self.assertEqual(len(out), len(src) + 2)
        i = out.index("    {")
        self.assertEqual(out[out.index("    }") - 1][:8], "        ")
        self.assertTrue(i >= 1)
        lo, hi = permute.body_span(out, "7100000100")
        self.assertEqual(permute.mutate(out, lo, hi, random.Random(0), "unscope"), src)

    def test_scope_keeps_a_name_used_after_the_block_outside_it(self):
        src = ["void fn_7100000100() {", "    u32 a = f();", "    h(a);", "    if (a) {", "        h(a);", "    }", "}"]
        for seed in range(50):  # only lines 1-2 can form a block, and `a` is used after them
            self.assertIsNone(permute.mutate(src, 1, 5, random.Random(seed), "scope"))

    def test_hoist_moves_a_declaration_before_its_block(self):
        src = ["void fn_7100000100() {", "    u32 a = f();", "    if (a) {", "        CVector3D v;", "        h(&v);",
               "    } else {", "        h(0);", "    }", "}"]
        out = permute.mutate(src, 1, 7, random.Random(0), "hoist")
        self.assertEqual(out[2:5], ["    CVector3D v;", "    if (a) {", "        h(&v);"])

    def test_a_change_with_no_place_is_none(self):
        only = "void fn_7100000100() {\n    return;\n}\n".split("\n")
        for kind in set(permute.SCOPE_KINDS) - {"scope", "hoist", "unscope"}:
            self.assertIsNone(permute.mutate(only, 1, 1, random.Random(0), kind), kind)

    def test_the_first_pass_offers_each_one_change_text_once_per_kind(self):
        lo, hi = permute.body_span(SRC, "7100000100")
        seen = list(permute.neighbours(SRC, [(lo, hi)], permute.KINDS))
        self.assertIn("        self->c = b + a;", [x[8] for x in seen])        # commute
        self.assertIn("    self->d = 0;", [x[7] for x in seen])                 # stmts: the if and its neighbour
        self.assertIn("    if (b > a) {", [x[7] for x in seen])                 # compare
        self.assertTrue(all(x != SRC for x in seen))


class Targets(unittest.TestCase):
    INDEX = [{"file": "drafts/game/A/fn_7100000100.cpp", "address": "0x7100000100", "difference": "conditions"},
             {"file": "drafts/game/B/fn_7100000200.cpp", "address": "0x7100000200",
              "difference": "registers or order"},
             {"file": "drafts/game/C/fn_7100000300.cpp", "address": "0x7100000300",
              "difference": "registers or order"}]

    def args(self, *files, drafts=True):
        return type("Args", (), {"files": [str(permute.ROOT / f) for f in files], "drafts": drafts,
                                 "minor": False})()

    def test_drafts_alone_is_every_registers_or_order_row(self):
        self.assertEqual(permute.targets(self.args(), self.INDEX),
                         [("drafts/game/B/fn_7100000200.cpp", "7100000200"),
                          ("drafts/game/C/fn_7100000300.cpp", "7100000300")])

    def test_drafts_with_a_file_is_that_file_only(self):
        # the bug of 2026-11: `--drafts FILE` ran every draft and the file besides
        self.assertEqual(permute.targets(self.args("drafts/game/A/fn_7100000100.cpp"), self.INDEX),
                         [("drafts/game/A/fn_7100000100.cpp", "7100000100")])
        self.assertEqual(permute.targets(self.args("drafts/game/C/fn_7100000300.cpp:0x7100000300"), self.INDEX),
                         [("drafts/game/C/fn_7100000300.cpp", "7100000300")])
        self.assertEqual(permute.targets(self.args("drafts/game/D/fn_7100000400.cpp"), self.INDEX),
                         [("drafts/game/D/fn_7100000400.cpp", None)])

    def test_files_alone_are_themselves(self):
        self.assertEqual(permute.targets(self.args("src/a.cpp", drafts=False), self.INDEX), [("src/a.cpp", None)])


class Search(unittest.TestCase):
    WANT = "    u32 b = self->b;"

    def cost(self, lines):
        # the stand-in for the compiler: the function "matches" when b is loaded before a
        body = lines[slice(*[x + k for k, x in zip((0, 1), permute.body_span(lines, "7100000100"))])]
        if not any(line.strip().startswith("return") for line in body):
            return None, False
        ok = body.index(self.WANT) < body.index("    u32 a = self->a;") if self.WANT in body and \
            "    u32 a = self->a;" in body else False
        return (0 if ok else 2), ok

    def test_the_search_stops_at_a_match(self):
        row = permute.search(SRC, "7100000100", self.cost, 400, random.Random(3))
        self.assertTrue(row["matched"])
        self.assertEqual((row["start"], row["best"]), (2, 0))
        self.assertLessEqual(row["tries"], 400)
        self.assertTrue(self.cost(row["lines"])[1])

    def test_a_function_that_matches_or_has_no_body_is_not_searched(self):
        done = permute.search(SRC, "7100000100", lambda lines: (0, True), 10, random.Random(0))
        self.assertEqual((done["note"], done["tries"]), ("already matches", 0))
        none = permute.search(SRC, "7100000300", lambda lines: (5, False), 10, random.Random(0))
        self.assertEqual(none["note"], "no body found")
        broken = permute.search(SRC, "7100000100", lambda lines: (None, False), 10, random.Random(0))
        self.assertEqual(broken["note"], "does not build")


class Readable(unittest.TestCase):
    def test_changes_the_match_does_not_need_are_put_back(self):
        match = list(SRC)
        match[5], match[6] = match[6], match[5]            # the change that matters
        match[7] = "    if (b > a) {"                      # two the search picked up on the way
        match[8] = "        self->c = b + a;"

        def matches(lines):
            a, b = "    u32 a = self->a;", "    u32 b = self->b;"
            text = "\n".join(lines)
            if lines.count(a) != 1 or lines.count(b) != 1 or text.count("{") != text.count("}"):
                return False                               # half a move put back, a brace lost: does not build
            return lines.index(b) < lines.index(a)
        small = permute.minimise(SRC, match, matches)
        self.assertEqual(small[7:9], SRC[7:9])
        self.assertTrue(matches(small))
        self.assertNotEqual(small, SRC)

    def test_half_a_move_is_never_put_back(self):
        # `self->d = 0;` moved to the top of the body. A compiler takes the store written twice (the first is
        # dead), so a stand-in that only looks at where the last one is must not be offered the doubled text.
        match = list(SRC)
        match.insert(5, match.pop(10))
        seen = []

        def matches(lines):
            seen.append(lines.count("    self->d = 0;"))
            return True
        small = permute.minimise(SRC, match, matches)
        self.assertEqual(set(seen), {1})
        self.assertEqual(small, SRC)                       # the whole move could go back, and did

    def test_a_line_left_behind_that_does_nothing_goes(self):
        match = list(SRC)
        match[5], match[6] = match[6], match[5]
        match.insert(7, "    a = self->a;")                # what a split and a put-back leave: assigned twice

        def matches(lines):
            a, b = "    u32 a = self->a;", "    u32 b = self->b;"
            return lines.count(a) == 1 and lines.count(b) == 1 and lines.index(b) < lines.index(a)
        small = permute.minimise(SRC, match, matches)
        self.assertNotIn("    a = self->a;", small)
        self.assertEqual(len(small), len(SRC))

    def test_a_split_declaration_is_merged_again_where_the_match_survives(self):
        lines = list(SRC)
        lines[5:7] = ["    u32 a;", "    u32 b = self->b;", "    a = self->a;"]
        merged = permute.merge_declarations(lines, "7100000100", lambda x: True)
        self.assertEqual(merged[5:7], ["    u32 b = self->b;", "    u32 a = self->a;"])
        kept = permute.merge_declarations(lines, "7100000100", lambda x: False)
        self.assertEqual(kept, lines)
        # a use between the declaration and the assignment keeps them apart
        used = list(SRC)
        used[5:7] = ["    u32 a;", "    u32 b = Use(&a);", "    a = self->a;"]
        self.assertEqual(permute.merge_declarations(used, "7100000100", lambda x: True), used)

    def test_a_match_goes_into_the_file_without_its_note(self):
        match = list(SRC)
        match[5], match[6] = match[6], match[5]
        new, removed = permute.put_back(SRC, match, "7100000100")
        self.assertEqual(removed, 2)
        self.assertEqual(new[:3], ["// A comment.", "void fn_7100000100(UnkA* self);", "void fn_7100000100(UnkA* self) {"])
        self.assertEqual(new[3:5], ["    u32 b = self->b;", "    u32 a = self->a;"])
        self.assertEqual(new[-5:], SRC[-5:])               # the next function is untouched
        with self.assertRaises(ValueError):
            permute.put_back(SRC, match, "7100000300")


class OutDir(unittest.TestCase):
    """--out: a run of its own keeps an earlier run's results.json and matches."""

    def setUp(self):
        self.saved = permute.OUT

    def tearDown(self):
        permute.OUT = self.saved

    def test_a_relative_directory_is_under_the_repository_and_shown_so(self):
        permute.set_out("build/permute2")
        self.assertEqual(permute.OUT, permute.ROOT / "build" / "permute2")
        self.assertEqual(permute.shown(permute.OUT), "build/permute2")

    def test_an_absolute_directory_is_itself(self):
        with tempfile.TemporaryDirectory() as tmp:
            permute.set_out(tmp)
            self.assertEqual(permute.OUT, Path(tmp))
            self.assertEqual(permute.shown(permute.OUT), Path(tmp).as_posix())

    def test_write_back_points_at_it(self):
        with tempfile.TemporaryDirectory() as tmp:
            permute.set_out(tmp)
            row = {"file": "src/none.cpp", "address": "7100000100", "matched": True, "header": "include/x.h"}
            from contextlib import redirect_stdout
            from io import StringIO
            out = StringIO()
            with redirect_stdout(out):
                permute.write_back([row])
            self.assertIn(f"{Path(tmp).as_posix()}/7100000100.h", out.getvalue())


class Closer(unittest.TestCase):
    """A function the search brings closer without matching: its best text is kept, since nothing is written back."""

    def test_the_best_text_is_left_beside_the_matches(self):
        from unittest import mock
        with tempfile.TemporaryDirectory() as tmp:
            root = Path(tmp).resolve()
            (root / "drafts").mkdir()
            (root / "drafts" / "fn_7100000100.cpp").write_text("\n".join(SRC), encoding="utf-8")
            a, b = "    u32 a = self->a;", "    u32 b = self->b;"

            def cost(lines, *args, **kw):   # b loaded first is closer (3), never a match; the start is 5
                return (3 if lines.index(b) < lines.index(a) else 5, False) if a in lines and b in lines else (4, False)
            with mock.patch.object(permute, "ROOT", root), mock.patch.object(permute, "OUT", root / "out"), \
                    mock.patch.object(permute, "compiled_cost", cost), \
                    mock.patch.dict(permute._state, {"orig": object(), "names": {}}):
                row = permute._run(("2.1.0", "drafts/fn_7100000100.cpp", "7100000100", 40, 3, permute.KINDS))
                self.assertEqual((row["matched"], row["start"], row["best"]), (False, 5, 3))
                self.assertEqual(row["closer"], "out/7100000100.closer.cpp")
                text = (root / "out" / "7100000100.closer.cpp").read_text(encoding="utf-8").split("\n")
                self.assertEqual(cost(text)[0], 3)                  # the text the `best` figure is of
                self.assertEqual((root / "drafts" / "fn_7100000100.cpp").read_text(encoding="utf-8"),
                                 "\n".join(SRC))                   # nothing written back


class Limits(unittest.TestCase):
    """#1174, T6: every compile goes through tools/dread/limited.py under --compile-timeout and --compile-memory, and
    a compile a limit stopped is reported as such: the function's note when it was its own text, a count by reason
    of the candidates it stopped otherwise."""

    def setUp(self):
        from unittest import mock
        import subprocess
        from dread import limited
        self.mock, self.subprocess, self.limited = mock, subprocess, limited
        self.seen = []
        self.saved = list(permute.LIMITS), permute.OUT
        self.addCleanup(self.restore)
        for patch in (mock.patch.object(buildcfg, "cxx_command", lambda src, obj, extra=None: ["clang", str(src)]),):
            patch.start()
            self.addCleanup(patch.stop)

    def restore(self):
        permute.LIMITS[:], permute.OUT = self.saved
        permute.STOPPED.clear()

    def fake(self, ok_calls: int, err):
        """A stand-in for limited.run: the first ok_calls compiles succeed, every later one is stopped by err."""
        def run(cmd, timeout, memory=None, **kw):
            self.seen.append((timeout, memory))
            if len(self.seen) <= ok_calls:
                return self.subprocess.CompletedProcess(cmd, 0, "", "")
            raise err(cmd, timeout, memory)
        return run

    def test_a_person_s_text_has_the_long_limit(self):
        self.restore()
        self.assertEqual(permute.LIMITS, [self.limited.COMPILE_TIMEOUT, self.limited.COMPILE_MEMORY])

    def test_the_limits_reach_every_compile_and_a_worker(self):
        with tempfile.TemporaryDirectory() as tmp:
            permute.init_worker(tmp, 7.0, 300)
            self.assertEqual((permute.OUT, permute.LIMITS), (Path(tmp), [7.0, 300]))
        timeout = lambda cmd, t, m: self.subprocess.TimeoutExpired(cmd, t)   # noqa: E731
        with self.mock.patch.object(permute.limited, "run", self.fake(1, timeout)):
            self.assertTrue(permute.builds(Path("t.cpp"), Path("t.o")))
            self.assertFalse(permute.builds(Path("t.cpp"), Path("t.o"), permute.STRICT))
        self.assertEqual(self.seen, [(7.0, 300), (7.0, 300)])
        self.assertEqual(permute.STOPPED, ["did not compile in 7 s (killed)"])

    def run_one(self, fake) -> dict:
        def cost(lines, work, addr, extra=(), header=None):   # compiled_cost's build, then a made-up grade
            return (5, False) if permute.builds(work / "t.cpp", work / "t.o", extra) else (None, False)
        with tempfile.TemporaryDirectory() as tmp:
            root = Path(tmp).resolve()
            (root / "drafts").mkdir()
            (root / "drafts" / "fn_7100000100.cpp").write_text("\n".join(SRC), encoding="utf-8")
            with self.mock.patch.object(permute, "ROOT", root), self.mock.patch.object(permute, "OUT", root / "out"), \
                    self.mock.patch.object(permute, "compiled_cost", cost), \
                    self.mock.patch.object(permute.limited, "run", fake), \
                    self.mock.patch.dict(permute._state, {"orig": object(), "names": {}}):
                return permute._run(("2.1.0", "drafts/fn_7100000100.cpp", "7100000100", 20, 3, permute.KINDS))

    def test_a_function_whose_own_text_is_stopped_says_why(self):
        permute.set_limits(60.0, 300)
        large = lambda cmd, t, m: self.limited.MemoryLimitExceeded(cmd, m)   # noqa: E731
        row = self.run_one(self.fake(0, large))
        self.assertEqual(row["note"], "exceeded the memory limit (300 MiB)")   # not "does not build"
        self.assertEqual(row["stopped"], {"exceeded the memory limit (300 MiB)": 2})   # the strict probe and the start

    def test_candidates_a_limit_stopped_are_counted_by_reason(self):
        permute.set_limits(10.0, 4096)
        slow = lambda cmd, t, m: self.subprocess.TimeoutExpired(cmd, t)   # noqa: E731
        row = self.run_one(self.fake(2, slow))   # the strict probe and the start build; every candidate is stopped
        self.assertNotIn("note", row)
        self.assertEqual((row["start"], row["built"]), (5, 0))
        self.assertEqual(row["stopped"], {"did not compile in 10 s (killed)": len(self.seen) - 2})   # each of them
        self.assertGreater(len(self.seen), 2)
        # and a text that does not compile is still that, with nothing stopped
        permute.STOPPED.clear()
        failing = self.run_one(lambda cmd, timeout, memory=None, **kw: self.subprocess.CompletedProcess(cmd, 1, "",
                                                                                                         "error: x"))
        self.assertEqual(failing["note"], "does not build")
        self.assertNotIn("stopped", failing)


@unittest.skipUnless(HAVE_COMPILER, "needs the project compiler")
class ReadBeforeSet(unittest.TestCase):
    """What the search may not accept however well it matches: a text that reads a variable before it is set."""
    CLEAN = "int f(int* p) {\n    int* first = p;\n    int* limit = first + 64;\n    return *limit;\n}\n"
    UNSET = "int f(int* p) {\n    int* first;\n    int* limit = 64 + first;\n    first = p;\n    return *limit;\n}\n"

    def builds(self, text, extra):
        with tempfile.TemporaryDirectory() as tmp:
            src = Path(tmp) / "t.cpp"
            src.write_text(text, encoding="utf-8")
            return permute.builds(src, Path(tmp) / "t.o", extra)

    def test_the_compiler_takes_it_and_the_strict_flags_do_not(self):
        self.assertTrue(self.builds(self.CLEAN, permute.STRICT))
        self.assertTrue(self.builds(self.UNSET, []))            # which is why it could match
        self.assertFalse(self.builds(self.UNSET, permute.STRICT))


if __name__ == "__main__":
    unittest.main()
