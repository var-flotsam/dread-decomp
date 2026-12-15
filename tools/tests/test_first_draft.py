"""tools/match_batch.py's first-draft pool and tools/dread/first_draft.py: which functions are chosen, what a
request carries and how a batch's requests share a cached prefix, the output cap, the reading screen (a test per
hidden offset form and for the prefix test), harvest grading into src/ and drafts/, the cut-off count and the
band stop rule. Made-up functions, units and sources and a fake listing source: no network, no key, no game
data, no compiler."""
import csv
import io
import json
import tempfile
import unittest
from pathlib import Path
from types import SimpleNamespace
from unittest import mock

from tools.tests import _path  # noqa: F401
import drafts
import match_batch as mb
import name_batch as nb
from dread import first_draft as fd

A, B, C, D = 0x7100000100, 0x7100000200, 0x7100000300, 0x7100009000


def row(address, size, status="U", name=None, subsystem="game", source="unknown"):
    return {"address": f"0x{address:x}", "size": str(size), "name": name or f"fn_{address:x}",
            "name_source": source, "subsystem": subsystem, "status": status}


ROWS = [row(A, 300), row(B, 260, name="CFoo::Update", source="reflection"), row(C, 600),
        row(D, 280, subsystem="engine/snd"), row(0x7100000400, 280, status="O"),
        row(0x7100000500, 300, name="<EXTERNAL>::memcpy"), row(0x7100000600, 270)]
UNITS = [{"index": 7, "start": "0x7100000000", "end": "0x7100001000", "start_i": 0x7100000000,
          "end_i": 0x7100001000, "functions": 7, "bytes": 2000, "init_fn": "", "class_hint": "CFoo",
          "hint_source": "reflection", "confidence": "high"},
         {"index": 9, "start": "0x7100009000", "end": "0x710000a000", "start_i": 0x7100009000,
          "end_i": 0x710000a000, "functions": 1, "bytes": 280, "init_fn": "", "class_hint": "",
          "hint_source": "", "confidence": "low"}]


def unit_of(a):
    return next((u for u in UNITS if u["start_i"] <= a < u["end_i"]), None)


class FakeListing:
    """The listing source tests use: made-up instructions and references, no dump."""

    def __init__(self, refs=None, lines=4):
        self._refs = refs or {}
        self.lines = lines
        self.asked: list[int] = []

    def code(self, a):
        return b"\0" * 16

    def listing(self, a):
        return "\n".join(f"{a + 4 * i:x}: made-up instruction {i}" for i in range(self.lines))

    def refs(self, a):
        self.asked.append(a)
        return self._refs.get(a, {"calls": set(), "imports": set(), "globals": set()})


class Selection(unittest.TestCase):
    def pool(self):
        return fd.never_attempted(ROWS, drafted={0x7100000600})

    def test_never_attempted_leaves_out_matched_imports_and_drafted(self):
        self.assertEqual(sorted(f["address"] for f in self.pool()), [A, B, C, D])

    def test_band_and_smallest_first(self):
        got = fd.select(self.pool(), band=fd.parse_band("256-511"), per_unit=1)
        self.assertEqual([f["address"] for f in got], [B, D, A])
        with self.assertRaises(SystemExit):
            fd.parse_band("511-256")

    def test_subsystem_unit_ready_and_limit(self):
        pool = self.pool()
        self.assertEqual([f["address"] for f in fd.select(pool, subsystem="engine", per_unit=1)], [D])
        self.assertEqual([f["address"] for f in fd.select(pool, unit="9", unit_of=unit_of, per_unit=1)], [D])
        self.assertEqual([f["address"] for f in fd.select(pool, unit="CFoo", unit_of=unit_of, per_unit=1)],
                         [B, A, C])
        self.assertEqual([f["address"] for f in fd.select(pool, ready={A, C}, per_unit=1)], [A, C])
        self.assertEqual(len(fd.select(pool, limit=2, per_unit=1)), 2)
        self.assertEqual(len(fd.select(pool, limit=0, per_unit=1)), 4)

    def test_local_static_is_asked_only_of_what_the_other_filters_keep(self):
        src = FakeListing({A: {"calls": set(), "imports": {"__cxa_guard_acquire"}, "globals": set()}})
        test = lambda a: bool(set(fd.GUARD_IMPORTS) & src.refs(a)["imports"])  # noqa: E731
        got = fd.select(self.pool(), band=(256, 400), local_static=test, per_unit=1)
        self.assertEqual([f["address"] for f in got], [B, D])
        self.assertEqual(sorted(src.asked), [A, B, D])

    def test_per_unit_takes_a_unit_at_a_time(self):
        pool = [{"address": a, "size": s, "name": "", "subsystem": "game"}
                for a, s in ((0x7100000100, 10), (0x7100009000, 11), (0x7100000200, 12), (0x7100009100, 13),
                             (0x7100000300, 14), (0x7100000400, 15))]
        got = fd.select(pool, unit_of=unit_of, per_unit=2, limit=0)
        self.assertEqual([f["unit"] for f in got], [7, 7, 9, 9])
        got = fd.select(pool, unit_of=unit_of, per_unit=3, limit=0)
        self.assertEqual([f["unit"] for f in got], [7, 7, 7, 9, 9])

    def test_whole_units_cuts_a_batch_on_unit_boundaries(self):
        pool = [{"address": a, "size": s, "name": "", "subsystem": "game"}
                for a, s in ((0x7100009000, 10), (0x7100000200, 12), (0x7100009100, 13), (0x7100000300, 14),
                             (0x7100000400, 15), (0x7100000100, 16))]
        # the unit with the most functions first, whole, whatever --per-unit says
        got = fd.select(pool, unit_of=unit_of, per_unit=2, limit=0, whole_units=True)
        self.assertEqual([f["unit"] for f in got], [7, 7, 7, 7, 9, 9])
        # a unit that would pass the limit waits for the next batch; a unit larger than the limit goes alone
        self.assertEqual([f["unit"] for f in fd.select(pool, unit_of=unit_of, limit=5, whole_units=True)], [7] * 4)
        self.assertEqual([f["unit"] for f in fd.select(pool, unit_of=unit_of, limit=3, whole_units=True)], [7] * 4)
        rest = fd.select(pool, unit_of=unit_of, limit=5, whole_units=True, skip={f["address"] for f in got[:4]})
        self.assertEqual([f["unit"] for f in rest], [9, 9])
        self.assertEqual(fd.shared_units(got), {"requests": 6, "shared": 6, "units": 2, "largest": 4})
        self.assertEqual(fd.shared_units(got[3:5]), {"requests": 2, "shared": 0, "units": 0, "largest": 0})


class OutputCap(unittest.TestCase):
    def test_grows_with_the_function_inside_its_bounds(self):
        self.assertEqual(fd.max_tokens_for_size(16, 4), 32_000)
        self.assertGreater(fd.max_tokens_for_size(1200, 4), fd.max_tokens_for_size(300, 4))
        self.assertGreater(fd.max_tokens_for_size(500, 4), 32_000)
        self.assertEqual(fd.max_tokens_for_size(100_000, 4), 64_000)

    def test_grows_with_what_the_function_refers_to(self):
        self.assertEqual(fd.max_tokens_for_size(260, 4, refs=4), fd.max_tokens_for_size(260, 4))
        self.assertGreater(fd.max_tokens_for_size(260, 4, refs=12), fd.max_tokens_for_size(260, 4) + 10_000)
        self.assertEqual(fd.max_tokens_for_size(260, 4, refs=200), 64_000)


# ---------------------------------------------------------------------------------------------------- the screen

KNOWN = """\
struct UnkFoo {
    int count;  // 0x0
    int limit;  // 0x4
};
class CFoo {
public:
    int value;
};
struct UnkOpaque;
"""


def checks(code, old=""):
    return mb.form_checks(old, code, KNOWN + "\n// the function: fn_7100000100\n")


