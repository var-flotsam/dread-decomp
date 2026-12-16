"""tools/fakematch.py on small inline sources (no game data)."""

import contextlib
import io
import subprocess
import tempfile
import unittest
from pathlib import Path
from unittest import mock

from tools.tests import _path  # noqa: F401
import fakematch


def kinds(text: str) -> list[tuple[int, str, str | None]]:
    return [(h.line, h.kind, h.function) for h in fakematch.scan_text("x.cpp", text)]


class ScanTest(unittest.TestCase):
    def test_offset_cast_in_a_function(self):
        src = "u32 fn_7100000100(void* p) {\n    return *(u32*)((char*)p + 0x10);\n}\n"
        self.assertEqual(kinds(src), [(2, "offset-cast", "fn_7100000100")])

    def test_vtable_address_point_on_a_global_is_not_counted(self):
        src = "void fn_7100000100(Foo* f) {\n    f->vt = reinterpret_cast<char*>(g_unk_7101000000) + 0x10;\n}\n"
        self.assertEqual(kinds(src), [])

    def test_volatile_but_not_asm_volatile(self):
        src = ("void fn_7100000100(Foo* f) {\n    volatile s32 k = f->kind;\n"
               "    // keeps the reload\n    asm volatile(\"\" ::: \"memory\");\n}\n")
        self.assertEqual(kinds(src), [(2, "volatile", "fn_7100000100"), (4, "barrier", "fn_7100000100")])

    def test_every_spelling_of_asm_and_volatile(self):
        src = ("void fn_7100000100(Foo* f) {\n    __volatile__ s32 k = f->kind;\n    __volatile s32 j = k;\n"
               "    // keeps the reload\n    __asm(\"\" ::: \"memory\");\n"
               "    // and again\n    __asm __volatile__(\"\" ::: \"memory\");\n}\n")
        self.assertEqual(kinds(src), [(2, "volatile", "fn_7100000100"), (3, "volatile", "fn_7100000100"),
                                      (5, "barrier", "fn_7100000100"), (7, "barrier", "fn_7100000100")])

    def test_barrier_needs_a_comment(self):
        bare = "void fn_7100000100(u64 n) {\n    asm(\"\" : \"+r\"(n));\n}\n"
        self.assertEqual([k for _, k, _ in kinds(bare)], ["barrier", "barrier-no-comment"])
        trailing = "void fn_7100000100(u64 n) {\n    asm(\"\" : \"+r\"(n));  // keeps n live\n}\n"
        self.assertEqual([k for _, k, _ in kinds(trailing)], ["barrier"])

    def test_empty_if_but_not_empty_loop(self):
        src = ("void fn_7100000100(Foo* f) {\n    if (f->a) {\n    }\n"
               "    while (Poll(f) == 2) {\n    }\n    for (;;) {}\n}\n")
        self.assertEqual(kinds(src), [(2, "empty-block", "fn_7100000100")])

    def test_patterns_in_comments_and_strings_are_ignored(self):
        src = ("// *(u32*)((char*)p + 0x10) volatile\n"
               "void fn_7100000100() {\n    Log(\"volatile (char*)p + 4\");\n}\n")
        self.assertEqual(kinds(src), [])

    def test_member_defined_in_its_struct(self):
        src = ("struct UnkQuery {\n    u32 a;\n    void Set(u32 v) {\n"
               "        __builtin_memcpy(&a, &v, 4);\n    }\n};\n")
        self.assertEqual(kinds(src), [(4, "fixed-store", "UnkQuery::(member)"),
                                      (4, "untyped-store", "UnkQuery::(member)")])

    def test_inlining_attributes(self):
        src = ("__attribute__((flatten)) u32* fn_7100000100(Vec* v, u32 i) {\n    return &v->GrowAt(i);\n}\n"
               "// the original's copy\n__attribute__((noinline))\nvoid fn_7100000200() {\n}\n"
               "static inline __attribute__((always_inline)) void Helper() {}\n"
               "[[gnu::flatten]] void fn_7100000300() {}\n"
               "__attribute__((aligned(8))) u8 g_buf[8];\n"
               "// one line\n__attribute__((flatten)) u32* fn_7100000400(Vec* v, u32 i) { return &v->GrowAt(i); }\n")
        self.assertEqual(kinds(src), [(1, "inlining", "fn_7100000100"), (5, "inlining", "fn_7100000200"),
                                      (8, "inlining", "Helper"), (9, "inlining", "fn_7100000300"),
                                      (12, "inlining", "fn_7100000400")])

    def test_tags_of_a_header_s_inlining_definitions(self):
        header = ("struct Tag {};\nstruct Other {};\nstruct Id {\n    Id(Tag, const char* s);\n};\n"
                  "// struct Commented {};\n"
                  "__attribute__((always_inline)) inline Id::Id(Tag, const char* s) : p(s) {}\n"
                  "__attribute__((always_inline)) void Use(Other o);\n"
                  "inline void Plain(Other o) {}\n")
        self.assertEqual(fakematch.inline_tags([header]), {"Tag"})

    def test_building_a_tag_calls_the_header_s_inlining_definition(self):
        src = ("using ns::Tag;\n"
               "void fn_7100000100() {\n    Id a(Tag(), \"a\");\n}\n"
               "void fn_7100000200(Tag t) {\n    Id b(ns::Tag{}, nullptr);\n}\n"
               "void fn_7100000300() {\n    Id c(\"Tag()\");\n}\n")
        hits = [(h.line, h.kind, h.function) for h in fakematch.scan_text("x.cpp", src, {"Tag"})]
        self.assertEqual(hits, [(3, "inlining", "fn_7100000100"), (6, "inlining", "fn_7100000200")])

    def test_a_tag_in_a_type_of_the_file_steers_the_functions_that_build_one(self):
        src = ("struct Tip {\n    Id id;\n    Tip() : id(Tag(), nullptr) {}\n};\n"
               "void fn_7100000100(TipList* list) {\n    Tip tip;\n    Add(list, tip);\n}\n"
               "void fn_7100000200(Tip* tip, const Tip& other) {\n    *tip = other;\n}\n"
               "void fn_7100000300(TipList* list) {\n    Grow(list);\n}\n")
        hits = [(h.line, h.kind, h.function) for h in fakematch.scan_text("x.cpp", src, {"Tag"})]
        self.assertEqual(hits, [(3, "inlining", "Tip::(member)"), (6, "inlining", "fn_7100000100")])

    def test_the_string_id_tag_is_found_in_the_headers(self):
        self.assertEqual(fakematch.header_tags().get("StrIdInline"), "inlining")

    def test_tags_of_a_header_s_explicit_specializations(self):
        header = ("struct Pick {};\nstruct Other {};\nstruct Id {\n    template <class Tag>\n"
                  "    Id(Tag, const Id& other);\n};\n"
                  "template <>\ninline Id::Id(Pick, const Id& other) : p(other.p) {}\n"
                  "template <> struct Traits<Other> {};\n"
                  "inline void Plain(Other o) {}\n")
        self.assertEqual(fakematch.form_tags([header]), {"Pick"})
        self.assertEqual(fakematch.inline_tags([header]), set())

    def test_building_a_form_tag_is_a_tag_hit(self):
        src = ("struct Desc {\n    Id id;\n    template <class... T>\n"
               "    explicit Desc(T... t) : id(t..., Empty()) {}\n};\n"
               "void fn_7100000100() {\n    Desc d(Pick{});\n}\n"
               "void fn_7100000200() {\n    Desc d;\n}\n"
               "void fn_7100000300() {\n    Id a(Inline(), \"a\");\n}\n")
        hits = [(h.line, h.kind, h.function) for h in
                fakematch.scan_text("x.cpp", src, {"Pick": "tag", "Inline": "inlining"})]
        self.assertEqual(hits, [(7, "tag", "fn_7100000100"), (13, "inlining", "fn_7100000300")])

    def test_the_sound_path_copy_tag_is_found_in_the_headers(self):
        self.assertEqual(fakematch.header_tags().get("UnkCopyByPointer"), "tag")

    def test_an_inlining_attribute_steers_the_headline(self):
        import progress
        self.assertIn("inlining", progress.STEERING)
        self.assertIn("tag", progress.STEERING)

    def test_union_kinds(self):
        steer = ["s32 ref_count;", "CStrId id;", "void* object; u64 raw;", "A* owner; B* weak_owner;",
                 "u32 a, b;", "void (*fn)(void*);", "CStrId id; Slot() {} ~Slot() { id.~CStrId(); }",
                 "bool empty; u8 shown;"]
        honest = ["u64 key; const u64* key_ref;", "f32 f; u32 u;", "u8 inline_data[8]; u8* data;",
                  "Value value; Ref ref;", "u32 flags; u8 kinds;", "struct { u32 a; u32 b; } pair; u64 raw;", ""]
        for body in steer:
            self.assertTrue(fakematch.union_steers(fakematch.union_members(body)), body)
        for body in honest:
            self.assertFalse(fakematch.union_steers(fakematch.union_members(body)), body)

    def test_a_union_in_a_function(self):
        src = "void fn_7100000100(Foo* f) {\n    if (f) {\n        union {\n            CStrId id;\n        } t;\n    }\n}\n"
        self.assertEqual(kinds(src), [(3, "union", "fn_7100000100")])

    def test_a_union_in_a_type_steers_the_functions_that_reach_it(self):
        src = ("struct Entry {\n    union {\n        s32 ref_count;\n    };\n    s32 plain;\n"
               "    void Drop() { --ref_count; }\n};\n"
               "struct Other {\n    s32 ref_count;\n};\n"
               "union Slot {\n    Entry* p;\n};\n"
               "void fn_7100000100(Entry* e) {\n    if (--e->ref_count == 0)\n        Free(e);\n}\n"
               "void fn_7100000200(Entry* e) {\n    e->plain = 0;\n}\n"
               "void fn_7100000300(Other* o) {\n    --o->ref_count;\n}\n"
               "void fn_7100000400(Slot* s) {\n    Use(s);\n}\n"
               "s32 Entry::Count() const {\n    return ref_count;\n}\n"
               "A::A() : id{}, b(2) {\n    union {\n        CStrId id;\n    };\n}\n")
        self.assertEqual(kinds(src), [(2, "union", "Entry::(member)"), (6, "union", "Drop"),
                                      (11, "union", "Slot::(member)"), (15, "union", "fn_7100000100"),
                                      (24, "union", "fn_7100000400"),   # not fn_7100000300: Other's own
                                      (28, "union", "Entry::Count"), (31, "union", "A::A")])

    def test_a_union_reached_through_a_declared_pointer(self):
        src = ("struct Counted {\n    union {\n        s32 ref_count;\n    };\n};\n"
               "struct Holder {\n    Counted* counted;\n    Entry* id;\n"
               "    void Ref() { ++id->ref_count; }\n    void Drop() { --counted->ref_count; }\n};\n")
        self.assertEqual(kinds(src), [(2, "union", "Counted::(member)"), (10, "union", "Drop")])

    def test_a_steering_form_in_an_inline_helper_steers_its_callers(self):
        src = ("static inline u32 Peek(Foo* f) {\n    volatile u32 k = f->kind;\n    return k;\n}\n"
               "u32 Plain(Foo* f) {\n    volatile u32 k = f->kind;\n    return k;\n}\n"
               "void fn_7100000100(Foo* f) {\n    Use(Peek(f));\n}\n"
               "void fn_7100000200(Foo* f) {\n    Use(Plain(f));\n}\n"
               "inline u32 Twice(Foo* f) { return Peek(f) + 1; }\n"
               "void fn_7100000300(Foo* f) {\n    Use(Twice(f));\n}\n")
        hits = [(h.line, h.kind, h.function, h.via) for h in fakematch.scan_text("x.cpp", src, set())]
        self.assertEqual(hits, [(2, "volatile", "Peek", None), (6, "volatile", "Plain", None),
                                (10, "volatile", "fn_7100000100", "Peek"),   # not fn_7100000200: Plain is no helper
                                (15, "volatile", "Twice", "Peek"), (17, "volatile", "fn_7100000300", "Twice")])

    def test_an_operator_helper_is_called_by_an_assignment_to_its_type(self):
        src = ("struct View {\n    char* copy;\n    union {\n        s32 ref_count;\n    };\n};\n"
               "struct Element {\n    View* counted;\n"
               "    Element& operator=(const Element& o) {\n        Assign(o);\n        return *this;\n    }\n"
               "    void Assign(const Element& o) { --counted->ref_count; }\n};\n"
               "typedef Pair<Element, u32> ElementValue;\n"
               "void fn_7100000100(ElementValue* self, const ElementValue* o) {\n    self->Get() = o->value;\n}\n"
               "void fn_7100000200(ElementValue* self, Element* e) {\n    Element* p = e;\n    self->count = 1;\n}\n"
               "void fn_7100000300(Element* a, const Element& b) {\n    *a = b;\n}\n")
        hits = [(h.line, h.function, h.via) for h in fakematch.scan_text("x.cpp", src, set()) if h.kind == "union"]
        self.assertEqual(hits, [(3, "View::(member)", None), (10, "operator=", "Assign"), (13, "Assign", None),
                                (17, "fn_7100000100", "operator="), (24, "fn_7100000300", "operator=")])

    def test_an_assignment_to_a_container_of_the_type_is_not_the_operator(self):
        src = ("struct Element {\n    union {\n        s32 ref_count;\n    };\n"
               "    Element& operator=(const Element& o) {\n        ref_count = o.ref_count;\n        return *this;\n    }\n};\n"
               "typedef Vector<Element> Elements;\n"
               "typedef Element Item;\n"
               "Elements* fn_7100000100(Elements* v, Elements* o) { return &(*v = static_cast<Elements&&>(*o)); }\n"
               "void fn_7100000200(Item* a, const Element& b) {\n    *a = b;\n}\n")
        hits = [(h.line, h.function, h.via) for h in fakematch.scan_text("x.cpp", src, set()) if h.kind == "union"]
        self.assertEqual(hits, [(2, "Element::(member)", None), (6, "operator=", None),
                                (14, "fn_7100000200", "operator=")])   # not fn_7100000100: Vector's own operator=

    def test_aliases_of_a_type(self):
        code = ("using A = ns::Element;\ntypedef const A B;\ntypedef Vector<Element> C;\nusing D = Element*;\n"
                "typedef struct Element E;\n")
        self.assertEqual(fakematch.aliases_of(code, "Element"), {"Element", "A", "B", "E"})

    def test_a_constructor_helper_is_called_by_building_one(self):
        src = ("struct Slot {\n    u32 v;\n    Slot(void* p) : v(*(u32*)((char*)p + 8)) {}\n};\n"
               "void fn_7100000100(void* p) {\n    Slot s(p);\n    Use(s);\n}\n"
               "void fn_7100000200(Slot* s) {\n    Use(s);\n}\n")
        hits = [(h.line, h.kind, h.function, h.via) for h in fakematch.scan_text("x.cpp", src, set())]
        self.assertEqual(hits, [(3, "offset-cast", "Slot::(member)", None),
                                (6, "offset-cast", "fn_7100000100", "Slot")])

    def test_a_helper_in_a_file_local_header(self):
        import tempfile
        from pathlib import Path
        with tempfile.TemporaryDirectory() as d:
            root = Path(d)
            (root / "src" / "game").mkdir(parents=True)
            (root / "include").mkdir()
            (root / "src" / "game" / "Local.h").write_text(
                "#pragma once\ninline void Touch(u64 n) {\n    // keeps n live\n    asm(\"\" : \"+r\"(n));\n}\n")
            (root / "include" / "Shared.h").write_text(
                "#pragma once\ninline void Other(u64 n) {\n    // keeps n live\n    asm(\"\" : \"+r\"(n));\n}\n")
            src = ("#include \"Local.h\"\n#include \"Shared.h\"\n"
                   "void fn_7100000100(u64 n) {\n    Touch(n);\n}\n"
                   "void fn_7100000200(u64 n) {\n    Other(n);\n}\n")
            old, fakematch.ROOT = fakematch.ROOT, root
            fakematch._LOCAL_HELPERS.clear()
            try:
                hits = [(h.line, h.kind, h.function, h.via)
                        for h in fakematch.scan_text("src/game/a.cpp", src, set())]
            finally:
                fakematch.ROOT = old
                fakematch._LOCAL_HELPERS.clear()
        self.assertEqual(hits, [(4, "barrier", "fn_7100000100", "Touch")])

    def test_a_helper_with_a_form_of_its_own_passes_on_its_callees_forms(self):
        # #810's gap: Both has a volatile of its own and calls Peek (a barrier); a caller of Both gets both kinds
        src = ("static inline void Peek(u64 n) {\n    // keeps n live\n    asm(\"\" : \"+r\"(n));\n}\n"
               "static inline u32 Both(Foo* f) {\n    volatile u32 k = f->kind;\n    Peek(k);\n    return k;\n}\n"
               "void fn_7100000100(Foo* f) {\n    Use(Both(f));\n}\n")
        hits = [(h.line, h.kind, h.function, h.via) for h in fakematch.scan_text("x.cpp", src, set())]
        self.assertIn((11, "barrier", "fn_7100000100", "Both"), hits)
        self.assertIn((11, "volatile", "fn_7100000100", "Both"), hits)

    def test_an_offset_helper_steers_its_callers(self):
        # the review's example shape (CRotationalPlatformComponent's constructor): stores through At<T>(self, 0x..)
        src = ("template <class T>\nstatic inline T& At(void* base, u64 offset) {\n"
               "    return *reinterpret_cast<T*>(reinterpret_cast<char*>(base) + offset);\n}\n"
               "void fn_7100000100(Foo* self) {\n    At<void**>(self, 0x40) = nullptr;\n    At<u32>(self, 0x60) = 10;\n}\n"
               "void fn_7100000200(Foo* self) {\n    self->count = 0;\n}\n")
        hits = [(h.line, h.kind, h.function, h.via) for h in fakematch.scan_text("x.cpp", src, set())]
        self.assertEqual(hits, [(3, "offset-helper", "At", None), (6, "offset-helper", "fn_7100000100", "At")])

    def test_offset_helper_look_alikes(self):
        # a function of the game that takes an offset is no helper; an inline function adding a local is none either
        src = ("void* fn_7100000100(void* base, u64 offset) {\n    return reinterpret_cast<char*>(base) + offset;\n}\n"
               "static inline Entry* EraseAt(Entry* base, const u32* it) {\n    u64 offset = *it * 0x18;\n"
               "    return reinterpret_cast<Entry*>(reinterpret_cast<char*>(base) + offset);\n}\n"
               "void fn_7100000200(Foo* self) {\n    Use(fn_7100000100(self, 0x40), EraseAt(self->items, &self->at));\n}\n")
        self.assertEqual(kinds(src), [])

    def test_offset_forms(self):
        src = ("bool fn_7100000100(u8* self, Foo* other) {\n"
               "    u32 a = reinterpret_cast<u8*>(other)[0x50c];\n"
               "    u32 b = *reinterpret_cast<u32*>(self + 0x58);\n"
               "    u8* raw = other->bytes;\n"
               "    return self[0x146f9] && raw[0x10] && reinterpret_cast<char*>(other) + 0x1b00;\n}\n")
        # the last is an offset cast already; the byte pointers beside it are the line's offset form
        self.assertEqual(kinds(src), [(2, "offset-form", "fn_7100000100"), (3, "offset-form", "fn_7100000100"),
                                      (5, "offset-cast", "fn_7100000100"), (5, "offset-form", "fn_7100000100")])

    def test_offset_form_look_alikes(self):
        src = ("u32 fn_7100000100(const char* name, const char* colon, Block* b, Foo* x, u32* p) {\n"
               "    char text[0x80];\n"
               "    Use(name[0], colon + 1, reinterpret_cast<Header*>(b) + 1, (u32*)p[4], text[0x10]);\n"
               "    Use(reinterpret_cast<void**>(g_unk_7101a20f88 + 0x10), reinterpret_cast<T*>(x->items[2]));\n"
               "    return fn_7100000200(reinterpret_cast<Ability*>(x)) - 3;\n}\n")
        self.assertEqual(kinds(src), [])

    def test_a_member_s_address_cast_and_indexed_is_an_offset_form(self):
        # follow-up (d) of the 2026-12-01 review: memory reached by its distance from a member, each spelling
        lines = ["((Item*)&self->head)[1]", "(Item*)&self->head + 1", "*((u32*)&obj.base + 2)",
                 "reinterpret_cast<Item*>(&self->head)[1]", "(reinterpret_cast<Item*>(&self->a.b))[3]",
                 "reinterpret_cast<u32*>(&obj.base) + 0x2", "(T*)(void*)&self->head - 1",
                 "static_cast<T*>(static_cast<void*>(&self->head)) + 1", "static_cast<T*>((void*)&obj.base)[2]"]
        for line in lines:
            src = "u32 fn_7100000100(Foo* self, Foo obj) {\n    return Use(" + line + ");\n}\n"
            self.assertEqual(kinds(src), [(2, "offset-form", "fn_7100000100")], line)

    def test_a_member_s_address_passed_on_or_an_element_s_address_is_not(self):
        src = ("void fn_7100000100(Foo* self, Foo obj, s32 i) {\n"
               "    Use(&self->head, (Item*)&obj.base, reinterpret_cast<Item*>(&self->head));\n"   # passed on as it is
               "    memcpy((u8*)&self->head, src, 8);\n    __builtin_memset((char*)&obj.base, 0, 4);\n"
               "    Use((Item*)&self->items[1], &self->items[2], (T*)(&self->head)[1]);\n"   # an element's address
               "    Use(((Item*)&self->head)[0], (Item*)&self->head + i, fn_7100000200((T*)&self->head) + 1);\n}\n")
        self.assertEqual([k for k in kinds(src) if k[1] == "offset-form"], [])

    def test_an_offset_cast_is_not_an_offset_form_too(self):
        src = "u32 fn_7100000100(void* p) {\n    return *(u32*)((char*)p + 0x10);\n}\n"
        self.assertEqual(kinds(src), [(2, "offset-cast", "fn_7100000100")])

    def test_goto_needs_its_comment(self):
        src = ("void fn_7100000100(Foo* f) {\n    if (!f)\n        goto done;\n"                     # 3: bare
               "    // the original jumps over the second call\n    if (f->a)\n        goto done;\n"   # 6: above its if
               "    // straight to the end\n    goto done;\n"                                          # 8: above
               "    goto done;  // as the original\n"                                                 # 9: trailing
               "done:\n    Use(f);\n}\n")
        self.assertEqual([(ln, k) for ln, k, _ in kinds(src)],
                         [(3, "goto"), (3, "goto-no-comment"), (6, "goto"), (8, "goto"), (9, "goto")])

    def test_fixed_size_stores(self):
        src = ("void fn_7100000100(Foo* self, const Foo& o) {\n"
               "    __builtin_memset(&self->field_0x1c0, 0, 0x23);\n"
               "    __builtin_memcpy(&self->pos, &o.pos, sizeof(self->pos));\n"
               "    __builtin_memcpy(self->data, o.data, (u64)o.count * sizeof(u64));\n}\n"
               "template <u64 N>\nvoid Copy(u8* bytes, const u8* other) {\n    __builtin_memcpy(bytes, other, N);\n}\n")
        self.assertEqual([(ln, k) for ln, k, _ in kinds(src)],
                         [(2, "fixed-store"), (2, "untyped-store"), (3, "fixed-store"), (3, "untyped-store"),
                          (4, "untyped-store"), (8, "untyped-store")])

    def test_the_new_kinds_steer_the_headline(self):
        import progress
        for k in ("offset-form", "offset-helper", "goto-no-comment"):
            self.assertIn(k, progress.STEERING)
        self.assertNotIn("goto", progress.STEERING)
        self.assertNotIn("untyped-store", progress.STEERING)
        self.assertEqual("fixed-store" in progress.STEERING, progress.COUNT_FIXED_STORES)

    def test_a_union_steers_the_headline(self):
        import progress
        self.assertIn("union", progress.STEERING)

    def test_attribute_before_the_name(self):
        src = ("__attribute__((visibility(\"hidden\"))) void fn_7100000100(void* p) {\n"
               "    *(u8*)((u8*)p + 3) = 0;\n}\n")
        self.assertEqual(kinds(src), [(2, "offset-cast", "fn_7100000100")])


