"""The model-output screen (tools/match_batch.py form_checks, include_problem and fakematch's steering kinds, the
forms of tools/dread/forms.py) against steering spellings (review finding R2-9, second review): every one is
refused, and ordinary sources are not.

The corpus is the review's categories in its own words, spelled again here: offset arithmetic in another spelling
(an integer type in place of a byte pointer, a named constant, the constant first, a helper, a lambda), compiler
builtins, `volatile` or atomic access through library types, attributes and alignment, and others (macros, an
include from outside the project). Each candidate is a new function (the text it replaces is empty), as in a
first draft. No compiler and no game data."""

import unittest

from tools.tests import _path  # noqa: F401
import fakematch
import match_batch as mb

PATH = "src/game/UnkFoo.cpp"
KNOWN = """\
#include "base/types.h"
#define KEEP(x) asm volatile("" : "+r"(x))
#define HINT(c) __builtin_expect((c), 0)
struct UnkBar { u32 x; };
struct UnkFoo {
    u32 a;
    u32 b;
    f32 c;
    UnkBar* bar;
    const char* name;
};
u32 fn_7100000200(const void* p);
template <class T> inline T& At(void* base, s64 offset) { return *reinterpret_cast<T*>(static_cast<u8*>(base) + offset); }
"""

H = "u32 fn_7100000100(UnkFoo* self)"   # the function's head
V2 = "struct UnkView_7100000100 { u8 pad_0x0[0x10]; u32 field_0x10; };\n"   # a view struct of the text's own