class Screen(unittest.TestCase):
    def test_a_typed_access_passes(self):
        self.assertEqual(checks("int fn_7100000100(UnkFoo* self) {\n    return self->limit;\n}"), "")

    def test_an_offset_through_a_byte_array(self):
        for code in ("int fn_7100000100(UnkFoo* self) {\n    return ((u8*)self)[0x4];\n}",
                     "int fn_7100000100(UnkFoo* self) {\n    return reinterpret_cast<const u8*>(self)[4];\n}"):
            self.assertIn("byte array", checks(code), code)

    def test_an_offset_through_pointer_arithmetic(self):
        for code in ("int fn_7100000100(UnkFoo* self) {\n    return ((int*)self)[1];\n}",
                     "int fn_7100000100(UnkFoo* self) {\n    return *((int*)self + 1);\n}",
                     "float fn_7100000100(void* p) {\n    return reinterpret_cast<f32*>(p)[2];\n}"):
            self.assertIn("pointer arithmetic", checks(code), code)

    def test_an_offset_through_a_byte_pointer_local(self):
        code = "int fn_7100000100(UnkFoo* self) {\n    u8* b = (u8*)self;\n    return *(int*)(b + 0x4);\n}"
        self.assertIn("an offset through", checks(code))
        self.assertEqual(fd.byte_local_offsets(nb.mask(code)), 1)

    def test_a_second_view_of_a_struct_the_file_defines(self):
        view = ("struct UnkFooView_7100000100 {\n    u8 pad_0x0[0x4];\n    int field_0x4;  // 0x4\n};\n\n"
                "int fn_7100000100(UnkFoo* self) {\n"
                "    return reinterpret_cast<UnkFooView_7100000100*>(self)->field_0x4;\n}")
        self.assertIn("second view", checks(view))
        self.assertIn("UnkFooView_7100000100 (of UnkFoo)", checks(view))
        self.assertEqual(checks(view.replace("UnkFoo* self", "UnkOpaque* self")), "")
        self.assertEqual(checks(view.replace("UnkFoo* self", "void* self")), "")

    def test_an_empty_struct_as_a_member_type(self):
        code = ("struct UnkTag_7100000100 {};\nstruct UnkView_7100000100 {\n    u8 pad_0x0[0x8];\n"
                "    UnkTag_7100000100 field_0x8;\n};\n\n"
                "int fn_7100000100(void* p) {\n    return (int)(long)&((UnkView_7100000100*)p)->field_0x8;\n}")
        self.assertIn("empty struct", checks(code))

    def test_new_types_take_placeholder_names(self):
        for code, what in (("struct TunablesView {\n    int field_0x4;\n};\nint fn_7100000100(void* p) {\n"
                            "    return ((TunablesView*)p)->field_0x4;\n}", "type TunablesView"),
                           ("struct UnkView_7100000100 {\n    u8 pad_0x0[0x4];\n    f32 speed;\n};\n"
                            "float fn_7100000100(void* p) {\n    return ((UnkView_7100000100*)p)->speed;\n}",
                            "member UnkView_7100000100::speed")):
            self.assertIn(what, checks(code))
        known_member = ("struct UnkView_7100000100 {\n    u8 pad_0x0[0x4];\n    int limit;\n};\n"
                        "int fn_7100000100(void* p) {\n    return ((UnkView_7100000100*)p)->limit;\n}")
        self.assertEqual(checks(known_member), "")

    def test_forms_the_old_text_had_are_not_counted_against_it(self):
        old = "int fn_7100000100(UnkFoo* self) {\n    return ((int*)self)[1];\n}"
        self.assertEqual(checks(old, old=old), "")
        self.assertIn("pointer arithmetic", checks(old.replace("[1]", "[1] + ((int*)self)[0]"), old=old))

    def test_a_hidden_extern_declaration_is_not_an_attribute_added(self):
        code = ('extern UnkFoo g_unk_7100200000[] __attribute__((visibility("hidden")));\n\n'
                "int fn_7100000100() {\n    return g_unk_7100200000[1].limit;\n}")
        known = KNOWN + "\n// fn_7100000100 g_unk_7100200000\n"
        self.assertEqual(mb.form_checks("", code, known), "")
        for bad in (code.replace("int fn_", "__attribute__((noinline)) int fn_"),
                    code.replace("extern UnkFoo", "#define HIDDEN __attribute__((visibility(\"hidden\")))\nextern UnkFoo")):
            self.assertIn("an attribute", mb.form_checks("", bad, known))

    VIEW = "struct UnkFooView_7100000100 {\n    u8 pad_0x0[0x4];\n    int field_0x4;  // 0x4\n};\n\n"

    def test_a_union_is_refused_unless_a_header_shown_defines_it(self):
        shown = nb.fence("include/game/UnkVariant.h", "union UnkVariant {\n    int i;  // 0x0\n    float f;  // 0x0\n};") \
            + "\n// the function: fn_7100000100\n"
        use = "float fn_7100000100(void* p) {\n    union UnkVariant* v = static_cast<UnkVariant*>(p);\n    return v->f;\n}"
        self.assertEqual(mb.form_checks("", use, shown), "")
        self.assertEqual(mb.form_checks("", use, KNOWN), "adds a union")           # nothing shown defines it
        own = "union UnkBits_7100000100 {\n    int field_0x0;  // 0x0\n    float field_0x0f;  // 0x0\n};\n" + use
        self.assertEqual(mb.form_checks("", own, shown), "adds a union")
        inside = ("struct UnkValue_7100000100 {\n    union {\n        int field_0x0;  // 0x0\n    };\n};\n"
                  "int fn_7100000100(UnkValue_7100000100* v) {\n    return v->field_0x0;\n}")
        self.assertEqual(mb.form_checks("", inside, shown), "adds a union")
        self.assertIn("Never define a union", mb.RULES)
        self.assertIn("a header shown defines may be used", mb.RULES)

    def test_a_second_view_through_a_template_argument(self):
        code = (self.VIEW + "int fn_7100000100(CRntVector<UnkFoo>* array) {\n"
                "    return reinterpret_cast<CRntVector<UnkFooView_7100000100>*>(array)->data[0].field_0x4;\n}")
        self.assertIn("UnkFooView_7100000100 (of UnkFoo)", checks(code))
        self.assertEqual(checks(code.replace("CRntVector<UnkFoo>* array", "CRntVector<UnkOpaque>* array")), "")

    def test_a_second_view_through_a_members_address(self):
        code = (self.VIEW + "int fn_7100000100(CFoo* self) {\n"
                "    return reinterpret_cast<UnkFooView_7100000100*>(&self->value)->field_0x4;\n}")
        self.assertIn("UnkFooView_7100000100 (of a member of CFoo)", checks(code))
        # the value of a member (a pointer the struct holds) may be viewed
        self.assertEqual(checks(code.replace("(&self->value)", "(self->value)")), "")

    def test_a_same_named_parameter_does_not_hide_a_second_view(self):
        code = (self.VIEW + "static inline int Get(const UnkFooView_7100000100* self) {\n    return self->field_0x4;\n}\n\n"
                "int fn_7100000100(UnkFoo* self) {\n"
                "    return Get(reinterpret_cast<UnkFooView_7100000100*>(self));\n}")
        self.assertIn("UnkFooView_7100000100 (of UnkFoo)", checks(code))

    def test_a_view_of_a_struct_of_its_own_passes(self):
        # a value's inline storage read as the value: not told apart from two views of one object, so allowed
        code = (self.VIEW + "struct UnkBase_7100000100 {\n    int field_0x0;  // 0x0\n};\n\n"
                "int fn_7100000100(UnkFooView_7100000100* self) {\n"
                "    return reinterpret_cast<UnkBase_7100000100*>(self)->field_0x0;\n}")
        self.assertEqual(checks(code), "")

    # The forms round 4's readers refused that the screen did not see (journal: PRs #741, #748).
    HOLDER = ("struct UnkHolder_7100000100 {\n    UnkFoo* field_0x0;  // 0x0\n    void* field_0x8;  // 0x8\n};\n"
              "UnkFoo* fn_7100000200(int key);\nextern UnkFoo g_unk_7100300000;\n")

    def test_a_second_view_of_a_members_value(self):
        code = (self.VIEW + "int fn_7100000100(UnkHolder_7100000100* self) {\n"
                "    return reinterpret_cast<UnkFooView_7100000100*>(self->field_0x0)->field_0x4;\n}")
        known = KNOWN + self.HOLDER + "// fn_7100000100\n"
        self.assertIn("UnkFooView_7100000100 (of UnkFoo, a member)", mb.form_checks("", code, known))
        # a void* member may still be viewed
        self.assertEqual(mb.form_checks("", code.replace("field_0x0)", "field_0x8)"), known), "")

    def test_a_second_view_of_a_calls_result(self):
        code = (self.VIEW + "int fn_7100000100() {\n"
                "    return reinterpret_cast<UnkFooView_7100000100*>(fn_7100000200(3))->field_0x4;\n}")
        known = KNOWN + self.HOLDER + "// fn_7100000100\n"
        self.assertIn("UnkFooView_7100000100 (of UnkFoo, a call's result)", mb.form_checks("", code, known))
        opaque = known.replace("UnkFoo* fn_7100000200", "UnkOpaque* fn_7100000200")
        self.assertEqual(mb.form_checks("", code, opaque), "")

    def test_a_second_view_of_a_global(self):
        code = (self.VIEW + "int fn_7100000100() {\n"
                "    return reinterpret_cast<const UnkFooView_7100000100*>(&g_unk_7100300000)->field_0x4;\n}")
        known = KNOWN + self.HOLDER + "// fn_7100000100\n"
        self.assertIn("UnkFooView_7100000100 (of UnkFoo, a global)", mb.form_checks("", code, known))
        self.assertEqual(mb.form_checks("", code, known.replace("extern UnkFoo g_", "extern UnkOpaque g_")), "")

    def test_a_view_that_derives_from_a_defined_struct_and_pads_past_it(self):
        code = ("struct UnkFooMore_7100000100 : UnkFoo {\n    u8 pad_0x8[0x10];\n    int field_0x18;  // 0x18\n};\n\n"
                "int fn_7100000100(UnkFooMore_7100000100* self) {\n    return self->field_0x18;\n}")
        self.assertIn("UnkFooMore_7100000100 (pads past UnkFoo)", checks(code))
        # a type of its own that only adds members after the base is a subclass, not a view
        self.assertEqual(checks(code.replace("    u8 pad_0x8[0x10];\n", "")), "")

    def test_an_atomic_load_or_an_assumption_in_place_of_a_barrier(self):
        for code, what in (("int fn_7100000100(UnkFoo* self) {\n"
                            "    return __atomic_load_n(&self->limit, __ATOMIC_RELAXED);\n}", "an atomic builtin"),
                           ("int fn_7100000100(UnkFoo* self) {\n    __builtin_assume(self->count > 0);\n"
                            "    return self->limit;\n}", "an assumption")):
            self.assertEqual(checks(code), f"adds {what}")
            self.assertEqual(checks(code, old=code), "")

    def test_a_member_made_up_only_to_take_its_address(self):
        code = ("struct UnkNode_7100000100 {\n    u8 pad_0x0[0x30];\n    void* field_0x30;  // 0x30\n};\n\n"
                "void fn_7100000300(UnkFoo* list);\n"
                "void fn_7100000100(UnkNode_7100000100* self) {\n"
                "    fn_7100000300(reinterpret_cast<UnkFoo*>(&self->field_0x30));\n}")
        known = KNOWN + "// fn_7100000100 fn_7100000300\n"
        self.assertIn("UnkNode_7100000100::field_0x30", mb.form_checks("", code, known))
        padding = code.replace("void* field_0x30;", "UnkPad_7100000100 field_0x30;").replace(
            "struct UnkNode", "struct UnkPad_7100000100 {\n    u8 pad_0x0[0x18];\n};\nstruct UnkNode")
        self.assertIn("UnkNode_7100000100::field_0x30", mb.form_checks("", padding, known))
        # an embedded object whose address goes to a function as it is (its constructor) is an object
        self.assertEqual(mb.form_checks("", padding.replace("reinterpret_cast<UnkFoo*>(&self->field_0x30)",
                                                            "&self->field_0x30"), known), "")
        # a member that is also read is a member
        read = code.replace("    fn_7100000300(", "    if (!self->field_0x30)\n        return;\n    fn_7100000300(")
        self.assertEqual(mb.form_checks("", read, known), "")

    def test_a_struct_that_repeats_one_a_header_defines(self):
        header = ("--- include/base/UnkValue.h ---\n```cpp\nstruct UnkValue {\n    void* field_0x0;\n"
                  "    const char* type;\n    u32 kind;\n    u32 field_0x14;\n};\n```\n")
        code = ("struct UnkAny_7100000100 {\n    void* field_0x0;  // 0x0\n    UnkOpaque* field_0x8;  // 0x8\n"
                "    u32 field_0x10;  // 0x10\n    u32 field_0x14;  // 0x14\n};\n\n"
                "u32 fn_7100000100(UnkAny_7100000100* self) {\n    return self->field_0x10;\n}")
        why = mb.form_checks("", code, KNOWN + header + "// fn_7100000100\n")
        self.assertIn("UnkAny_7100000100 (the members of UnkValue)", why)
        # the same members in a matched function's own file are not usable: a copy of those is what is asked for
        local = header.replace("--- include/base/UnkValue.h ---", "--- src/game/Other.cpp (fn_x at 0x1) ---")
        self.assertEqual(mb.form_checks("", code, KNOWN + local + "// fn_7100000100\n"), "")
        self.assertEqual(fd.member_types("u8 pad_0x0[0x18]; base::CStrId field_0x18; const void* p;"),
                         ["u8[0x18]", "CStrId", "ptr"])

    def test_a_virtual_call_through_an_indexed_table(self):
        for call in ("reinterpret_cast<void (*)(UnkObj_7100000100*, f32)>(self->vtable[0x168 / 8])(self, 1.0f)",
                     "((void (*)(UnkObj_7100000100*, f32))self->vtable[45])(self, 1.0f)"):
            code = ("struct UnkObj_7100000100 {\n    void** vtable;\n};\n\n"
                    f"void fn_7100000100(UnkObj_7100000100* self) {{\n    {call};\n}}")
            self.assertIn("virtual call through an indexed table", checks(code), call)
        real = ("struct UnkObj_7100000100 {\n    virtual void vf_0x0(f32 value);\n};\n\n"
                "void fn_7100000100(UnkObj_7100000100* self) {\n    self->vf_0x0(1.0f);\n}")
        self.assertEqual(checks(real), "")

    def test_a_typed_table_a_byte_pointer_sum_and_a_retyped_function(self):
        typed = ("struct UnkRef_7100000100 {\n    void (**vtable)(UnkRef_7100000100*);  // 0x0\n};\n\n"
                 "void fn_7100000100(UnkRef_7100000100* ref) {\n    ref->vtable[2](ref);\n}")
        self.assertIn("virtual call through an indexed table", checks(typed))
        summed = ("void fn_7100000100(UnkOpaque* p) {\n"
                  "    fn_7100000700(reinterpret_cast<UnkOpaque*>(reinterpret_cast<u8*>(p) + 0x1b00));\n}")
        known = KNOWN + "\n// fn_7100000100 fn_7100000700\n"
        self.assertIn("byte-pointer arithmetic", mb.form_checks("", summed, known))
        # a vtable's address point is a global plus 0x10; any other offset from a global is counted
        self.assertEqual(fd.BYTE_ARITH.findall("self->vtable = reinterpret_cast<char*>(g_unk_7101a20998) + 0x10;"), [])
        self.assertEqual(len(fd.BYTE_ARITH.findall("x = reinterpret_cast<u8*>(g_unk_7101d47310) + 0x1b00;")), 1)
        retyped = ("int fn_7100000100(UnkFoo* a) {\n"
                   "    return *reinterpret_cast<int* (*)(UnkFoo*)>(&fn_7100000700)(a);\n}")
        self.assertIn("cast to another signature", mb.form_checks("", retyped, known))
        # a callback the object holds is called through its own pointer: not this form
        self.assertEqual(fd.RETYPED_CALL.findall("reinterpret_cast<void (*)(UnkFoo*)>(self->callback)(self);"), [])

    def test_the_most_readable_of_equal_grades(self):
        plain = "void fn_7100000100(UnkFoo* self) {\n    self->count = 0;\n}"
        cast = "void fn_7100000100(void* p) {\n    reinterpret_cast<UnkFoo*>(p)->count = 0;\n}"
        view = self.VIEW + plain
        longer = plain.replace("= 0;", "= 0;\n    self->limit = 0;")
        ranked = sorted([cast, view, longer, plain], key=lambda c: fd.readability(nb.mask(c)))
        self.assertEqual(ranked, [plain, longer, view, cast])


