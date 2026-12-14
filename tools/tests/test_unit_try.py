"""tools/unit_try.py: the text side (top-level items of a module, definitions turned into declarations, the owner
of a static, the order of a made-up unit's functions and statics, which sources a unit takes) and the limits on its
compiles, with a stand-in for tools/dread/limited.py's run. No compiler and no game data."""
import contextlib
import io
import subprocess
import unittest
from unittest import mock

from tools.tests import _path  # noqa: F401
import unit_try as ut

MODULE = """; ModuleID = 'unit.cpp'
target triple = "aarch64-none-elf"

%struct.Foo = type { i64 }
$_ZN3Foo3GetEv = comdat any

@_ZZ13fn_7100000100P3FooE5s_key = internal global %struct.Foo zeroinitializer, align 8
@_ZGVZ13fn_7100000100P3FooE5s_key = internal global i64 0, align 8
@g_unk_7101000000 = external global i32, align 4
@_ZN3FooC1Ev = unnamed_addr alias void (%struct.Foo*), void (%struct.Foo*)* @_ZN3FooC2Ev

define void @_Z13fn_7100000100P3Foo(%struct.Foo*) #0 {
  ret void
}

define linkonce_odr hidden i64 @_ZN3Foo3GetEv(%struct.Foo*) #0 comdat align 2 {
  ret i64 0
}

define void @_ZN3FooC2Ev(%struct.Foo*) unnamed_addr #0 align 2 {
  ret void
}

declare void @_Z13fn_7100000200v() #1

attributes #0 = { noinline }
"""


def names(entities, kind):
    return [e.name for e in entities if e.kind == kind]