# gen_reflection.py's padding_lines() form, in a hand-written file (the 2026-12-15 audit, section 2.12).
PADDED = ("// Statics of this TU that aren't reconstructed: padding.\n"
          "namespace {\n"
          "alignas(8) char unk_statics_0[0x90];\n"
          "char unk_statics_anchor;\n"
          "}  // namespace\n"
          "void refl_UnkStaticsUse_7100000100(void** out) {\n"
          "    out[0] = unk_statics_0;\n"
          "    out[1] = &unk_statics_anchor;\n"
          "}\n"
          "u32 fn_7100000200(u32 a) {\n    static u32 s_count;\n    return s_count += a;\n}\n"
          "void CFoo::Update() {\n    Tick();\n}\n")


class Padding(unittest.TestCase):
    def test_padding_is_a_hit_in_each_function_of_the_file_but_its_use_function(self):
        self.assertEqual(kinds(PADDED), [(3, "padding", "fn_7100000200"), (3, "padding", "CFoo::Update")])

    def test_a_file_without_padding_has_none(self):
        self.assertEqual(kinds("u32 fn_7100000200(u32 a) {\n    char unk_buffer[4];\n    return a;\n}\n"), [])

    def test_padding_in_any_spelling_of_its_names_is_found(self):
        use = "u32 fn_7100000200(u32 a) {\n    return a;\n}\n"
        for decl in ("u8 unk_statics_0[0x10];", "char unk_statics_0[0x10] = {};", "char unk_statics_0[2][8];",
                     "char unk_statics_0[0x10], unk_statics_anchor;", "alignas(8) u64 unk_statics_0[2];",
                     "static char unk_statics_tail;"):
            with self.subTest(decl=decl):
                self.assertEqual(kinds(f"namespace {{\n{decl}\n}}\n" + use), [(2, "padding", "fn_7100000200")])
        # the use function alone is the form too; a name in a comment is not
        self.assertEqual(kinds("void refl_UnkStaticsUse_7100000100(void** out) {\n    out[0] = g_x;\n}\n" + use),
                         [(1, "padding", "fn_7100000200")])
        self.assertEqual(kinds("// no unk_statics_0 here\n" + use), [])

    def test_padding_steers_the_headline_but_is_no_pattern_refl_families_reads(self):
        import progress
        self.assertIn("padding", fakematch.KINDS)
        self.assertIn("padding", progress.STEERING)
        self.assertNotIn("padding", fakematch.PATTERNS)   # every generated reflection source has padding