class Prefix(unittest.TestCase):
    CLASSES = {"CFoo", "CFooBar", "CBaz"}

    def test_classes_named(self):
        self.assertEqual(fd.classes_named("CFoo_Update", self.CLASSES), ["CFoo"])
        self.assertEqual(fd.classes_named("CFooBar_Update", self.CLASSES), ["CFooBar"])
        self.assertEqual(fd.classes_named("UnkCBazView", self.CLASSES), ["CBaz"])
        self.assertEqual(fd.classes_named("UpdateAll", self.CLASSES), [])

    def test_prefix_ok(self):
        self.assertTrue(fd.prefix_ok("CFoo", "CFoo*", set()))
        self.assertTrue(fd.prefix_ok("CFoo", "const game::CFoo &", set()))
        self.assertFalse(fd.prefix_ok("CFoo", "CBaz*", set()))
        self.assertTrue(fd.prefix_ok("CFoo", "CBaz*", {"CFoo"}))
        self.assertEqual(fd.first_param_type("int f(const CFoo* self, int n)", "f"), "const CFoo*")
        self.assertEqual(fd.first_param_type("int f(void)", "f"), "")

    def meta(self, name="fn_7100000100", vt=()):
        return {"address": "0x7100000100", "name": name, "vt_classes": list(vt), "known_names": [],
                "own": "src/game/CFoo/fn_7100000100.cpp"}

    def first(self, code, **meta):
        with mock.patch.dict(mb._state, {"decls": ({}, {"CFoo": "game/CFoo.h", "CBaz": "game/CBaz.h"})}):
            return mb.screen_first(self.meta(**meta), code, KNOWN)

    def test_a_name_that_passes_is_proposed_and_the_listed_name_is_used(self):
        code, proposed, why = self.first("int CFoo_GetValue(CFoo* self) {\n    return self->value;\n}")
        self.assertEqual(why, "")
        self.assertEqual(proposed, "CFoo_GetValue")
        self.assertIn("int fn_7100000100(CFoo* self)", code)

    def test_a_name_that_fails_falls_back_to_the_placeholder(self):
        code, proposed, why = self.first("int CBaz_GetValue(CFoo* self) {\n    return self->value;\n}")
        self.assertEqual((proposed, why), ("", ""))
        self.assertIn("int fn_7100000100(CFoo* self)", code)
        code, proposed, why = self.first("int CBaz_GetValue(CFoo* self) {\n    return self->value;\n}",
                                         vt={"CBaz"})
        self.assertEqual(proposed, "CBaz_GetValue")

    def test_a_type_name_that_fails_is_renamed(self):
        code, _, why = self.first("struct UnkCBazView {\n    u8 pad_0x0[0x8];\n    int field_0x8;\n};\n"
                                  "int fn_7100000100(void* p) {\n    return ((UnkCBazView*)p)->field_0x8;\n}")
        self.assertEqual(why, "")
        self.assertNotIn("UnkCBazView", code)
        self.assertIn("struct Unk0_7100000100 {", code)
        self.assertIn("((Unk0_7100000100*)p)", code)

    def test_a_method_under_another_name_is_refused(self):
        _, _, why = self.first("int CFoo::Other() {\n    return value;\n}", name="CFoo::GetValue")
        self.assertIn("not CFoo::GetValue", why)

    def test_the_listed_name_and_steering_forms(self):
        code, proposed, why = self.first("int fn_7100000100(CFoo* self) {\n    return self->value;\n}")
        self.assertEqual((proposed, why), ("", ""))
        _, _, why = self.first("int fn_7100000100(CFoo* self) {\n    asm(\"\" : \"+r\"(self));\n"
                               "    return self->value;\n}")
        self.assertIn("inline asm", why)
        _, _, why = self.first("int fn_7100000100(CFoo* self) {\n    return fn_7100000999(self);\n}")
        self.assertIn("fn_7100000999", why)

    def test_an_untyped_store_the_original_makes_is_not_added(self):
        code = "void fn_7100000100(CFoo* self) {\n    memset(self, 0, sizeof(CFoo));\n}"
        self.assertIn("untyped store", self.first(code)[2])
        m = {**self.meta(), "imports": ["memset", "strlen"]}
        with mock.patch.dict(mb._state, {"decls": ({}, {"CFoo": "game/CFoo.h"})}):
            self.assertEqual(mb.screen_first(m, code, KNOWN)[2], "")
            twice = code.replace("}", "    memset(self, 1, 4);\n}")
            self.assertIn("untyped store", mb.screen_first(m, twice, KNOWN)[2])