class Text(unittest.TestCase):
    def test_a_module_splits_into_its_definitions_and_globals_and_renders_back(self):
        es = ut.parse(MODULE)
        self.assertEqual(names(es, "define"), ["_Z13fn_7100000100P3Foo", "_ZN3Foo3GetEv", "_ZN3FooC2Ev"])
        # An alias and an external global are globals of the module, but only definitions of variables move.
        self.assertEqual(names(es, "global"), ["_ZZ13fn_7100000100P3FooE5s_key", "_ZGVZ13fn_7100000100P3FooE5s_key",
                                               "g_unk_7101000000"])
        self.assertEqual(ut.render(es), MODULE)

    def test_a_quoted_name_is_read_without_its_quotes(self):
        es = ut.parse('@"a b" = internal global i32 0\ndefine void @"x y"() {\n  ret void\n}\n')
        self.assertEqual((names(es, "global"), names(es, "define")), (["a b"], ["x y"]))

    def test_a_definition_becomes_a_declaration_without_linkage_comdat_section_or_personality(self):
        header = "define linkonce_odr hidden i64 @_ZN3Foo3GetEv(%struct.Foo*) #0 comdat align 2 {"
        self.assertEqual(ut.declaration(header), "declare hidden i64 @_ZN3Foo3GetEv(%struct.Foo*) #0 align 2")
        self.assertEqual(ut.declaration('define internal void @f(i8*) #1 section ".text.x" comdat($g) {'),
                         "declare void @f(i8*) #1")
        self.assertEqual(ut.declaration("define void @g() #0 personality i8* bitcast (i32 (...)* @p to i8*) {"),
                         "declare void @g() #0")
        with self.assertRaises(ValueError):
            ut.declaration("declare void @g()")

    def test_drop_bodies_keeps_the_rest(self):
        es = ut.drop_bodies(ut.parse(MODULE), {"_Z13fn_7100000100P3Foo"})
        self.assertEqual(names(es, "define"), ["_ZN3Foo3GetEv", "_ZN3FooC2Ev"])
        self.assertIn("declare void @_Z13fn_7100000100P3Foo(%struct.Foo*) #0", ut.render(es).splitlines())

    def test_local_definitions_are_internal_or_private(self):
        self.assertTrue(ut.is_local("define internal void @f() #0 {"))
        self.assertTrue(ut.is_local("define private void @f() #0 {"))
        for linkage in ("", "dso_local ", "linkonce_odr ", "weak_odr "):
            self.assertFalse(ut.is_local(f"define {linkage}void @f() #0 {{"), linkage)

    def test_inline_definitions_are_linkonce_or_weak(self):
        for linkage in ("linkonce_odr", "linkonce", "weak_odr", "weak"):
            self.assertTrue(ut.is_inline(f"define {linkage} hidden void @f() #0 comdat {{"), linkage)
        for linkage in ("", "internal ", "dso_local "):
            self.assertFalse(ut.is_inline(f"define {linkage}void @f() #0 {{"), linkage)

    def test_a_source_keeps_its_own_inline_helpers_under_private_names(self):
        es = ut.privatize(ut.parse(MODULE), {"_ZN3Foo3GetEv"}, ".unit2")
        text = ut.render(es)
        # The linkage stays (the compiler inlines it as before); the comdat goes with the old name.
        self.assertIn("define linkonce_odr hidden i64 @_ZN3Foo3GetEv.unit2(%struct.Foo*) #0 align 2 {", text)
        self.assertEqual(names(es, "define")[1], "_ZN3Foo3GetEv.unit2")
        es = ut.parse("define void @a() {\n  call void @h()\n  call void @hx()\n  ret void\n}\n"
                      'define linkonce_odr void @h() comdat {\n  ret void\n}\n@v = global void ()* @h\n'
                      'define weak_odr void @"q r"() {\n  ret void\n}\n')
        text = ut.render(ut.privatize(es, {"h", "q r"}, ".unit1"))
        self.assertIn("call void @h.unit1()", text)
        self.assertIn("call void @hx()", text)
        self.assertIn("@v = global void ()* @h.unit1", text)
        self.assertIn('define weak_odr void @"q r.unit1"()', text)
        self.assertRegex("_ZN3Foo3GetEv.unit12", ut.PRIVATE)

    def test_an_aliased_function_is_named(self):
        self.assertEqual(ut.aliasees(ut.parse(MODULE)), {"_ZN3FooC2Ev"})

    def test_the_owner_of_a_static_and_its_guard(self):
        fns = ["_Z13fn_7100000100P3Foo", "_Z13fn_7100000100P3Fo", "_ZN3Foo3GetEv"]
        self.assertEqual(ut.owner("_ZZ13fn_7100000100P3FooE5s_key", fns), "_Z13fn_7100000100P3Foo")
        self.assertEqual(ut.owner("_ZGVZ13fn_7100000100P3FooE5s_key", fns), "_Z13fn_7100000100P3Foo")
        self.assertEqual(ut.owner("_ZZN3Foo3GetEvE1s", fns), "_ZN3Foo3GetEv")
        self.assertIsNone(ut.owner("g_unk_7101000000", fns))
        self.assertIsNone(ut.owner("_ZZ13fn_7100000300vE1s", fns))


def unit(*items):
    """A merged module of definitions (`f:<name>`) and statics (`g:<name>`), in the link's order."""
    lines = []
    for it in items:
        kind, name = it.split(":")
        lines += [f"define void @{name}() {{", "}"] if kind == "f" else [f"@{name} = internal global i64 0"]
    return ut.parse("\n".join(lines) + "\n")


# A made-up unit: source 0 (key 0x100) defines A at 0x100 and C at 0x300, each with a static and its guard;
# source 1, a draft (key 0x200), defines B at 0x200 with its static. The link put the draft last and, for A, the
# guard before the static; the sources made each static before its guard.
FNS = {"_Z1Av": 0x100, "_Z1Bv": 0x200, "_Z1Cv": 0x300}
LINKED = unit("f:_Z1Av", "f:_Z1Cv", "f:_Z1Bv", "g:_ZGVZ1AvE1s", "g:_ZZ1AvE1s", "g:_ZZ1CvE1s", "g:_ZGVZ1CvE1s",
              "g:_ZZ1BvE1s", "g:_ZGVZ1BvE1s")