class Cleanup(unittest.TestCase):
    """--cleanup (section 2.12): every function with a steering form or padding statics, marked or not."""

    def rows(self, text, path="x.cpp"):
        return fakematch.cleanup_rows(path, text, fakematch.scan_text(path, text))

    def test_marked_and_unmarked(self):
        src = ("// CLEANUP(steering): barrier: keeps the second load of n\n"
               "void fn_7100000100(u64 n) {\n    // keeps n live\n    asm(\"\" : \"+r\"(n));\n}\n"
               "\n"
               "// Reads the count.\n"
               "void fn_7100000200(u64 n) {\n    // keeps n live\n    asm(\"\" : \"+r\"(n));\n}\n"
               "u32 fn_7100000300(u32 a) {\n    return a;\n}\n")
        self.assertEqual(self.rows(src), [(2, "fn_7100000100", ["barrier"], True),
                                          (8, "fn_7100000200", ["barrier"], False)])

    def test_the_mark_may_stand_above_an_attribute_or_template_line(self):
        src = ("// CLEANUP(steering): inlining: the caller keeps its own copy\n"
               "// NON_MATCHING(minor): registers\n"
               "__attribute__((noinline))\n"
               "u32 fn_7100000100(u32 a) {\n    return a + 1;\n}\n")
        self.assertEqual(self.rows(src), [(4, "fn_7100000100", ["inlining"], True)])

    def test_a_blank_line_or_code_between_ends_the_comment_above(self):
        raw = ["// CLEANUP(steering): barrier", "", "void f() {"]
        self.assertFalse(fakematch.cleanup_marked(raw, 3))
        raw = ["// CLEANUP(steering): barrier", "int x;", "void f() {"]
        self.assertFalse(fakematch.cleanup_marked(raw, 3))
        self.assertTrue(fakematch.cleanup_marked(["void f() {  // CLEANUP(steering): union"], 1))

    def test_the_mark_may_stand_above_a_return_type_or_specifier_line(self):
        self.assertTrue(fakematch.cleanup_marked(["// CLEANUP(steering): union", "static inline u32", "f() {"], 3))
        self.assertTrue(fakematch.cleanup_marked(["// CLEANUP(steering): union", "inline", "const CFoo*",
                                                  "CBar::Get() {"], 4))
        # a label or an access specifier is no part of a definition's head
        self.assertFalse(fakematch.cleanup_marked(["// CLEANUP(steering): union", "public:", "void f() {"], 3))
        self.assertFalse(fakematch.cleanup_marked(["// CLEANUP(steering): union", "g(x)", "void f() {"], 3))
        # a long line that is no head is refused in one pass (a pattern of alternatives backtracked for minutes)
        self.assertFalse(fakematch.cleanup_marked(["// CLEANUP(steering): union", "a" * 4000 + " b(", "void f() {"], 3))

    def test_a_mark_with_no_form_in_the_file_is_listed_and_found(self):
        # the form sits in a header under include/ (a union in the class's layout): the scan of this file cannot
        # see it, so the mark is what counts the function (progress.quality_by_address)
        src = ('#include "game/CZzThing.h"\n'
               "// CLEANUP(steering): union: CZzThing::count, in its header, keeps the reload\n"
               "s32 fn_7100000100(CZzThing* t) {\n    return t->count + t->count;\n}\n"
               "s32 fn_7100000200(CZzThing* t) {\n    return t->kind;\n}\n")
        self.assertEqual(self.rows(src), [(3, "fn_7100000100", [], True)])
        self.assertEqual(fakematch.marked_definitions(src), [(3, "fn_7100000100")])
        self.assertEqual(fakematch.marked_definitions(src.replace("CLEANUP(steering)", "Reads")), [])

    def test_padding_puts_each_function_of_the_file_in_the_list(self):
        rows = self.rows(PADDED)
        self.assertEqual([(fn, ks, mark) for _, fn, ks, mark in rows],
                         [("fn_7100000200", ["padding"], False), ("CFoo::Update", ["padding"], False)])
        self.assertEqual([line for line, *_ in rows], [10, 14])   # each definition's line, not the padding's

    def test_a_goto_with_its_comment_is_not_listed(self):
        src = ("void fn_7100000100(u32 a) {\n    if (a)\n        // the original's early exit\n"
               "        goto out;\n    Tick();\nout:\n    return;\n}\n")
        self.assertEqual(self.rows(src), [])

    def test_the_report_never_fails(self):
        with tempfile.TemporaryDirectory() as tmp:
            root = Path(tmp).resolve()
            p = root / "src" / "game" / "a.cpp"
            p.parent.mkdir(parents=True)
            p.write_text("void fn_7100000100(u64 n) {\n    // keeps n\n    asm(\"\" : \"+r\"(n));\n}\n",
                         encoding="utf-8")
            with mock.patch.object(fakematch, "ROOT", root), mock.patch.object(fakematch, "_HEADER_TAGS", {}), \
                    contextlib.redirect_stdout(io.StringIO()) as out:
                self.assertEqual(fakematch.report_cleanup([p]), 0)
        lines = out.getvalue().splitlines()
        self.assertEqual(lines[0], "src/game/a.cpp:1  UNMARKED  fn_7100000100  barrier")
        self.assertTrue(lines[-1].startswith("1 functions with a steering form, padding statics or the cleanup mark, "
                                             "and 0 types with a steering form, in 1 files: of the functions 0 "
                                             "marked (0 with no form in their file), 1 UNMARKED"), lines[-1])

    def test_the_report_reads_include_counts_types_apart_and_skips_generated_headers(self):
        with tempfile.TemporaryDirectory() as tmp:
            root = Path(tmp).resolve()
            header = root / "include" / "game" / "CZzThing.h"
            header.parent.mkdir(parents=True)
            header.write_text("struct CZzThing {\n    s32 kind;\n    union {\n        s32 count;\n    };\n};\n",
                              encoding="utf-8")
            generated = root / "include" / "reflected" / "R.h"
            generated.parent.mkdir(parents=True)
            generated.write_text(header.read_text(encoding="utf-8"), encoding="utf-8")
            src = root / "src" / "game" / "zz.cpp"
            src.parent.mkdir(parents=True)
            src.write_text('#include "game/CZzThing.h"\n// CLEANUP(steering): union: the count in CZzThing.h\n'
                           "s32 fn_7100000100(CZzThing* t) {\n    return t->count;\n}\n", encoding="utf-8")
            argv = ["fakematch.py", "--cleanup"]
            with mock.patch.object(fakematch, "ROOT", root), mock.patch.object(fakematch.sys, "argv", argv), \
                    mock.patch.object(fakematch, "_HEADER_TAGS", {}), contextlib.redirect_stdout(io.StringIO()) as out:
                self.assertEqual(fakematch.main(), 0)
        lines = out.getvalue().splitlines()
        self.assertIn("include/game/CZzThing.h:1  UNMARKED  CZzThing::(member)  union", lines)
        self.assertIn(f"src/game/zz.cpp:3  marked    fn_7100000100  {fakematch.NO_FORM_HERE}", lines)
        self.assertFalse(any("reflected" in x for x in lines), lines)
        self.assertTrue(lines[-1].startswith("1 functions with a steering form, padding statics or the cleanup mark, "
                                             "and 1 types with a steering form, in 2 files: of the functions 1 marked "
                                             "(1 with no form in their file), 0 UNMARKED"), lines[-1])