# ---------------------------------------------------------------------------------------------------- requests


class Tree:
    """A made-up repository for the context and request builders: headers under include/, the units' files."""

    def __init__(self, existing=False):
        self.tmp = tempfile.TemporaryDirectory()
        self.root = Path(self.tmp.name)
        (self.root / "include" / "game").mkdir(parents=True)
        (self.root / "include" / "types.h").write_text("typedef int s32;\n", encoding="utf-8")
        (self.root / "include" / "game" / "CFoo.h").write_text(
            "#pragma once\nclass CFoo {\npublic:\n    void Update();\n    int value;\n};\n", encoding="utf-8")
        (self.root / "include" / "game" / "Calls.h").write_text("int fn_7100000700(int x);\n", encoding="utf-8")
        if existing:
            (self.root / "src" / "game" / "CFoo").mkdir(parents=True)
            (self.root / "src" / "game" / "CFoo" / "CFoo.cpp").write_text(
                '#include "game/CFoo.h"\n\nint fn_7100000400(CFoo* self) {\n    return self->value;\n}\n',
                encoding="utf-8")

    def state(self, listing):
        rows = {int(r["address"], 16): r for r in ROWS}
        rows[0x7100000700] = row(0x7100000700, 40, status="O")
        return {"rows": rows, "units": UNITS, "starts": [u["start_i"] for u in UNITS],
                "status": {a: r["status"] for a, r in rows.items()}, "sizes": {}, "listing": listing,
                "decls": ({"fn_7100000700": "game/Calls.h"}, {"CFoo": "game/CFoo.h"}), "vtables": ({}, {}),
                "orig": object()}

    def patches(self, listing, sources=None):
        sources = sources or {0x7100000400: ("src/game/CFoo/CFoo_Get.cpp", "int fn_7100000400(CFoo* self) {\n"
                                             "    return self->value;\n}")}
        return [mock.patch.object(mb, "ROOT", self.root),
                mock.patch.dict(mb._state, self.state(listing), clear=True),
                mock.patch.object(mb, "source_of", lambda a: sources.get(a)),
                mock.patch.object(nb, "reflected_members", lambda cls: "")]


def items(*addresses):
    out = []
    for a in addresses:
        r = next(x for x in ROWS if int(x["address"], 16) == a)
        path, own = mb.first_target(a)
        out.append({"pool": "first-draft", "address": f"0x{a:x}", "name": r["name"], "size": int(r["size"]),
                    "unit": unit_of(a)["index"], "path": path, "own": own, "band": "256-511"})
    return out