ORIGIN = {"_Z1Av": (0, 0), "_ZZ1AvE1s": (0, 1), "_ZGVZ1AvE1s": (0, 2), "_Z1Cv": (0, 3), "_ZZ1CvE1s": (0, 4),
          "_ZGVZ1CvE1s": (0, 5), "_Z1Bv": (1, 0), "_ZZ1BvE1s": (1, 1), "_ZGVZ1BvE1s": (1, 2)}


class Order(unittest.TestCase):
    def test_merge_puts_the_drafts_statics_between_its_neighbours_in_each_sources_own_order(self):
        es = ut.reorder(LINKED, FNS, ORIGIN, [0x100, 0x200])
        self.assertEqual(names(es, "define"), ["_Z1Av", "_Z1Bv", "_Z1Cv"])
        self.assertEqual(names(es, "global"), ["_ZZ1AvE1s", "_ZGVZ1AvE1s", "_ZZ1BvE1s", "_ZGVZ1BvE1s",
                                               "_ZZ1CvE1s", "_ZGVZ1CvE1s"])

    def test_merge_keeps_a_source_whose_order_is_not_its_addresses(self):
        # The source defines C before A (the original's text puts A first: it was named first): kept as written.
        origin = dict(ORIGIN, _Z1Cv=(0, 0), _ZZ1CvE1s=(0, 1), _ZGVZ1CvE1s=(0, 2), _Z1Av=(0, 3), _ZZ1AvE1s=(0, 4),
                      _ZGVZ1AvE1s=(0, 5))
        es = ut.reorder(LINKED, FNS, origin, [0x100, 0x200])
        # The draft's B (0x200) goes after A (0x100), the function before it in the original's text.
        self.assertEqual(names(es, "global"), ["_ZZ1CvE1s", "_ZGVZ1CvE1s", "_ZZ1AvE1s", "_ZGVZ1AvE1s",
                                               "_ZZ1BvE1s", "_ZGVZ1BvE1s"])
        self.assertEqual(ut.reorder(LINKED, FNS, origin, [0x100, 0x200], "address")[3].name, "_ZZ1AvE1s")

    def test_address_sorts_by_owner_and_link_keeps_sources_whole(self):
        g = names(ut.reorder(LINKED, FNS, ORIGIN, [0x100, 0x200], "address"), "global")
        self.assertEqual(g, ["_ZZ1AvE1s", "_ZGVZ1AvE1s", "_ZZ1BvE1s", "_ZGVZ1BvE1s", "_ZZ1CvE1s", "_ZGVZ1CvE1s"])
        g = names(ut.reorder(LINKED, FNS, ORIGIN, [0x100, 0x200], "link"), "global")
        self.assertEqual(g, ["_ZZ1AvE1s", "_ZGVZ1AvE1s", "_ZZ1CvE1s", "_ZGVZ1CvE1s", "_ZZ1BvE1s", "_ZGVZ1BvE1s"])

    def test_a_global_without_an_owner_follows_the_one_its_source_made_before_it(self):
        linked = unit("f:_Z1Av", "f:_Z1Bv", "f:_Z1Cv", "g:_ZZ1AvE1s", "g:s_file", "g:_ZZ1CvE1s", "g:_ZZ1BvE1s")
        origin = {"_ZZ1AvE1s": (0, 1), "s_file": (0, 2), "_ZZ1CvE1s": (0, 4), "_ZZ1BvE1s": (1, 1)}
        g = names(ut.reorder(linked, FNS, origin, [0x100, 0x200]), "global")
        self.assertEqual(g, ["_ZZ1AvE1s", "s_file", "_ZZ1BvE1s", "_ZZ1CvE1s"])

    def test_other_items_stay_in_place(self):
        es = ut.parse(MODULE)
        out = ut.reorder(es, {}, {}, [], "address")
        self.assertEqual([e.lines for e in out if e.kind == "other"], [e.lines for e in es if e.kind == "other"])