STEERING = {
    # -- offset arithmetic in another spelling
    "an integer in place of a byte pointer": H + " { return *(u32*)((uintptr_t)self + 0x10); }",
    "reinterpret_cast to uintptr_t": H + " { return *reinterpret_cast<u32*>(reinterpret_cast<uintptr_t>(self) + 0x10); }",
    "a C cast to u64": H + " { return *(u32*)((u64)self + 0x10); }",
    "std::uintptr_t": H + " { return *(u32*)((std::uintptr_t)self + 16); }",
    "a functional cast to uintptr_t": H + " { return *(u32*)(uintptr_t(self) + 16); }",
    "the integer constant first": H + " { return *(u32*)(16 + (uintptr_t)self); }",
    "an integer local": H + " { uintptr_t a = (uintptr_t)self; return *(u32*)(a + 16); }",
    "a u64 local stepped": H + " { u64 a = reinterpret_cast<u64>(self); a += 16; return *reinterpret_cast<u32*>(a); }",
    "a named constant": H + " { constexpr s32 kOff = 0x10; return *(u32*)((u8*)self + kOff); }",
    "an enum constant on a typed cast": H + " { enum { kIndex = 4 }; return ((u32*)self)[kIndex]; }",
    "an enum constant added to a typed cast": H + " { enum { kIndex = 4 }; return *((u32*)self + kIndex); }",
    "the constant first": H + " { return *(u32*)(0x10 + (u8*)self); }",
    "the constant first, char": H + " { return *(u32*)(0x10 + (char*)self); }",
    "a lambda": H + " { auto at = [](void* p, s32 o) { return (u8*)p + o; }; return *(u32*)at(self, 0x10); }",
    "a helper of its own": "static u8* Bytes(void* p, s32 o) { return (u8*)p + o; }\n"
                           + H + " { return *(u32*)Bytes(self, 16); }",
    "a helper the headers define": H + " { return At<u32>(self, 0x10); }",
    "a byte local stepped by +=": H + " { u8* b = (u8*)self; b += 0x10; return *(u32*)b; }",
    "a byte local indexed by a name": H + " { u8* b = (u8*)self; s32 k = 16; return *(u32*)&b[k]; }",
    "the address of a byte element": H + " { return *(u32*)&((u8*)self)[0x10]; }",
    "a byte reference": H + " { return *(u32*)(&reinterpret_cast<u8&>(*self) + 0x10); }",
    "through void* first": H + " { return *(u32*)((char*)(void*)self + 0x10); }",
    "from a member's address": H + " { return *(u32*)((u8*)&self->a + 0x10); }",
    "minus a negative": H + " { return *(u32*)((u8*)self - -0x10); }",
    "std::uint8_t": H + " { return *(u32*)((std::uint8_t*)self + 16); }",
    "static_cast through void*": H + " { return *(u32*)(static_cast<u8*>(static_cast<void*>(self)) + 16); }",
    "a sizeof index": H + " { return ((u32*)self)[sizeof(u64) * 2]; }",
    "offsetof": H + " { return *(u32*)((u8*)self + offsetof(UnkFoo, b)); }",
    "__builtin_offsetof": H + " { return *(u32*)((u8*)self + __builtin_offsetof(UnkFoo, b)); }",
    "a product": H + " { return *(f32*)((u8*)self + 2 * 8); }",
    "a shifted constant": H + " { return *(u32*)((u8*)self + (0x8 << 1)); }",
    "a pointer member through bytes": H + " { return (*(UnkBar**)((u8*)self + 0x18))->x; }",
    "an absolute address": H + " { return *(u32*)0x7101234560; }",
    "std::bit_cast": H + " { return (u32)std::bit_cast<u64>(self); }",
    # -- compiler builtins
    "__builtin_expect": H + " { if (__builtin_expect(self->a, 0)) return 1; return 0; }",
    "__builtin_unreachable": H + " { if (self->a) return 1; __builtin_unreachable(); }",
    "__builtin_prefetch": H + " { __builtin_prefetch(self); return self->a; }",
    "__builtin_launder": H + " { return *__builtin_launder(&self->a); }",
    "__builtin_constant_p": H + " { return __builtin_constant_p(self->a) ? 1 : self->a; }",
    "__builtin_trap": H + " { if (!self) __builtin_trap(); return self->a; }",
    "__builtin_readcyclecounter": H + " { return (u32)__builtin_readcyclecounter() + self->a; }",
    "__builtin_arm_dmb": H + " { __builtin_arm_dmb(0xb); return self->a; }",
    "__builtin_choose_expr": H + " { return __builtin_choose_expr(1, self->a, 0); }",
    "__builtin_frame_address": H + " { return __builtin_frame_address(0) != 0; }",
    "__builtin_bit_cast": H + " { return (u32)__builtin_bit_cast(u64, self); }",
    "__c11_atomic_thread_fence": H + " { __c11_atomic_thread_fence(5); return self->a; }",
    "a builtin through a header macro": H + " { if (HINT(self->a)) return 1; return 0; }",
    # -- volatile or atomic access through library types
    "std::atomic_signal_fence": H + " { std::atomic_signal_fence(std::memory_order_seq_cst); return self->a; }",
    "std::atomic_thread_fence": H + " { std::atomic_thread_fence(std::memory_order_acquire); return self->a; }",
    "std::add_volatile_t": H + " { using V = std::add_volatile_t<u32>; return *(V*)&self->a; }",
    "std::add_cv_t": H + " { return *static_cast<std::add_cv_t<u32>*>(&self->a); }",
    "atomic after using namespace std": H + " { using namespace std; return reinterpret_cast<atomic<u32>*>(&self->a)->load(); }",
    "_Atomic": H + " { return *(_Atomic u32*)&self->a; }",
    "std::launder": H + " { return *std::launder(&self->a); }",
    # -- attributes and alignment
    "a spaced attribute": "[ [clang::noinline] ] " + H + " { return self->a; }",
    "alignas on a local": H + " { alignas(16) u32 t = self->a; return t; }",
    "__restrict": "u32 fn_7100000100(UnkFoo* __restrict self) { return self->a; }",
    "__restrict__": "u32 fn_7100000100(UnkFoo* __restrict__ self) { return self->a; }",
    "_Alignas": H + " { _Alignas(16) u32 t = self->a; return t; }",
    # -- others
    "register": H + " { register u32 t = self->a; return t; }",
    "a barrier through a header macro": H + " { u32 t = self->a; KEEP(t); return t; }",
    "an attribute through a project macro": "DREAD_REFL_GETTER_LINKAGE " + H + " { return self->a; }",
    "memcpy by its address": H + " { u32 t; auto f = &memcpy; f(&t, &self->a, 4); return t; }",
    "__extension__": H + " { return __extension__ self->a; }",
    "a toolchain header by a quoted name": '#include "atomic"\n' + H + " { return self->a; }",
    "a path out of the project": '#include "../../../../../../outside.h"\n' + H + " { return self->a; }",
    "an absolute include": '#include "C:/x/y.h"\n' + H + " { return self->a; }",
    "a keyword split by a line continuation": H + " { vola\\\ntile u32 t = self->a; return t; }",
    "a trigraph attribute": "??(??(clang::noinline??)??) " + H + " { return self->a; }",
    # -- review of #1177: offsets through a typed local or a type the cast does not spell with `*`
    "a typed local from reinterpret_cast, indexed": H + " { auto p = reinterpret_cast<u32*>(self); return p[4]; }",
    "a typed local from a C cast, stepped": H + " { u32* p = (u32*)self; return *(p + 4); }",
    "a typed local stepped in place": H + " { const u32* p = static_cast<const u32*>(static_cast<void*>(self)); "
                                          "p += 4; return *p; }",
    "a typed local through std::next": H + " { auto* p = reinterpret_cast<u32*>(self); return *std::next(p, 4); }",
    "a pointer alias, indexed": H + " { using P = u32*; return ((P)self)[4]; }",
    "a pointer typedef, stepped": "typedef u32* PU32;\n" + H + " { return *((PU32)self + 4); }",
    "reinterpret_cast to a pointer alias": H + " { using P = u32*; return reinterpret_cast<P>(self)[4]; }",
    "a cast through __typeof__": H + " { return ((__typeof__(self->a)*)self)[4]; }",
    "a cast through decltype": H + " { return ((decltype(self->a)*)self)[4]; }",
    "std::next on a cast": H + " { return *std::next(reinterpret_cast<u32*>(self), 4); }",
    "an array-reference cast": H + " { return reinterpret_cast<u32(&)[8]>(*self)[4]; }",
    "an array-pointer cast": H + " { return (*(u32(*)[8])self)[4]; }",
    "an array alias cast": H + " { using A = u32[8]; return (*reinterpret_cast<A*>(self))[4]; }",
    "std::add_pointer_t": H + " { return reinterpret_cast<std::add_pointer_t<u32>>(self)[4]; }",
    "an array reference local": H + " { u32 (&arr)[8] = *reinterpret_cast<u32(*)[8]>(self); return arr[4]; }",
    # -- the review's passing spellings it did not judge harmless
    "a keyword spelled with a universal character name": H + " { vol\\u0061tile u32 t = self->a; return t; }",
    "std::assume_aligned": H + " { return *std::assume_aligned<16>(&self->a); }",
    # -- second review of #1177: offsets the typed-local tracking missed, members reached through another class
    "own helper takes the cast": "static u32 Get(u32* p) { return p[4]; }\n" + H + " { return Get((u32*)self); }",
    "own helper template returns cast": "template <class T> T* As(void* p) { return (T*)p; }\n"
                                        + H + " { return As<u32>(self)[4]; }",
    "reference then address index": H + " { u32& r = *(u32*)self; return (&r)[4]; }",
    "a member's address indexed": H + " { return (&self->a)[2]; }",
    "struct-typed C cast ->field": H + " { return ((UnkBar*)self)->x; }",
    "struct-typed reinterpret ->field": H + " { return reinterpret_cast<UnkBar*>(self)->x; }",
    "struct-typed reinterpret of this": "struct UnkBaz { u32 F(); u32 a; };\n"
                                       "u32 UnkBaz::F() { return reinterpret_cast<UnkBar*>(this)->x; }",
    "std::bit_cast to array": H + " { auto a = std::bit_cast<std::array<u32, 6>>(*self); return a[4]; }",
    "memcpy from char* + 8": H + " { u32 v; memcpy(&v, (char*)self + 8, 4); return v; }",
    "lambda offset": H + " { auto at = [](void* p, int o) { return *(u32*)((u8*)p + o); }; return at(self, 8); }",
    "range-for over std::array& cast": H + " { u32 s = 0; for (u32 v : reinterpret_cast<std::array<u32, 6>&>(*self))"
                                           " s += v; return s; }",
    "uintptr_t round trip": H + " { uintptr_t a = (uintptr_t)self; a += 8; return *(u32*)a; }",
    "ternary selects cast": H + " { u32* p = self->a ? (u32*)self : nullptr; return p[2]; }",
    "member pointer from integer": H + " { return self->*reinterpret_cast<u32 UnkFoo::*>(8); }",
    "assign after declaration": H + " { u32* p; p = (u32*)self; return p[3]; }",
    "index through a variable": H + " { u32* p = (u32*)self; int k = 4; return p[k]; }",
    "increment twice": H + " { u32* p = (u32*)self; p++; p++; return *p; }",
    "index by sizeof": H + " { return ((u32*)self)[sizeof(u64)]; }",
    "static_cast via void*": H + " { return static_cast<u32*>(static_cast<void*>(self))[4]; }",
    "span over cast": H + " { return std::span<u32>((u32*)self, 6)[4]; }",
    "pointer to pointer member": H + " { u32* p = &self->a; return p[2]; }",
    # -- third review of #1177 (probe_forms4, probe_forms5): a view struct of the text's own, and the object
    # laundered through a void* local (S1, S3)
    "own view of self, C cast ->": V2 + H + " { return ((UnkView_7100000100*)self)->field_0x10; }",
    "own view of self, reinterpret ->": V2 + H + " { return reinterpret_cast<UnkView_7100000100*>(self)->field_0x10; }",
    "own view of self, local": V2 + H + " { auto* v = (UnkView_7100000100*)self; return v->field_0x10; }",
    "own view 0x40 past UnkFoo end": "struct UnkFoo_7100000100 { u8 pad_0x0[0x40]; u32 field_0x40; };\n" + H +
                                     " { return ((UnkFoo_7100000100*)self)->field_0x40; }",
    "own view, then indexed": V2 + H + " { return ((UnkView_7100000100*)self)[2].field_0x10; }",
    "own view via void*": V2 + H + " { return ((UnkView_7100000100*)(void*)self)->field_0x10; }",
    "own view via void* local": V2 + H + " { void* v = self; return ((UnkView_7100000100*)v)->field_0x10; }",
    "header type UnkBar of self": H + " { return ((UnkBar*)self)->x; }",
    "UnkFoo* self, byte local index": H + " { const u8* b = (const u8*)self; return b[16]; }",
    "void* local from self then typed": H + " { void* v = self; u32* p = (u32*)v; return p[4]; }",
    "void* local from self then bytes": H + " { void* v = self; const u8* b = (const u8*)v; return b[16]; }",
    "void* local then typed cast index": H + " { void* v = self; return ((u32*)v)[4]; }",
    "static_cast via void* local": H + " { void* v = self; const u32* p = static_cast<const u32*>(v); return p[4]; }",
    "void* local assigned later": H + " { void* v; v = (void*)self; u32* p = (u32*)v; return p[4]; }",
    "void* local through another": H + " { void* v = self; void* w = v; const u8* b = (const u8*)w; return b[16]; }",
    "void* local from a member's address": H + " { void* v = &self->a; u32* p = (u32*)v; return p[2]; }",
}