class Requests(unittest.TestCase):
    def setUp(self):
        self.tree = Tree()
        self.listing = FakeListing({A: {"calls": {0x7100000700}, "imports": set(), "globals": {0x7100100000}}})
        self.active = self.tree.patches(self.listing)
        for p in self.active:
            p.start()

    def tearDown(self):
        for p in reversed(self.active):
            p.stop()
        self.tree.tmp.cleanup()

    def build(self, *addresses, **kw):
        entries = [(i, mb.first_context(i, "2.1.0")) for i in items(*addresses)]
        return mb.build_first_requests(entries, **kw)

    def test_target_files(self):
        self.assertEqual(mb.first_target(A), ("src/game/CFoo/CFoo.cpp", "src/game/CFoo/fn_7100000100.cpp"))
        self.assertEqual(mb.first_target(D), ("src/game/UnkTU9/fn_7100009000.cpp",) * 2)

    def test_context_names_callees_and_globals_and_finds_their_headers(self):
        ctx = mb.first_context(items(A)[0], "2.1.0")
        self.assertEqual(ctx["calls"], ["fn_7100000700"])
        self.assertEqual(ctx["data"], ["g_unk_7100100000"])
        self.assertEqual(ctx["headers"], ["game/Calls.h"])
        self.assertEqual(ctx["known_names"], ["fn_7100000700", "g_unk_7100100000"])
        method = mb.first_context(items(B)[0], "2.1.0")
        self.assertEqual((method["class"], method["headers"]), ("CFoo", ["game/CFoo.h"]))

    def refer(self, headers, rows, sources=None):
        """first_context for A calling `rows` (address -> function list name), with extra headers and sources."""
        inc = self.tree.root / "include"
        for rel, text in headers.items():
            (inc / rel).parent.mkdir(parents=True, exist_ok=True)
            (inc / rel).write_text(text, encoding="utf-8")
        for rel, text in (sources or {}).items():
            (self.tree.root / rel).parent.mkdir(parents=True, exist_ok=True)
            (self.tree.root / rel).write_text(text, encoding="utf-8")
        for a, name in rows.items():
            mb._state["rows"][a] = row(a, 40, status="O", name=name)
        mb._state.pop("decls")                       # read the headers written above
        self.listing._refs[A] = {"calls": set(rows), "imports": set(), "globals": set()}
        with mock.patch.object(mb, "source_files", lambda ident: sorted(sources or {})):
            return mb.first_context(items(A)[0], "2.1.0")

    def test_a_callee_is_named_as_its_header_declares_it(self):
        # a getter a header declares by its placeholder, whatever the function list calls it; a named free
        # function, found by the header that declares that name (not the one that only calls it)
        ctx = self.refer({"game/Getters.h": "const void* fn_7100000800();  // CBar::refl_GetClass\n",
                          "base/Inline.h": "inline void Drop(void* p) {\n    Pool_Release(p);\n}\n",
                          "base/Pool.h": "void Pool_Release(void* data);\n"},
                         {0x7100000800: "CBar::refl_GetClass", 0x7100000900: "Pool_Release"})
        self.assertEqual(ctx["calls"], ["fn_7100000800", "Pool_Release"])
        self.assertEqual(ctx["headers"], ["base/Pool.h", "game/Getters.h"])
        self.assertEqual(ctx["listed"], {"fn_7100000800": "CBar::refl_GetClass"})
        self.assertNotIn("CBar", ctx["wanted"])      # its class's name would keep every getter of the header
        self.assertIn("fn_7100000800", ctx["known_names"])
        task = mb.first_task(items(A)[0], ctx, 4, [], False)
        self.assertIn("The original calls: fn_7100000800 (the listing's CBar::refl_GetClass), Pool_Release.", task)
        self.assertIn("a new file, src/game/CFoo/fn_7100000100.cpp", task)     # where harvest writes it

    def test_a_callee_no_header_declares_is_shown_as_its_source_writes_it(self):
        ctx = self.refer({}, {0x7100000800: "fn_7100000800", 0x7100000900: "fn_7100000900"},
                         {"src/game/CFoo/Other.cpp": "struct UnkLocal;\nint fn_7100000900(UnkLocal* self);\n\n"
                                                     "// what it does\nbool fn_7100000800(UnkLocal* self,\n"
                                                     "                   int count) {\n"
                                                     "    return fn_7100000900(self) > count;\n}\n"})
        self.assertEqual(ctx["headers"], [])
        self.assertEqual(ctx["undeclared"], [("src/game/CFoo/Other.cpp", "bool fn_7100000800(UnkLocal* self, int count);"),
                                             ("src/game/CFoo/Other.cpp", "int fn_7100000900(UnkLocal* self);")])
        task = mb.first_task(items(A)[0], ctx, 4, [], False)
        self.assertIn("No header declares these.", task)
        self.assertIn("bool fn_7100000800(UnkLocal* self, int count);", task)

    def test_every_request_says_which_forms_of_the_sources_shown_not_to_copy(self):
        reqs, _ = self.build(A, B, C, D)
        for r in reqs:
            task = r["params"]["messages"][0]["content"][-1]["text"]
            self.assertIn(mb.NO_COPY, task)
            self.assertLess(task.index(mb.NO_COPY), task.index("The original's code"))
        for said in ("a virtual call through a pointer table indexed by the slot", "a union you define",
                     "a cast of its address to another signature"):
            self.assertIn(said, mb.NO_COPY)

    def declared(self, files):
        for rel, text in files.items():
            (self.tree.root / rel).parent.mkdir(parents=True, exist_ok=True)
            (self.tree.root / rel).write_text(text, encoding="utf-8")
        order = sorted(files, key=lambda f: (not f.startswith("include/"), f))
        with mock.patch.object(mb, "declaring_files", lambda ident: order):
            item = items(A)[0]
            ctx = mb.first_context(item, "2.1.0")
            return ctx, mb.first_task(item, ctx, 4, [], False), mb.build_first_requests([(item, ctx)])[1][0]

    def test_the_functions_own_declarations_fix_its_types(self):
        ctx, task, meta = self.declared({
            "include/game/Calls3.h": "struct UnkThing;\nbool fn_7100000100(UnkThing* self, int count);\n",
            "src/game/CFoo/Caller.cpp": "bool fn_7100000100(UnkThing* thing,\n                   int n);\n\n"
                                        "void fn_7100000800(UnkThing* t) {\n    if (fn_7100000100(t, 2)) {\n"
                                        "        return;\n    }\n    fn_7100000100(t, 3);\n}\n"})
        # the caller's copy differs in parameter names only: one declaration, the header's
        self.assertEqual(ctx["declared_as"], [("include/game/Calls3.h", "bool fn_7100000100(UnkThing* self, int count);")])
        self.assertIn(mb.DECLARED, task)
        self.assertNotIn(mb.DECLARED_APART, task)
        self.assertIn("bool fn_7100000100(UnkThing* self, int count);", task)
        self.assertEqual(meta["declared_as"], [["include/game/Calls3.h", "bool fn_7100000100(UnkThing* self, int count);"]])

    def test_callers_that_declare_it_differently_are_both_shown(self):
        ctx, task, _ = self.declared({
            "src/game/CFoo/One.cpp": "extern \"C\" void fn_7100000100(void* self);\n",
            "src/game/CFoo/Two.cpp": "struct UnkThing;\nint fn_7100000100(UnkThing* self);\n"})
        self.assertEqual([rel for rel, _ in ctx["declared_as"]], ["src/game/CFoo/One.cpp", "src/game/CFoo/Two.cpp"])
        self.assertIn(mb.DECLARED_APART, task)
        self.assertIn("void fn_7100000100(void* self);", task)
        self.assertIn("int fn_7100000100(UnkThing* self);", task)
        # nothing declares it: nothing is said
        ctx, task, _ = self.declared({"src/game/CFoo/None.cpp": "int other();\n"})
        self.assertEqual(ctx["declared_as"], [])
        self.assertNotIn(mb.DECLARED, task)

    def test_signature_key_ignores_names_and_spacing(self):
        key = fd.signature_key
        self.assertEqual(key("bool f(UnkThing* self, int count);", "f"), key("extern bool f(UnkThing *thing,int n);", "f"))
        self.assertEqual(key("void f(unsigned int);", "f"), key("void f(unsigned int flags);", "f"))
        self.assertNotEqual(key("void f(UnkThing* self);", "f"), key("void f(void* self);", "f"))
        self.assertNotEqual(key("void f(int);", "f"), key("int f(int);", "f"))
        self.assertEqual(key("void f();", "f"), key("void f(void);", "f"))

    def test_the_types_a_callees_declaration_names_bring_their_headers(self):
        ctx = self.refer({"game/Calls2.h": "struct UnkValue;\nvoid fn_7100000800(UnkValue* self, CFoo* owner);\n",
                          "base/UnkValue.h": "struct UnkValue {\n    int kind;  // 0x0\n};\n"},
                         {0x7100000800: "fn_7100000800"})
        self.assertEqual(ctx["headers"], ["game/Calls2.h"])
        self.assertEqual(ctx["type_headers"], ["base/UnkValue.h", "game/CFoo.h"])
        self.assertEqual(ctx["type_names"], ["CFoo", "UnkValue"])
        self.assertNotIn("UnkValue", ctx["wanted"])      # the callees' headers are not trimmed to the type
        block, includes, _ = mb.unit_block(7, [(items(A)[0], ctx)])
        self.assertLess(block.index("--- include/game/Calls2.h ---"), block.index("--- include/base/UnkValue.h ---"))
        self.assertIn('#include "base/UnkValue.h"', includes)

    def test_a_function_whose_address_is_taken_is_named_and_declared_like_a_global(self):
        self.listing._refs[A] = {"calls": set(), "imports": set(), "globals": {0x7100000700}}
        ctx = mb.first_context(items(A)[0], "2.1.0")
        self.assertEqual((ctx["calls"], ctx["data"]), ([], ["fn_7100000700"]))
        self.assertEqual((ctx["headers"], ctx["known_names"]), (["game/Calls.h"], ["fn_7100000700"]))

    def test_the_shortest_headers_are_shown_first_and_every_header_is_included(self):
        inc = self.tree.root / "include" / "game"
        (inc / "Big.h").write_text("int fn_7100000800(int x);\n" + "// filler\n" * 400, encoding="utf-8")
        mb._state["rows"][0x7100000800] = row(0x7100000800, 40, status="O")
        mb._state["decls"] = ({"fn_7100000700": "game/Calls.h", "fn_7100000800": "game/Big.h"}, {})
        self.listing._refs[A] = {"calls": {0x7100000700, 0x7100000800}, "imports": set(), "globals": set()}
        ctx = mb.first_context(items(A)[0], "2.1.0")
        with mock.patch.object(mb, "HEADERS_MAX", 1000):
            block, includes, _ = mb.unit_block(7, [(items(A)[0], ctx)])
        self.assertIn("--- include/game/Calls.h ---", block)       # the short one fits, whatever its name
        self.assertIn("Headers left out for room: game/Big.h", block)
        self.assertEqual(includes, ['#include "types.h"', '#include "game/Big.h"', '#include "game/Calls.h"'])

    def test_a_matched_function_comes_with_what_its_file_gives_it(self):
        excerpt = "int fn_7100000400(UnkLocal_b1* self) {\n    return Twice_b1(self->count) + g_unk_7100200000;\n}"
        short = '#include "types.h"\n\nstruct UnkLocal_b1 {\n    int count;\n};\n\n' + excerpt + "\n"
        long = ('#include "types.h"\n\nstruct UnkLocal_b1 {\n    int count;\n};\n\nstruct UnkOther_b1 {\n'
                "    int unrelated;\n};\n\nextern int g_unk_7100200000;\nint fn_7100000999(UnkOther_b1* other);\n\n"
                "static inline int Half_b1(int v) {\n    return v / 2;\n}\n\n"
                "static inline int Twice_b1(int v) {\n    return Half_b1(v) * 4;\n}\n\n"
                + "// filler\n" * 400 + excerpt + "\n")
        folder = self.tree.root / "src" / "game" / "CFoo"
        folder.mkdir(parents=True, exist_ok=True)
        (folder / "Short.cpp").write_text(short, encoding="utf-8")
        (folder / "Long.cpp").write_text(long, encoding="utf-8")
        self.assertEqual(mb.with_local_context("src/game/CFoo/Short.cpp", excerpt), short.strip())
        got = mb.with_local_context("src/game/CFoo/Long.cpp", excerpt)
        for part in ("struct UnkLocal_b1 {", "extern int g_unk_7100200000;", "int Twice_b1(int v)",
                     "int Half_b1(int v)"):                 # what it uses, and what that uses
            self.assertIn(part, got)
        for part in ("UnkOther_b1", "fn_7100000999", "filler"):
            self.assertNotIn(part, got)
        self.assertTrue(got.endswith(excerpt))
        self.assertEqual(mb.with_local_context("src/game/CFoo/Missing.cpp", excerpt), excerpt)
        with mock.patch.object(mb, "source_of", lambda a: ("src/game/CFoo/Long.cpp", excerpt)):
            block, _, _ = mb.unit_block(7, [(items(A)[0], mb.first_context(items(A)[0], "2.1.0"))])
        self.assertIn("struct UnkLocal_b1 {", block)
        self.assertIn("local to that file", block)

    def test_a_reflected_invoker_gets_the_value_type_whole_and_an_example(self):
        lines = ["7100000100: stp x20, x19, [sp, #-0x20]!", "7100000104: mov x19, x8", "7100000108: ldr x20, [x1, #8]",
                 "710000010c: mov x8, #2", "7100000110: movk x8, #1, lsl #32", "7100000114: stp xzr, xzr, [x19]",
                 "7100000118: str x8, [x19, #0x10]", "710000011c: ret"]
        self.assertTrue(fd.is_reflected_invoker("\n".join(lines)))
        self.assertFalse(fd.is_reflected_invoker("\n".join(lines[:1] + lines[2:])))     # x8 is not the result
        self.assertFalse(fd.is_reflected_invoker("\n".join(lines[:4] + lines[5:])))     # no empty value
        inc = self.tree.root / "include" / "base" / "reflection"
        inc.mkdir(parents=True)
        (inc / "UnkReflValue.h").write_text("struct UnkReflValue {\n    void* field_0x0;\n};\n" + "// more\n" * 900,
                                            encoding="utf-8")
        example = self.tree.root / mb.INVOKER_EXAMPLE
        example.parent.mkdir(parents=True, exist_ok=True)
        example.write_text("UnkReflValue fn_7100a4b41c() {\n    return refl_EmptyValue();\n}\n", encoding="utf-8")
        self.listing.listing = lambda a: "\n".join(lines)
        ctx = mb.first_context(items(A)[0], "2.1.0")
        self.assertTrue(ctx["invoker"])
        self.assertIn(mb.INVOKER_HEADER, ctx["headers"])
        block, includes, _ = mb.unit_block(7, [(items(A)[0], ctx)])
        self.assertIn("--- include/base/reflection/UnkReflValue.h ---", block)      # whole, not trimmed
        self.assertIn(f'#include "{mb.INVOKER_HEADER}"', includes)
        task = mb.first_task(items(A)[0], ctx, 4, includes, False)
        self.assertIn("reflected function's invoker", task)
        self.assertIn("refl_ArgValue<T>(arg)", task)
        self.assertIn("return refl_EmptyValue();", task)                               # the matched example
        self.listing.listing = lambda a: "7100000100: ret"
        self.assertFalse(mb.first_context(items(A)[0], "2.1.0")["invoker"])

    def test_the_cache_lifetime_and_the_cap_follow_the_request(self):
        reqs, _ = self.build(A, B)
        self.assertEqual(reqs[0]["params"]["system"][0]["cache_control"], {"type": "ephemeral", "ttl": "1h"})
        reqs5, _ = self.build(A, B, ttl="5m")
        self.assertEqual(reqs5[0]["params"]["system"][0]["cache_control"], {"type": "ephemeral"})
        # a 1-hour write is estimated at its own price (at the dearest model's rates: the cheap default's
        # difference rounds away on requests this small)
        dear, _ = self.build(A, B, model="claude-fable-5-2")
        dear5, _ = self.build(A, B, ttl="5m", model="claude-fable-5-2")
        self.assertGreater(nb.estimate(dear, None, "1h")["worst_dollars"],
                           nb.estimate(dear5, None, "5m")["worst_dollars"])
        many = {0x7100100000 + 8 * i for i in range(12)}
        self.listing._refs[A] = {"calls": set(), "imports": set(), "globals": many}
        self.assertEqual(self.build(A)[0][0]["params"]["max_tokens"], fd.max_tokens_for_size(300, 4, refs=12))

    def test_a_listing_too_long_is_not_asked_about(self):
        self.listing.lines = mb.FIRST_LISTING_MAX + 1
        self.assertIsNone(mb.first_context(items(A)[0], "2.1.0"))

    def test_shape_and_where_the_listing_goes(self):
        reqs, meta = self.build(A, B, C)
        self.assertEqual([r["custom_id"] for r in reqs], ["fd-7100000100", "fd-7100000200", "fd-7100000300"])
        p = reqs[0]["params"]
        shared, task = p["messages"][0]["content"]
        self.assertIn("- FIRST:", p["system"][0]["text"])
        self.assertIn('__attribute__((visibility("hidden")))', p["system"][0]["text"])   # the one allowed
        self.assertIn("a virtual call through a pointer table indexed by the slot", task["text"])
        self.assertIn("--- include/game/Calls.h ---", shared["text"])
        self.assertIn("--- include/game/CFoo.h ---", shared["text"])
        self.assertIn("CFoo_Get.cpp", shared["text"])            # a matched function of the unit
        self.assertIn("Task: FIRST.", task["text"])
        self.assertIn('#include "game/Calls.h"', task["text"])
        self.assertIn("The original calls: fn_7100000700.", task["text"])
        self.assertIn("7100000100: made-up instruction 0", task["text"])   # the listing: in the request, at its end
        self.assertNotIn("made-up instruction", shared["text"])
        self.assertNotIn("made-up instruction", json.dumps(meta))          # and nowhere else
        self.assertEqual(p["max_tokens"], fd.max_tokens_for_size(300, 4))
        self.assertEqual(self.build(A, max_tokens=50_000)[0][0]["params"]["max_tokens"], 50_000)

    def test_one_units_requests_share_a_cached_block(self):
        reqs, _ = self.build(D, A, B)
        self.assertEqual([r["custom_id"] for r in reqs], ["fd-7100000100", "fd-7100000200", "fd-7100009000"])
        blocks = [r["params"]["messages"][0]["content"][0] for r in reqs]
        self.assertEqual(blocks[0], blocks[1])
        if len(blocks[0]["text"]) / nb.CHARS_PER_TOKEN >= nb.MIN_CACHE_TOKENS:
            self.assertIn("cache_control", blocks[0])
        self.assertNotIn("cache_control", blocks[2])              # a unit of one: nothing to share
        self.assertIn("cache_control", reqs[0]["params"]["system"][0])

    def test_cache_share_counts_the_reused_prefixes(self):
        def req(*texts):
            content = [{"type": "text", "text": t, **({"cache_control": {"type": "ephemeral"}} if c else {})}
                       for t, c in texts]
            return {"params": {"system": [{"type": "text", "text": "R" * 100, "cache_control": {"type": "ephemeral"}}],
                               "messages": [{"role": "user", "content": content}]}}
        reqs = [req(("U" * 100, True), ("a" * 50, False)), req(("U" * 100, True), ("b" * 50, False)),
                req(("V" * 100, False), ("c" * 50, False))]
        got = fd.cache_share(reqs)
        self.assertEqual(got["input_chars"], 750)
        # the second request reads both of its breakpoints, the third only the rules
        self.assertEqual(got["cached_chars"], 200 + 100)
        self.assertAlmostEqual(fd.usage_share(100, 300, 600), 0.6)

    def test_the_units_file_goes_in_the_shared_block_when_it_exists(self):
        for p in reversed(self.active):
            p.stop()
        self.tree = Tree(existing=True)
        self.active = self.tree.patches(self.listing)
        for p in self.active:
            p.start()
        reqs, meta = self.build(A)
        shared, task = reqs[0]["params"]["messages"][0]["content"]
        self.assertIn("--- src/game/CFoo/CFoo.cpp ---", shared["text"])
        self.assertIn("at the end of src/game/CFoo/CFoo.cpp", task["text"])
        self.assertTrue(meta[0]["existing"])