class InliningRemoval(unittest.TestCase):
    TEXT = ("// keeps __attribute__((noinline)) in a comment\n"
            "static inline __attribute__((always_inline)) u32 Peek(Foo* f) { return f->a; }\n"
            "__attribute__((noinline))\n"
            "void fn_7100000100(Foo* f) {\n    Use(Peek(f));\n}\n"
            "void fn_7100000200(Foo* f) __attribute__((flatten));\n"
            "[[gnu::always_inline]] void Poke(Foo* f) { f->a = 0; }\n")

    def edits(self, hint=False):
        found = fakematch.inlining_attributes(self.TEXT)
        return [fakematch.without_attribute(self.TEXT, s, e, hint).split("\n") for s, e, _ in found]

    def test_attributes_found_outside_comments(self):
        found = fakematch.inlining_attributes(self.TEXT)
        self.assertEqual([w for _, _, w in found], ["always_inline", "noinline", "flatten", "always_inline"])
        self.assertEqual([self.TEXT[:s].count("\n") + 1 for s, _, _ in found], [2, 3, 7, 8])

    def test_each_edit(self):
        inline, alone, after, gnu = self.edits()
        self.assertEqual(inline[1], "static inline u32 Peek(Foo* f) { return f->a; }")
        self.assertEqual(alone[2], "void fn_7100000100(Foo* f) {")   # its line goes
        self.assertEqual(len(alone), len(self.TEXT.split("\n")) - 1)
        self.assertEqual(after[6], "void fn_7100000200(Foo* f);")
        self.assertEqual(gnu[7], "void Poke(Foo* f) { f->a = 0; }")
        self.assertEqual(fakematch.inlining_attributes("\n".join(gnu)), fakematch.inlining_attributes(self.TEXT)[:3])

    def test_continuation_lines_move_with_the_parenthesis(self):
        text = ("static inline __attribute__((always_inline)) void Move(Foo* dst,\n"
                + " " * 55 + "Foo* src) {\n"
                "    Use(dst, src);\n}\n")
        (s, e, _), = fakematch.inlining_attributes(text)
        self.assertEqual(fakematch.without_attribute(text, s, e),
                         "static inline void Move(Foo* dst,\n                        Foo* src) {\n    Use(dst, src);\n}\n")

    def test_the_inline_hint(self):
        self.assertEqual(self.edits(hint=True)[3][7], "inline void Poke(Foo* f) { f->a = 0; }")
        found = fakematch.inlining_attributes(self.TEXT)
        self.assertEqual([fakematch.needs_hint(self.TEXT, s) for s, _, _ in found], [False, True, True, True])