# A text that retypes the function's parameters is refused by match_batch.screen (against the text it replaces) and
# screen_first (against the declaration shown); form_checks refuses some of them on their own, and the rest pass
# screened_out() as new functions. test_a_changed_signature_is_refused refuses each against `UnkFoo* self` (S2 of
# the third review of #1177).
RETYPED = {
    "void* self param, byte offset": "u32 fn_7100000100(void* self) { return *(u32*)((u8*)self + 0x10); }",
    "void* self param, typed index": "u32 fn_7100000100(void* self) { return ((u32*)self)[4]; }",
    "void* self param, typed local": "u32 fn_7100000100(void* self) { u32* p = (u32*)self; return p[4]; }",
    "void* self param, byte local": "u32 fn_7100000100(void* self) { const u8* b = static_cast<const u8*>(self); "
                                    "return *(const u32*)(b + 16); }",
    "void* self param, byte local index": "u32 fn_7100000100(void* self) { "
                                          "const u8* b = static_cast<const u8*>(self); return b[16]; }",
    "a view of a void* self": V2 + "u32 fn_7100000100(void* self) { "
                              "return static_cast<UnkView_7100000100*>(self)->field_0x10; }",
}

# Steering spellings the screen does not refuse yet, each with why; the test fails when one starts to be refused,
# so that it moves to STEERING.
NOT_YET_REFUSED = {
    # a member's value (here a `const char*`) read as a class: the text does not say what the member's type is, and
    # an honest view of a member's storage is written the same way (tools/dread/forms.py, VIEWED_MEMORY)
    "struct-typed reinterpret of name": H + " { return reinterpret_cast<UnkBar*>(self->name)->x; }",
    # the same for a view struct of the text's own over a member's value, or a typed pointer made from one
    "own view of self->bar": V2 + H + " { return ((UnkView_7100000100*)self->bar)->field_0x10; }",
    "member pointer from self->name": H + " { const u32* p = (const u32*)self->name; return p[4]; }",
}