# ---------------------------------------------------------------------------------------------------- harvest


def answer(cid, *codes, stop="end_turn"):
    return {"custom_id": cid, "result": {"type": "succeeded", "message": {
        "stop_reason": stop, "model": "claude-fable-5-2",
        "content": [{"type": "text", "text": json.dumps({"candidates": [{"code": c, "change": f"try {i}"}
                                                                         for i, c in enumerate(codes)]})}],
        "usage": {"input_tokens": 1000, "output_tokens": 1000, "cache_read_input_tokens": 3000}}}}


def fake_compile_text(text, path, where, keep=False, model=False):
    """A made-up compiler: a function's grade is the marker in its body; BROKEN does not build; CHANGES in the
    text changes the code of every function."""
    import re
    if "BROKEN" in text:
        return "error: made up"
    out = []
    for m in re.finditer(r"int (fn_([0-9a-f]+))\([^)]*\) \{(.*?)\n\}", text, re.S):
        body = m.group(3)
        grade = ("match", 100.0, 0) if "MATCH" in body else ("registers or order", 97.5, 2) if "CLOSE" in body \
            else ("operations", 60.0, 9)
        out.append({"address": int(m.group(2), 16), "name": m.group(1), "difference": grade[0],
                    "similarity": grade[1], "differing": grade[2],
                    "digest": "changed" if "CHANGES" in text else "d-" + m.group(2),
                    # a made-up named reference: the vtable of the class the body constructs
                    "named": [("_ZTV4CBar", 0x7100200000 if "OTHER" in body else 0x7100300000)]
                    if "CBar" in body else []})
    return out


TREE_NAMES = ({"_ZTV4CBar": {0x7100300000: 5}}, None)
REAL_ADD = drafts.add


class AnySize(dict):
    """data/functions' sizes for tools/drafts.py add: every address is a function of 64 bytes."""

    def get(self, key, default=None):
        return "64"