class BarrierRemoval(unittest.TestCase):
    LINES = ["void fn_7100000100(Foo* f, u64 n) {", "    u32 a = f->a;", "    // keeps n live across the call",
             "    // (the original reloads it)", '    asm("" : "+r"(n));', "    Use(a);",
             '    asm volatile("" ::: "memory");  // reads f->b again', "    f->b = n;",
             '    if (a) asm("" : "+r"(a));', "}"]

    def test_a_bare_barrier_goes_alone(self):
        out = fakematch.without_barrier(self.LINES, 5, commented=False)
        self.assertEqual(len(out), len(self.LINES) - 1)
        self.assertIn("    // (the original reloads it)", out)

    def test_a_commented_barrier_takes_the_comment_block_above_it(self):
        out = fakematch.without_barrier(self.LINES, 5, commented=True)
        self.assertEqual(out[:3], self.LINES[:2] + ["    Use(a);"])

    def test_a_comment_on_the_barrier_s_line_goes_with_the_line_only(self):
        out = fakematch.without_barrier(self.LINES, 7, commented=True)
        self.assertEqual(out, self.LINES[:6] + self.LINES[7:])

    def test_a_barrier_beside_other_code_or_in_a_macro_is_not_touched(self):
        self.assertIsNone(fakematch.without_barrier(self.LINES, 9, commented=False))
        self.assertIsNone(fakematch.without_barrier(['    asm("" : "+r"(x)); \\'], 1, commented=False))
        self.assertIsNone(fakematch.without_barrier(self.LINES, 2, commented=False))     # not a barrier
        self.assertIsNone(fakematch.without_barrier(self.LINES, 40, commented=False))

    def test_inline_asm_with_an_instruction_is_not_a_barrier(self):
        self.assertIsNone(fakematch.without_barrier(['    asm("nop");'], 1, commented=False))