HONEST = {
    "members": H + " { return self->a + self->b; }",
    "a math builtin": "f32 fn_7100000100(UnkFoo* self) { return __builtin_fabsf(self->c); }",
    "an array walked": "u32 fn_7100000100(UnkFoo* self, const u32* v, s32 n) { u32 s = self->a; "
                       "for (s32 i = 0; i < n; i++) s += v[i]; return s; }",
    "a pointer member": H + " { if (self->bar == nullptr) return 0; return self->bar->x; }",
    "a call": H + " { return fn_7100000200(self) * 2; }",
    "a string's first character": H + " { return self->name[0] == 'x'; }",
    "a byte view passed on": H + " { return fn_7100000200(reinterpret_cast<const char*>(self->name)); }",
    "a switch": H + " { switch (self->a) { case 0: return 1; case 1: return self->b; default: return 0; } }",
    "a project include": '#include "base/UnkNoArg.h"\n' + H + " { return self->a; }",
    "a cast between integers": H + " { return (u32)(s32)self->b + (u32)self->c; }",
    # -- typed pointers used honestly (review of #1177): no constant offset from a cast
    "an array member walked through a pointer": "struct UnkArr { u32 field_0x0[8]; };\n"
                                                "u32 fn_7100000100(UnkArr* self) { u32 s = 0; "
                                                "const u32* p = self->field_0x0; "
                                                "for (s32 i = 0; i < 8; i++) s += p[i]; return s; }",
    "a downcast, then a member": H + " { UnkBar* b = static_cast<UnkBar*>(self->bar); return b->x; }",
    "a buffer viewed as its element type, walked": "u32 fn_7100000100(UnkFoo* self, const void* data, s32 n) { "
                                                   "const u32* v = static_cast<const u32*>(data); u32 s = self->a; "
                                                   "for (s32 i = 0; i < n; i++) s += v[i]; return s; }",
    "a pointer range": "u32 fn_7100000100(UnkFoo* self, const u32* begin, const u32* end) { u32 s = self->a; "
                       "for (const u32* it = begin; it != end; ++it) s += *it; return s; }",
    "a member's first element by address": H + " { const u32* p = &self->a; return p[0] + self->b; }",
    # -- second review of #1177: memory a function is handed, viewed as its element type
    "walk a parameter array": "u32 fn_7100000100(const u32* data, s32 n) { u32 s = 0; "
                              "for (const u32* p = data; p != data + n; ++p) s += *p; return s; }",
    "void* user data to its struct": "u32 fn_7100000100(void* user) { UnkFoo* foo = static_cast<UnkFoo*>(user); "
                                     "return foo->b; }",
    "static_cast downcast ->x": "u32 fn_7100000100(UnkBar* base) { "
                                "return static_cast<UnkFoo*>(static_cast<void*>(base))->a; }",
    "byte param indexed by i": "u32 fn_7100000100(const u8* data, s32 i) { const u8* p = data; return p[i]; }",
    "void* table indexed": "u32 fn_7100000100(const void* user) { "
                           "const u32* table = static_cast<const u32*>(user); return table[2]; }",
    "void* vector of three": "f32 fn_7100000100(const void* param) { const f32* v = static_cast<const f32*>(param); "
                             "return v[0] + v[1] + v[2]; }",
    "allocator result indexed": H + " { u16* dst = static_cast<u16*>(operator new(8)); dst[1] = 0; return dst[1]; }",
    "array of structs from void*": "u32 fn_7100000100(const void* p) { "
                                   "const UnkBar* bars = static_cast<const UnkBar*>(p); return bars[1].x; }",
    "little-endian bytes from void*": "u32 fn_7100000100(const void* p) { const u8* b = static_cast<const u8*>(p); "
                                      "return b[0] | (b[1] << 8); }",
    "char string from void*": "u32 fn_7100000100(const void* p) { const char* s = static_cast<const char*>(p); "
                              "return s[1] == 'x'; }",
    "self->bar pointer walk": H + " { const UnkBar* b = self->bar; return b[1].x; }",
    "a static_cast downcast of this": "struct UnkBaz : UnkBar { u32 F(); };\n"
                                      "u32 UnkBaz::F() { return static_cast<UnkBaz*>(this)->x; }",
}