class Sources(unittest.TestCase):
    def test_a_unit_takes_the_sources_the_cache_maps_into_it_and_new_ones_by_their_text(self):
        cache = {"src/a.cpp": [0x7100000100, 0x7100000900], "src/b.cpp": [0x7100000900], "src/c.cpp": []}
        texts = {"src/new.cpp": "void fn_7100000180(UnkA* self) {}", "src/other.cpp": "void fn_7100000900();",
                 "src/c.cpp": "void fn_7100000180();"}
        self.assertEqual(ut.unit_sources(cache, texts, 0x7100000100, 0x7100000200), ["src/a.cpp", "src/new.cpp"])

    def test_a_source_is_kept_whole_when_half_its_functions_are_the_units(self):
        self.assertTrue(ut.keeps_whole([0x100, 0x150, 0x900, None], 0x100, 0x200))
        self.assertFalse(ut.keeps_whole([0x100, 0x900, 0x950], 0x100, 0x200))
        self.assertFalse(ut.keeps_whole([None], 0x100, 0x200))



class Limits(unittest.TestCase):
    """#1174, T6: every compile goes through tools/dread/limited.py under --compile-timeout and --compile-memory; a
    source a limit stopped is a build failure that names the limit, another draft is left out naming it."""

    def setUp(self):
        self.saved = list(ut.LIMITS)
        self.addCleanup(lambda: ut.LIMITS.__setitem__(slice(None), self.saved))
        self.seen = []

    def outcome(self, result):
        def run(cmd, timeout, memory=None, **kw):
            self.seen.append((timeout, memory))
            if isinstance(result, Exception):
                raise result
            return result
        with mock.patch.object(ut.limited, "run", run):
            return ut.compile_error(["clang"])

    def test_the_limits_reach_the_compile_and_a_limit_hit_is_its_own_reason(self):
        self.assertEqual(ut.LIMITS, [60.0, 4096])
        ut.LIMITS[:] = [7.0, 300]
        self.assertEqual(self.outcome(subprocess.CompletedProcess([], 0, "", "")), (None, None))
        self.assertEqual(self.outcome(subprocess.CompletedProcess([], 1, "", "a.cpp:1: error: x\n")),
                         (None, "a.cpp:1: error: x\n"))
        self.assertEqual(self.outcome(subprocess.TimeoutExpired(["clang"], 7.0)),
                         ("did not compile in 7 s (killed)", None))
        self.assertEqual(self.outcome(ut.limited.MemoryLimitExceeded(["clang"], 300)),
                         ("exceeded the memory limit (300 MiB)", None))
        self.assertEqual(self.seen, [(7.0, 300)] * 4)

    def test_a_stopped_source_fails_the_build_and_a_stopped_draft_is_left_out_with_the_reason(self):
        jobs = [(ut.ROOT / "src" / "a.cpp", "src"), (ut.ROOT / "drafts" / "b.cpp", "draft"),
                (ut.ROOT / "drafts" / "c.cpp", "draft")]
        out = io.StringIO()
        with contextlib.redirect_stdout(out):
            built = ut.sort_outcomes([(None, None), ("exceeded the memory limit (4096 MiB)", None),
                                      (None, "c.cpp:1: error: x\n")], jobs)
        self.assertEqual(built, [True, False, False])
        self.assertEqual(out.getvalue(), "  left out: drafts/b.cpp (exceeded the memory limit (4096 MiB))\n"
                                         "  left out: drafts/c.cpp (does not compile)\n")
        out = io.StringIO()
        with contextlib.redirect_stdout(out):
            built = ut.sort_outcomes([("did not compile in 60 s (killed)", None), (None, None), (None, None)], jobs)
        self.assertIsNone(built)
        self.assertEqual(out.getvalue(), "BUILD FAILED src/a.cpp: did not compile in 60 s (killed)\n")

        def slow(cmd, timeout, memory=None, **kw):
            raise subprocess.TimeoutExpired(cmd, timeout)
        out = io.StringIO()
        with contextlib.redirect_stdout(out), mock.patch.object(ut.limited, "run", slow):
            self.assertFalse(ut.run(["clang"], "the link"))
        self.assertEqual(out.getvalue(), "BUILD FAILED the link: did not compile in 60 s (killed)\n")


if __name__ == "__main__":
    unittest.main()