class Unset(unittest.TestCase):
    STDERR = (
        "C:\\repo\\src\\game\\a.cpp:14:31: warning: variable 'dead' is uninitialized when used here [-Wuninitialized]\n"
        "    return fn_71005fd134(dead, a, b);\n"
        "                         ^~~~\n"
        "C:\\repo\\src\\game\\a.cpp:13:15: note: initialize the variable 'dead' to silence this warning\n"
        "/repo/src/game/a.cpp:33:9: warning: variable 'result' is used uninitialized whenever 'if' condition is false "
        "[-Wsometimes-uninitialized]\n"
        "/repo/src/game/a.cpp:40:5: warning: unused variable 'k' [-Wunused-variable]\n")

    def test_only_reads_of_an_unset_variable_are_taken(self):
        self.assertEqual(fakematch.unset_warnings(self.STDERR),
                         [(14, "variable 'dead' is uninitialized when used here"),
                          (33, "variable 'result' is used uninitialized whenever 'if' condition is false")])

    def test_a_clean_compile_has_none(self):
        self.assertEqual(fakematch.unset_warnings(""), [])

    def test_the_declaration_note_goes_to_every_warning_of_its_variable(self):
        stderr = (
            "/r/a.cpp:38:40: warning: variable 'x' is used uninitialized whenever 'if' condition is false "
            "[-Wsometimes-uninitialized]\n"
            "/r/a.cpp:49:12: note: uninitialized use occurs here\n"
            "/r/a.cpp:35:9: warning: variable 'x' is used uninitialized whenever 'if' condition is false "
            "[-Wsometimes-uninitialized]\n"
            "/r/a.cpp:33:10: note: initialize the variable 'x' to silence this warning\n")
        self.assertEqual([d for _, _, d in fakematch.unset_diagnostics(stderr)], [33, 33])
        self.assertEqual([d for _, _, d in fakematch.unset_diagnostics(self.STDERR)], [13, None])

    def test_a_conditional_read_is_taken_with_its_declaration(self):
        """Review Q5: a loop's later pass reading what an earlier one set is only -Wconditional-uninitialized's."""
        self.assertIn("-Wconditional-uninitialized", fakematch.UNSET_FLAGS)
        stderr = (
            "/r/src/game/b.cpp:61:22: warning: variable 'first' may be uninitialized when used here "
            "[-Wconditional-uninitialized]\n"
            "/r/src/game/b.cpp:58:15: note: initialize the variable 'first' to silence this warning\n")
        self.assertEqual(fakematch.unset_diagnostics(stderr),
                         [(61, "variable 'first' may be uninitialized when used here", 58)])


class UnsetCompileFailure(unittest.TestCase):
    """A file that does not compile prints no warnings; it must not pass as having no unset reads."""

    def test_a_clean_compile_is_no_failure(self):
        self.assertIsNone(fakematch.compile_failure(0, "/r/a.cpp:3:1: warning: variable 'x' is uninitialized "
                                                       "when used here [-Wuninitialized]\n"))

    def test_the_first_error_is_the_reason(self):
        stderr = ("/r/a.cpp:1:10: fatal error: 'game/Missing.h' file not found\n"
                  "/r/a.cpp:9:3: error: use of undeclared identifier 'q'\n")
        self.assertEqual(fakematch.compile_failure(1, stderr), "'game/Missing.h' file not found")

    def test_a_failure_with_no_error_line_still_counts(self):
        self.assertEqual(fakematch.compile_failure(3, ""), "the compiler exited with status 3")

    def report(self, found, failures, strict):
        out, err = io.StringIO(), io.StringIO()
        with contextlib.redirect_stdout(out), contextlib.redirect_stderr(err):
            status = fakematch.report_unset(found, failures, 2, strict)
        return status, out.getvalue()

    def test_strict_fails_on_a_file_not_compiled(self):
        status, out = self.report([], [("src/game/a.cpp", "boom")], strict=True)
        self.assertEqual(status, 1)
        self.assertIn("UNSET-NOT-COMPILED src/game/a.cpp: boom", out)
        self.assertIn("1 files not compiled", out)

    def test_without_strict_it_is_reported_only(self):
        self.assertEqual(self.report([], [("src/game/a.cpp", "boom")], strict=False)[0], 0)

    def test_marked_reads_and_no_failures_pass(self):
        found = [("src/game/a.cpp", 9, "variable 'x' may be uninitialized when used here", True)]
        self.assertEqual(self.report(found, [], strict=True)[0], 0)
        self.assertEqual(self.report([(*found[0][:3], False)], [], strict=True)[0], 1)