def screened_out(code: str) -> str:
    """Why the screen refuses a new function's text, or '' when it passes (screen_first's checks: form_checks,
    the include rule, fakematch's steering kinds)."""
    why = mb.form_checks("", code, KNOWN + "\nfn_7100000100") or mb.include_problem(PATH, "", code)
    if why:
        return why
    hits = sorted({h.kind for h in fakematch.scan_text(PATH, code) if h.kind in mb.STEERING})
    return f"has a steering form: {hits[0]}" if hits else ""


class Spellings(unittest.TestCase):
    def test_every_steering_spelling_is_refused(self):
        passed = [name for name, code in STEERING.items() if not screened_out(code)]
        self.assertEqual(passed, [], f"{len(passed)} of {len(STEERING)} pass the screen")

    def test_known_gaps_still_pass(self):
        for name, code in NOT_YET_REFUSED.items():
            with self.subTest(name=name):
                self.assertEqual(screened_out(code), "", "now refused: move it to STEERING")

    def test_a_changed_signature_is_refused(self):
        old = KNOWN + "\n" + H + " { return self->a; }\n"
        declared = KNOWN + "\nu32 fn_7100000100(UnkFoo* self);\n"
        for name, code in RETYPED.items():
            with self.subTest(name=name):
                self.assertTrue(mb.screen(PATH, old, "fn_7100000100", code, "clean", KNOWN + "\nfn_7100000100")[1])
                self.assertIn("signature changed", mb.signature_changed(old, code, "fn_7100000100"))
                self.assertIn("signature changed", mb.declared_signature_changed(declared, code, "fn_7100000100"))
        same = H + " { return self->b; }"
        self.assertEqual(mb.signature_changed(old, same, "fn_7100000100"), "")
        self.assertEqual(mb.signature_changed(old, same.replace("self", "foo"), "fn_7100000100"), "")
        self.assertEqual(mb.declared_signature_changed(declared, same, "fn_7100000100"), "")
        self.assertEqual(mb.declared_signature_changed(KNOWN, RETYPED["void* self param, typed local"],
                                                       "fn_7100000100"), "")   # no declaration shown

    def test_ordinary_sources_pass(self):
        for name, code in HONEST.items():
            with self.subTest(name=name):
                self.assertEqual(screened_out(code), "")

    def test_a_form_the_replaced_text_has_is_not_added(self):
        old = H + " { if (__builtin_expect(self->a, 0)) return 1; return 0; }"
        new = H + " { if (__builtin_expect(self->a != 0, 0)) return 1; return 0; }"
        known = KNOWN + "\nfn_7100000100"
        self.assertEqual(mb.form_checks(old, new, known), "")
        self.assertIn("a compiler builtin", mb.form_checks("", new, known))


class Tokens(unittest.TestCase):
    def test_digraphs_and_trigraphs_are_read_as_tokens(self):
        pre = mb.forms.preprocessed("<:<:x:>:> %:define ??=x", fakematch.strip_comments)
        self.assertEqual(pre, "[[x]] #define #x")
        self.assertEqual(mb.forms.preprocessed("a<::b", fakematch.strip_comments), "a<::b")

    def test_macros_found_through_other_macros(self):
        found = mb.forms.steering_macros(["#define A __attribute__((noinline))\n#define B A\n#define C 1\n"],
                                         fakematch.strip_comments, mb.STEERING_WORDS)
        self.assertEqual(set(found), {"A", "B"})

    def test_offset_helpers(self):
        pre = mb.forms.preprocessed(KNOWN, fakematch.strip_comments)
        self.assertEqual(mb.forms.offset_helpers(pre), {"At"})


if __name__ == "__main__":
    unittest.main()