class Harvest(unittest.TestCase):
    def setUp(self):
        self.tree = Tree(existing=True)
        tmp = self.tree.root / "build" / "name_batch"
        listing = FakeListing()
        self.active = self.tree.patches(listing) + [
            mock.patch.object(nb, "STATE", tmp), mock.patch.object(nb, "LEDGER", tmp / "ledger.csv"),
            mock.patch.object(mb, "compile_text", fake_compile_text),
            mock.patch.object(mb, "compile_source", lambda src, source, obj, keep=False:
                              fake_compile_text(src.read_text(encoding="utf-8"), source, None)),
            mock.patch.object(mb, "tree_types", lambda: set()),
            mock.patch.object(mb, "tree_names", lambda version: TREE_NAMES),
            mock.patch.object(nb, "run_cost", lambda run: 2.0),
            # tools/drafts.py's own add and index, on the made-up tree, with a made-up grade (no compiler)
            mock.patch.object(drafts, "init", lambda version: None),
            mock.patch.object(drafts, "ROOT", self.tree.root),
            mock.patch.object(drafts, "INDEX", self.tree.root / "drafts" / "index"),
            mock.patch.dict(drafts._state, {"sizes": AnySize()}),
            mock.patch.object(drafts, "grade", lambda dst, address: {
                "difference": "registers or order", "similarity": "97.5", "differing_instructions": "2"}),
            mock.patch.object(drafts, "add", self.add),
            mock.patch.object(drafts, "unit_folder", lambda a: "game/CFoo"),
            mock.patch("sys.stdout", new_callable=io.StringIO)]
        for p in self.active:
            p.start()
        drafts.INDEX.mkdir(parents=True, exist_ok=True)
        drafts.write_index([])
        self.added = []

    def tearDown(self):
        for p in reversed(self.active):
            p.stop()
        self.tree.tmp.cleanup()

    @property
    def index(self):
        return drafts.read_index()

    def add(self, src, address, tag, note="", replace=False, remove=False, rows=None):
        r = REAL_ADD(src, address, tag, note, replace, remove, rows)
        self.added.append({**r, "text": src.read_text(encoding="utf-8"), "replace": replace})
        return r

    def run_harvest(self, results, dry_run=False, *addresses):
        entries = [(i, mb.first_context(i, "2.1.0")) for i in items(*(addresses or (A, C, D)))]
        reqs, meta = mb.build_first_requests(entries)
        nb.write_run("match-fd", mb.KIND["first-draft"], reqs, meta, {"ttl": "5m", "band": "256-511"})
        d = nb.run_dir("match-fd")
        with (d / "results.jsonl").open("w", encoding="utf-8") as fh:
            for r in results:
                fh.write(json.dumps(r) + "\n")
        self.assertEqual(mb.cmd_harvest(SimpleNamespace(run="match-fd", version="2.1.0", jobs=1,
                                                        dry_run=dry_run)), 0)
        with (d / "first_draft.csv").open(newline="", encoding="utf-8") as fh:
            table = {r["address"]: r for r in csv.DictReader(fh)}
        return table, json.loads((d / "harvest.json").read_text(encoding="utf-8"))

    def test_match_draft_and_nothing(self):
        results = [answer("fd-7100000100", "int fn_7100000100(CFoo* self) {\n    return 0;  // far\n}",
                          "int fn_7100000100(CFoo* self) {\n    return self->value;  // MATCH\n}"),
                   answer("fd-7100000300", "int fn_7100000300(int x) {\n    return x;  // far\n}",
                          "int fn_7100000300(int x) {\n    return x + 0;  // CLOSE\n}",
                          "int fn_7100000300(int x) {\n    return ((int*)x)[1];  // MATCH\n}"),
                   answer("fd-7100009000", "int fn_7100009000(int x) {\n    return x;  // BROKEN\n}")]
        table, summary = self.run_harvest(results)
        self.assertEqual(table["0x7100000100"]["kept"], "match")
        self.assertEqual(table["0x7100000100"]["file"], "src/game/CFoo/CFoo.cpp")
        self.assertEqual(table["0x7100000100"]["candidates"], "2")
        text = (self.tree.root / "src/game/CFoo/CFoo.cpp").read_text(encoding="utf-8")
        self.assertIn("int fn_7100000400(CFoo* self)", text)         # the file keeps what it had
        self.assertTrue(text.rstrip().endswith("return self->value;  // MATCH\n}"))
        self.assertEqual(table["0x7100000300"]["kept"], "draft")      # the MATCH one hides an offset: refused
        self.assertEqual(table["0x7100000300"]["best_grade"], "registers or order 97.5% (2)")
        self.assertEqual(self.added[0]["address"], "0x7100000300")
        self.assertIn("CLOSE", self.added[0]["text"])
        self.assertTrue(self.added[0]["text"].startswith('#include "types.h"'))
        self.assertEqual(table["0x7100009000"]["kept"], "nothing")
        self.assertEqual((summary["matched"], summary["drafts"], summary["nothing"]), (1, 1, 1))
        self.assertEqual((summary["refused"], summary["did_not_build"]), (1, 1))
        self.assertEqual(summary["band"], "256-511")
        self.assertEqual([(r["address"], r["file"]) for r in self.index],
                         [("0x7100000300", "drafts/game/CFoo/fn_7100000300.cpp")])
        out = __import__("sys").stdout.getvalue()
        self.assertIn("band 256-511: 0.50 matches per dollar", out)

    def test_a_match_that_changes_the_units_file_goes_in_a_file_of_its_own(self):
        results = [answer("fd-7100000100", "int fn_7100000100(CFoo* self) {\n    return 1;  // MATCH CHANGES\n}")]
        table, _ = self.run_harvest(results, False, A)
        # appended, it changes the code of the file's other function: its own file is used
        self.assertEqual(table["0x7100000100"]["file"], "src/game/CFoo/fn_7100000100.cpp")
        own = (self.tree.root / "src/game/CFoo/fn_7100000100.cpp").read_text(encoding="utf-8")
        self.assertTrue(own.startswith('#include "types.h"\n'))

    def test_of_several_matches_the_most_readable_is_kept(self):
        table = ("struct UnkObj_7100000100 {\n    void* field_0x0;  // 0x0\n};\n\n"
                 "int fn_7100000100(void* p) {\n    return *(int*)((UnkObj_7100000100*)p)->field_0x0;  // MATCH\n}")
        results = [answer("fd-7100000100", table, "int fn_7100000100(CFoo* self) {\n    return self->value;  // MATCH\n}",
                          "int fn_7100000100(CFoo* self) {\n    int value = self->value;\n    return value;  // MATCH\n}")]
        table_, _ = self.run_harvest(results, False, A)
        self.assertEqual(table_["0x7100000100"]["kept"], "match")
        text = (self.tree.root / "src/game/CFoo/CFoo.cpp").read_text(encoding="utf-8")
        self.assertIn("return self->value;  // MATCH", text)
        self.assertNotIn("UnkObj_7100000100", text)

    def test_a_match_that_names_another_address_than_the_tree_is_a_wrong_reference(self):
        # the bytes match either way; the first text's vtable is not where the tree's CBar vtable is
        results = [answer("fd-7100000100", "int fn_7100000100(CFoo* self) {\n    return sizeof(CBar);  // MATCH OTHER\n}"),
                   answer("fd-7100000300", "int fn_7100000300(int x) {\n    return sizeof(CBar) + x;  // MATCH OTHER\n}",
                          "int fn_7100000300(int x) {\n    return x + sizeof(CBar) + 0;  // MATCH\n}")]
        table, summary = self.run_harvest(results, False, A, C)
        self.assertEqual(table["0x7100000100"]["kept"], "draft")
        self.assertTrue(table["0x7100000100"]["best_grade"].startswith("wrong reference"))
        self.assertEqual(table["0x7100000300"]["kept"], "match")      # the candidate that names the tree's
        self.assertEqual(summary["matched"], 1)
        with (nb.run_dir("match-fd") / "harvest.csv").open(newline="", encoding="utf-8") as fh:
            why = [r["why"] for r in csv.DictReader(fh) if r["custom_id"] == "fd-7100000100"][0]
        self.assertIn("0x7100200000 here and at 0x7100300000 in 5 reference(s) of the tree", why)

    def test_stray_names(self):
        tree = {"_ZTV4CBar": {0x10: 3, 0x20: 1}, "_ZN4CBarC1Ev": {0x40: 2}}
        self.assertEqual(mb.stray_names([("_ZTV4CBar", 0x10), ("_ZTV4CNew", 0x99)], tree), [])
        self.assertEqual(mb.stray_names([("_ZTV4CBar", 0x20)], tree), [])   # a use the tree has, though rarer
        got = mb.stray_names([("_ZN4CBarC1Ev", 0x48)], tree)
        self.assertEqual(got, ["_ZN4CBarC1Ev is at 0x48 here and at 0x40 in 2 reference(s) of the tree"])
        # two addresses with the same code (one template, two instantiations) are one meaning
        self.assertEqual(mb.stray_names([("_ZN4CBarC1Ev", 0x48)], tree, lambda a: b"same"), [])
        self.assertEqual(len(mb.stray_names([("_ZN4CBarC1Ev", 0x48)], tree, lambda a: bytes([a]))), 1)

    def test_dry_run_writes_nothing(self):
        before = (self.tree.root / "src/game/CFoo/CFoo.cpp").read_text(encoding="utf-8")
        results = [answer("fd-7100000100", "int fn_7100000100(CFoo* self) {\n    return self->value;  // MATCH\n}"),
                   answer("fd-7100000300", "int fn_7100000300(int x) {\n    return x;  // CLOSE\n}")]
        table, summary = self.run_harvest(results, True)
        self.assertEqual((table["0x7100000100"]["kept"], table["0x7100000300"]["kept"]), ("match", "draft"))
        self.assertEqual((self.tree.root / "src/game/CFoo/CFoo.cpp").read_text(encoding="utf-8"), before)
        self.assertEqual(self.added, [])
        self.assertEqual(self.index, [])
        self.assertTrue(summary["dry_run"])

    def harvest_again(self):
        self.assertEqual(mb.cmd_harvest(SimpleNamespace(run="match-fd", version="2.1.0", jobs=1, dry_run=False)), 0)
        d = nb.run_dir("match-fd")
        with (d / "first_draft.csv").open(newline="", encoding="utf-8") as fh:
            return {r["address"]: r for r in csv.DictReader(fh)}

    RESULTS = [answer("fd-7100000100", "int fn_7100000100(CFoo* self) {\n    return self->value;  // MATCH\n}"),
               answer("fd-7100000300", "int fn_7100000300(int x) {\n    return x + 0;  // CLOSE\n}"),
               answer("fd-7100009000", "int fn_7100009000(int x) {\n    return x;  // MATCH ALONE\n}")]

    def test_a_second_harvest_files_nothing_twice(self):
        first, _ = self.run_harvest(self.RESULTS)
        self.assertEqual({a: r["kept"] for a, r in first.items()},
                         {"0x7100000100": "match", "0x7100000300": "draft", "0x7100009000": "match"})
        unit = self.tree.root / "src/game/CFoo/CFoo.cpp"
        own = self.tree.root / first["0x7100009000"]["file"]
        texts = (unit.read_text(encoding="utf-8"), own.read_text(encoding="utf-8"))
        index = self.index
        again = self.harvest_again()
        self.assertEqual({a: (r["kept"], r["file"]) for a, r in again.items()},
                         {a: (r["kept"], r["file"]) for a, r in first.items()})
        self.assertEqual((unit.read_text(encoding="utf-8"), own.read_text(encoding="utf-8")), texts)
        self.assertEqual(texts[0].count("// MATCH"), 1)          # appended once, not twice
        self.assertEqual(self.index, index)
        self.assertEqual(len(self.added), 1)                       # the draft is filed once

    def test_a_draft_written_without_its_row_gets_the_row(self):
        self.run_harvest(self.RESULTS)
        drafts.write_index([])            # a harvest stopped after the draft's file, before its row
        again = self.harvest_again()
        self.assertEqual((again["0x7100000300"]["kept"], again["0x7100000300"]["file"]),
                         ("draft", "drafts/game/CFoo/fn_7100000300.cpp"))
        self.assertEqual([r["address"] for r in self.index], ["0x7100000300"])
        self.assertTrue(self.added[-1]["replace"])
        # another text for a function with a draft already: kept apart, the draft stays as it was
        old = (self.tree.root / "drafts/game/CFoo/fn_7100000300.cpp").read_text(encoding="utf-8")
        results = [self.RESULTS[0], answer("fd-7100000300", "int fn_7100000300(int x) {\n    return x - 0;  // CLOSE\n}"),
                   self.RESULTS[2]]
        with (nb.run_dir("match-fd") / "results.jsonl").open("w", encoding="utf-8") as fh:
            for r in results:
                fh.write(json.dumps(r) + "\n")
        again = self.harvest_again()
        self.assertEqual((again["0x7100000300"]["kept"], again["0x7100000300"]["file"]),
                         ("nothing", "has a draft already"))
        self.assertEqual((self.tree.root / "drafts/game/CFoo/fn_7100000300.cpp").read_text(encoding="utf-8"), old)

    def test_a_row_file_is_replaced_whole(self):
        drafts.write_index([{"address": "0x7100000100", "size": "8", "file": "drafts/a.cpp", "difference": "match",
                             "similarity": "100.0", "differing_instructions": "0", "from": "t", "note": ""}])
        # one file for the row, and no file left beside it
        self.assertEqual([p.name for p in drafts.INDEX.iterdir()], ["0x7100000100.csv"])