class UnsetInOriginal(unittest.TestCase):
    LINES = [
        "bool f(T* self) {",                                                        # 1
        "    // Only written when the view exists: unset in the original as well.",  # 2
        "    s32 x;",                                                               # 3
        "    s32 y;",                                                               # 4
        "    u32* dead;",                                                           # 5 (the run goes on)
        "    if (self->a) {",                                                       # 6
        "        s32 z;",                                                           # 7
        "        s32 w;  // unset in the original on this path",                    # 8
        "        void* p;  // the callee ignores it",                               # 9
    ]

    def test_a_marked_comment_above_covers_the_declarations_below_it(self):
        self.assertTrue(fakematch.unset_in_original(self.LINES, 3))
        self.assertTrue(fakematch.unset_in_original(self.LINES, 4))

    def test_a_marked_comment_on_the_line(self):
        self.assertTrue(fakematch.unset_in_original(self.LINES, 8))

    def test_code_between_ends_the_run(self):
        self.assertFalse(fakematch.unset_in_original(self.LINES, 7))

    def test_any_other_comment_is_not_the_mark(self):
        self.assertFalse(fakematch.unset_in_original(self.LINES, 9))

    def test_no_declaration_line(self):
        self.assertFalse(fakematch.unset_in_original(self.LINES, None))
        self.assertFalse(fakematch.unset_in_original(self.LINES, 99))


class ChangedFiles(unittest.TestCase):
    """--base lists what the branch adds under src/, a file moved there from drafts/ included (PR #807)."""

    def git(self, *args: str) -> str:
        return subprocess.run(["git", "-c", "user.name=t", "-c", "user.email=t@t", "-c", "core.autocrlf=false",
                               *args], cwd=self.root, capture_output=True, text=True, check=True).stdout

    def setUp(self):
        self.tmp = tempfile.TemporaryDirectory()
        self.root = Path(self.tmp.name).resolve()
        self.git("init", "-q")
        (self.root / "drafts").mkdir()
        (self.root / "src" / "game").mkdir(parents=True)
        (self.root / "drafts" / "Moved.cpp").write_text("void f(u64 n) {\n    asm(\"\" : \"+r\"(n));\n}\n")
        (self.root / "src" / "game" / "Kept.cpp").write_text("void g() {}\n")
        self.git("add", "-A")
        self.git("commit", "-qm", "base")
        self.git("tag", "base")
        self.old, fakematch.ROOT = fakematch.ROOT, self.root

    def tearDown(self):
        fakematch.ROOT = self.old
        self.tmp.cleanup()

    def test_a_draft_moved_into_src_counts_as_added(self):
        self.git("mv", "drafts/Moved.cpp", "src/game/Moved.cpp")
        self.git("commit", "-qm", "promote")
        self.assertEqual(fakematch.changed_files("base"), [self.root / "src" / "game" / "Moved.cpp"])

    def test_a_file_moved_out_of_src_is_not_listed(self):
        self.git("mv", "src/game/Kept.cpp", "drafts/Kept.cpp")
        self.git("commit", "-qm", "demote")
        self.assertEqual(fakematch.changed_files("base"), [])


class Ratchet(unittest.TestCase):
    """--ratchet --base: the uncommented barriers and gotos written in the hand-written sources may not grow."""
    BARE = "void f(u64 n) {\n    asm(\"\" : \"+r\"(n));\n}\n"
    COMMENTED = "void f(u64 n) {\n    // keeps n in a register\n    asm(\"\" : \"+r\"(n));\n}\n"
    GOTO = "void g(int x) {\n    if (x)\n        goto out;\nout:\n    return;\n}\n"
    GOTO_COMMENTED = "void g(int x) {\n    // the original's shared exit\n    if (x)\n        goto out;\nout:\n    return;\n}\n"

    def test_written_forms(self):
        self.assertEqual(fakematch.written_forms(self.BARE + self.GOTO),
                         {"barrier": 1, "barrier-no-comment": 1, "goto": 1, "goto-no-comment": 1})
        self.assertEqual(fakematch.written_forms(self.COMMENTED + self.GOTO_COMMENTED), {"barrier": 1, "goto": 1})
        # in a comment or a string: not code
        self.assertEqual(fakematch.written_forms('// asm("" : "+r"(n));\nconst char* s = "goto out;";\n'), {})

    def test_written_forms_agree_with_scan_text(self):
        text = self.BARE + self.COMMENTED + self.GOTO + self.GOTO_COMMENTED
        scanned = [h.kind for h in fakematch.scan_text("x.cpp", text) if h.via is None]
        written = fakematch.written_forms(text)
        for kind in ("barrier", "barrier-no-comment", "goto", "goto-no-comment"):
            self.assertEqual(scanned.count(kind), written[kind], kind)

    def test_a_call_of_a_helper_carrying_a_barrier_is_not_counted(self):
        text = ("static inline u64 Pin(u64 n) {\n    asm(\"\" : \"+r\"(n));\n    return n;\n}\n"
                "u64 f(u64 n) { return Pin(n); }\n")
        self.assertTrue(any(h.via for h in fakematch.scan_text("x.cpp", text)))   # scan_text has a `via` hit
        self.assertEqual(fakematch.written_forms(text)["barrier-no-comment"], 1)  # the ratchet only the one written

    def test_scope(self):
        self.assertTrue(fakematch.in_ratchet("src/game/Foo.cpp"))
        self.assertTrue(fakematch.in_ratchet("include/game/Foo.h"))
        self.assertTrue(fakematch.in_ratchet("src/lua/lvm.c"))
        self.assertFalse(fakematch.in_ratchet("src/lifted/l_7100000000.cpp"))      # generated
        self.assertFalse(fakematch.in_ratchet("src/reflection/Foo.cpp"))
        self.assertFalse(fakematch.in_ratchet("include/reflected/Foo.h"))
        self.assertFalse(fakematch.in_ratchet("include/base/reflection/UnkClassGetters.h"))
        self.assertFalse(fakematch.in_ratchet("drafts/game/Foo.cpp"))
        self.assertFalse(fakematch.in_ratchet("tools/fakematch.py"))

    def report(self, total, files):
        with contextlib.redirect_stdout(io.StringIO()) as out:
            status = fakematch.report_ratchet("base", total, files)
        return status, out.getvalue()

    def test_a_new_uncommented_barrier_fails(self):
        total, files = fakematch.ratchet({"src/a.cpp": ""}, {"src/a.cpp": self.BARE})
        self.assertEqual(total["barrier-no-comment"], 1)
        status, out = self.report(total, files)
        self.assertEqual(status, 1)
        self.assertIn("FAIL", out)
        self.assertIn("src/a.cpp: barrier-no-comment 0 -> 1", out)

    def test_a_new_uncommented_goto_in_a_new_file_fails(self):
        total, files = fakematch.ratchet({}, {"src/b.cpp": self.GOTO})
        self.assertEqual(total["goto-no-comment"], 1)
        self.assertEqual(self.report(total, files)[0], 1)

    def test_commented_forms_pass(self):
        total, files = fakematch.ratchet({}, {"src/a.cpp": self.COMMENTED + self.GOTO_COMMENTED})
        self.assertEqual((total["barrier-no-comment"], total["goto-no-comment"], files), (0, 0, []))

    def test_commenting_or_removing_passes(self):
        total, files = fakematch.ratchet({"src/a.cpp": self.BARE, "src/b.cpp": self.GOTO},
                                         {"src/a.cpp": self.COMMENTED})
        self.assertEqual((total["barrier-no-comment"], total["goto-no-comment"]), (-1, -1))
        status, out = self.report(total, files)
        self.assertEqual(status, 0)
        self.assertIn("PASS", out)

    def test_a_move_between_files_passes_and_is_listed(self):
        total, files = fakematch.ratchet({"src/a.cpp": self.BARE, "src/b.cpp": ""},
                                         {"src/a.cpp": "", "src/b.cpp": self.BARE})
        self.assertEqual(total["barrier-no-comment"], 0)
        self.assertEqual([p for p, _, _ in files], ["src/a.cpp", "src/b.cpp"])
        status, out = self.report(total, files)
        self.assertEqual(status, 0)
        self.assertIn("src/a.cpp: barrier-no-comment 1 -> 0", out)   # the move is shown: one down, one up
        self.assertIn("src/b.cpp: barrier-no-comment 0 -> 1", out)

    def test_unchanged_files_are_not_read(self):
        same = {"src/a.cpp": self.BARE}
        total, files = fakematch.ratchet(same, dict(same))
        self.assertEqual((sum(total.values()), files), (0, []))


class RatchetFiles(ChangedFiles):
    """ratchet_files: the hand-written sources at a ref and in the working tree."""

    def test_a_ref_and_the_working_tree(self):
        (self.root / "src" / "game" / "Kept.cpp").write_text("void g() {\n    asm(\"\" ::: \"memory\");\n}\n")
        (self.root / "src" / "lifted").mkdir()
        (self.root / "src" / "lifted" / "l.cpp").write_text("void h() {\n    goto x;\nx:;\n}\n")
        self.git("add", "-A")
        before, after = fakematch.ratchet_files("base"), fakematch.ratchet_files(None)
        self.assertEqual(sorted(before), ["src/game/Kept.cpp"])       # drafts/ is not in it
        self.assertEqual(sorted(after), ["src/game/Kept.cpp"])        # nor a generated directory
        total, files = fakematch.ratchet(before, after)
        self.assertEqual(total["barrier-no-comment"], 1)
        self.assertEqual([p for p, _, _ in files], ["src/game/Kept.cpp"])


class Duplicates(unittest.TestCase):
    """--duplicates: repeated runs of statements, ranked; advisory."""
    BLOCK = ("    a->x = b->x + 1;\n    a->y = b->y + 2;\n    a->z = b->z + 3;\n    Update(a, b->w);\n"
             "    a->count = a->count + b->count;\n    Flush(a);\n")
    RENAMED = ("    p->x = q->x + 1;\n    p->y = q->y + 2;\n    p->z = q->z + 3;\n    Update(p, q->w);\n"
               "    p->count = p->count + q->count;\n    Flush(p);\n")

    def find(self, texts, **kw):
        kw.setdefault("min_tokens", 20)
        return [(g.scope, [(c.path, c.function, c.first, c.last) for c in g.copies], g.statements, g.renamed)
                for g in fakematch.duplicates(texts, **kw)]

    def test_two_functions_of_one_file(self):
        src = f"void f(A* a, B* b) {{\n{self.BLOCK}}}\n\nvoid g(A* a, B* b) {{\n    Start();\n{self.BLOCK}}}\n"
        self.assertEqual(self.find({"src/game/X.cpp": src}),
                         [("file", [("src/game/X.cpp", "f", 2, 7), ("src/game/X.cpp", "g", 12, 17)], 6, False)])

    def test_within_one_function(self):
        src = f"void f(A* a, B* b) {{\n{self.BLOCK}    Next(a);\n{self.BLOCK}}}\n"
        self.assertEqual(self.find({"src/game/X.cpp": src}),
                         [("function", [("src/game/X.cpp", "f", 2, 7), ("src/game/X.cpp", "f", 9, 14)], 6, False)])

    def test_comments_and_layout_are_ignored(self):
        other = self.BLOCK.replace("Update(a, b->w);", "Update(a,\n           b->w);  // the width")
        src = f"void f(A* a, B* b) {{\n{self.BLOCK}}}\nvoid g(A* a, B* b) {{\n    /* again */\n{other}}}\n"
        self.assertEqual(len(self.find({"src/game/X.cpp": src})), 1)

    def test_a_renamed_copy_needs_normalize(self):
        src = f"void f(A* a, B* b) {{\n{self.BLOCK}}}\nvoid g(A* p, B* q) {{\n{self.RENAMED}}}\n"
        self.assertEqual(self.find({"src/game/X.cpp": src}), [])
        found = self.find({"src/game/X.cpp": src}, normalize=True)
        self.assertEqual([(s, n, r) for s, _, n, r in found], [("file", 6, True)])

    def test_an_inconsistent_renaming_is_not_a_copy(self):
        swapped = self.RENAMED.replace("Flush(p);", "Flush(q);")   # p and q no longer one-to-one with a and b
        src = f"void f(A* a, B* b) {{\n{self.BLOCK}}}\nvoid g(A* p, B* q) {{\n{swapped}}}\n"
        self.assertEqual(self.find({"src/game/X.cpp": src}, normalize=True, min_statements=6), [])

    def test_too_short_is_not_reported(self):
        src = f"void f(A* a, B* b) {{\n{self.BLOCK}}}\nvoid g(A* a, B* b) {{\n{self.BLOCK}}}\n"
        self.assertEqual(self.find({"src/game/X.cpp": src}, min_statements=7), [])
        self.assertEqual(self.find({"src/game/X.cpp": src}, min_tokens=500), [])

    def test_across_files_of_one_directory_only(self):
        f = f"void f(A* a, B* b) {{\n{self.BLOCK}}}\n"
        g = f"void g(A* a, B* b) {{\n{self.BLOCK}}}\n"
        self.assertEqual([s for s, *_ in self.find({"src/game/X.cpp": f, "src/game/sub/Y.cpp": g})], ["unit"])
        self.assertEqual(self.find({"src/game/X.cpp": f, "src/engine/Y.cpp": g}), [])

    def test_a_part_of_a_reported_block_is_not_reported_again(self):
        src = (f"void f(A* a, B* b) {{\n{self.BLOCK}{self.BLOCK.replace('1', '4')}}}\n"
               f"void g(A* a, B* b) {{\n{self.BLOCK}{self.BLOCK.replace('1', '4')}}}\n")
        self.assertEqual([n for _, _, n, _ in self.find({"src/game/X.cpp": src})], [12])

    def test_ranked_by_copies_and_size(self):
        small = "    x = 1;\n    y = 2;\n    z = 3;\n    w = 4;\n    v = 5;\n    u = 6;\n"
        src = (f"void f(A* a, B* b) {{\n{self.BLOCK}}}\nvoid g(A* a, B* b) {{\n{self.BLOCK}}}\n"
               f"void h() {{\n{small}}}\nvoid i() {{\n{small}}}\nvoid j() {{\n{small}}}\n")
        groups = fakematch.duplicates({"src/game/X.cpp": src}, min_tokens=20)
        self.assertEqual([(len(g.copies), g.tokens, g.score) for g in groups], [(2, 56, 56), (3, 24, 48)])

    def test_report_is_advisory(self):
        src = f"void f(A* a, B* b) {{\n{self.BLOCK}}}\nvoid g(A* a, B* b) {{\n{self.BLOCK}}}\n"
        out = io.StringIO()
        with contextlib.redirect_stdout(out):
            status = fakematch.report_duplicates(fakematch.duplicates({"src/game/X.cpp": src}, min_tokens=20),
                                                 1, None, 6, 20, False)
        self.assertEqual(status, 0)
        self.assertIn("src/game/X.cpp:2-7  f", out.getvalue())


if __name__ == "__main__":
    unittest.main()