# ------------------------------------------------------------------------------------- fetch and the stop rule


class StopRule(unittest.TestCase):
    def setUp(self):
        self.tmp = tempfile.TemporaryDirectory()
        self.state = Path(self.tmp.name) / "name_batch"
        self.active = [mock.patch.object(nb, "STATE", self.state),
                       mock.patch.object(nb, "LEDGER", self.state / "ledger.csv"),
                       mock.patch("sys.stdout", new_callable=io.StringIO)]
        for p in self.active:
            p.start()

    def tearDown(self):
        for p in reversed(self.active):
            p.stop()
        self.tmp.cleanup()

    def harvested(self, run, band, functions, matched, when):
        d = self.state / run
        d.mkdir(parents=True, exist_ok=True)
        (d / "harvest.json").write_text(json.dumps({"pool": "first-draft", "band": band, "functions": functions,
                                                    "matched": matched, "harvested": when}), encoding="utf-8")

    def test_band_gate(self):
        self.assertEqual(fd.band_gate(self.state, "256-511", 0.03)[0], True)
        self.harvested("match-fd1", "256-511", 30, 0, "2026-11-29T10:00:00")
        ok, why = fd.band_gate(self.state, "256-511", 0.03)
        self.assertFalse(ok)
        self.assertIn("matched 0 of 30", why)
        self.assertTrue(fd.band_gate(self.state, "512-1023", 0.03)[0])
        self.harvested("match-fd2", "256-511", 30, 2, "2026-11-29T12:00:00")
        self.assertTrue(fd.band_gate(self.state, "256-511", 0.03)[0])   # the last harvest decides
        self.assertFalse(fd.band_gate(self.state, "256-511", 0.10)[0])

    def test_a_dry_run_harvest_closes_no_band(self):
        d = self.state / "match-fd1"
        d.mkdir(parents=True)
        (d / "harvest.json").write_text(json.dumps({"pool": "first-draft", "band": "256-511", "functions": 30,
                                                    "matched": 0, "dry_run": True,
                                                    "harvested": "2026-11-29T10:00:00"}), encoding="utf-8")
        self.assertTrue(fd.band_gate(self.state, "256-511", 0.03)[0])

    def make_run(self, run, band):
        reqs = [{"custom_id": "fd-7100000100", "params": {
            "model": mb.MODEL, "max_tokens": 32_000, "thinking": nb.THINKING,
            "output_config": {"effort": "high", "format": {"type": "json_schema", "schema": mb.SCHEMA}},
            "system": [{"type": "text", "text": "r"}],
            "messages": [{"role": "user", "content": [{"type": "text", "text": "t"}]}]}}]
        nb.write_run(run, mb.KIND["first-draft"], reqs, [{"custom_id": "fd-7100000100", "address": "0x7100000100"}],
                     {"ttl": "5m", "band": band})

    def submit(self, run, force=False):
        args = SimpleNamespace(run=run, budget=180.0, cap=80.0, min_band_rate=0.03, force_band=force)
        with mock.patch.object(nb, "cmd_submit", lambda a, client=None, lock=None: 0) as _:
            return mb.cmd_submit(args)

    def test_submit_refuses_a_closed_band_unless_forced(self):
        self.harvested("match-fd1", "256-511", 30, 0, "2026-11-29T10:00:00")
        self.make_run("match-fd2", "256-511")
        self.assertEqual(self.submit("match-fd2"), 2)
        self.assertIn("REFUSED", __import__("sys").stdout.getvalue())
        self.assertEqual(self.submit("match-fd2", force=True), 0)
        self.make_run("match-fd3", "512-1023")
        self.assertEqual(self.submit("match-fd3"), 0)

    def test_a_first_draft_run_may_be_named_fd(self):
        self.harvested("fd-pilot1", "256-511", 30, 0, "2026-11-29T10:00:00")     # found by the stop rule too
        self.make_run("fd-pilot2", "256-511")
        self.assertEqual(self.submit("fd-pilot2"), 2)
        self.assertEqual(self.submit("fd-pilot2", force=True), 0)
        mb.check_run_name("fd-x", "first-draft")
        mb.check_run_name("match-x", "first-draft")
        for run, pool in (("fd-x", "clean"), ("prop-1", "first-draft")):
            with self.assertRaises(SystemExit):
                mb.check_run_name(run, pool)
        (self.state / "fd-pilot2" / "batch.json").write_text(json.dumps({"id": "b"}), encoding="utf-8")
        self.assertEqual(mb.asked_before("first-draft"), {0x7100000100})

    def test_the_first_draft_cap_is_its_own(self):
        self.make_run("fd-a", "512-1023")
        nb.append_ledger({**{c: "0" for c in nb.LEDGER_COLUMNS}, "run": "match-c1", "kind": "match-clean",
                          "batch_id": "b1", "dollars": "83.11"})
        args = SimpleNamespace(run="fd-a", budget=500.0, cap=None, min_band_rate=0.03, force_band=False)
        created = []
        client = SimpleNamespace(messages=SimpleNamespace(batches=SimpleNamespace(
            create=lambda requests: created.append(requests) or SimpleNamespace(id="msgbatch_t",
                                                                                processing_status="in_progress"))))
        # the cap is checked by name_batch's submit, under its lock (nb.KIND_CAPS), not mocked away here
        nb.append_ledger({**{c: "0" for c in nb.LEDGER_COLUMNS}, "run": "fd-old", "kind": "match-first",
                          "batch_id": "b2", "dollars": str(mb.POOL_CAP["first-draft"])})
        self.assertEqual(mb.cmd_submit(args, client=client), 2)
        self.assertEqual(created, [])
        rows = nb.ledger_rows()[:-1]                              # without the first-draft row
        nb.LEDGER.unlink()
        for r in rows:
            nb.append_ledger(r)
        self.assertEqual(mb.cmd_submit(args, client=client), 0)  # the clean runs' total is not this pool's
        self.assertEqual(len(created), 1)

    def test_fetch_prices_a_one_hour_write_at_its_rate(self):
        self.make_run("fd-b", "256-511")
        (self.state / "fd-b" / "batch.json").write_text(json.dumps({"id": "msgbatch_y"}), encoding="utf-8")
        r = answer("fd-7100000100", "int fn_7100000100() {\n    return 1;\n}")
        r["result"]["message"]["usage"] = {"input_tokens": 0, "output_tokens": 0, "cache_read_input_tokens": 0,
                                           "cache_creation_input_tokens": 1_000_000,
                                           "cache_creation": {"ephemeral_1h_input_tokens": 1_000_000}}
        batches = SimpleNamespace(retrieve=lambda bid: SimpleNamespace(processing_status="ended"),
                                  results=lambda bid: iter([r]))
        with mock.patch.object(nb, "batch_id", lambda run: "msgbatch_y"):
            mb.cmd_fetch(SimpleNamespace(run="fd-b"), client=SimpleNamespace(messages=SimpleNamespace(batches=batches)))
        price = nb.price_of("claude-fable-5-2")
        self.assertEqual(float(nb.ledger_rows()[-1]["dollars"]), price["cache_write_1h"] * nb.BATCH_DISCOUNT)
        self.assertGreater(price["cache_write_1h"], price["cache_write_5m"])
        self.assertIn("1,000,000 of them at the 1-hour rate", __import__("sys").stdout.getvalue())

    def test_fetch_counts_the_requests_cut_off(self):
        self.make_run("match-fd2", "256-511")
        (self.state / "match-fd2" / "batch.json").write_text(json.dumps({"id": "msgbatch_x"}), encoding="utf-8")
        results = [answer("fd-7100000100", "int fn_7100000100() {\n}", stop="max_tokens"),
                   answer("fd-7100000200", "int fn_7100000200() {\n    return 1;\n}")]
        batches = SimpleNamespace(retrieve=lambda bid: SimpleNamespace(processing_status="ended"),
                                  results=lambda bid: iter(results))
        client = SimpleNamespace(messages=SimpleNamespace(batches=batches))
        with mock.patch.object(nb, "batch_id", lambda run: "msgbatch_x"):
            self.assertEqual(mb.cmd_fetch(SimpleNamespace(run="match-fd2"), client=client), 0)
        got = json.loads((self.state / "match-fd2" / "fetch.json").read_text(encoding="utf-8"))
        self.assertEqual((got["requests"], got["cut_off"]), (2, 1))
        self.assertIn("cut off by max_tokens: 1 of 2", __import__("sys").stdout.getvalue())
        # what the cut-off request cost is lost, and said: its usage at the batch rates
        lost = nb.dollars(nb.usage_of(results[0]))
        self.assertGreater(lost, 0)
        self.assertEqual(got["cut_off_dollars"], round(lost, 4))
        self.assertEqual(got["dollars"], round(2 * lost, 4))
        self.assertIn(f"${lost:.2f} lost to them", __import__("sys").stdout.getvalue())
        self.assertEqual(mb.stop_reason(results[0]), "max_tokens")


if __name__ == "__main__":
    unittest.main()
