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
    # -- fourth review of #1177 (helper.py, steer30.py): a helper or a lambda handed the object, and others
    "helper const void* byte local": "static u32 Get(const void* p) { const u8* b = static_cast<const u8*>(p); "
                                     "return b[16]; }\n" + H + " { return Get(self); }",
    "helper void* byte local, C cast": "static u32 Get(void* p) { u8* b = (u8*)p; return b[16]; }\n" + H +
                                       " { return Get(self); }",
    "helper void* byte local + deref": "static u32 Get(void* p) { u8* b = (u8*)p; return *(u32*)(b + 16); }\n" + H +
                                       " { return Get(self); }",
    "helper const void* typed local": "static u32 Get(const void* p) { const u32* q = static_cast<const u32*>(p); "
                                      "return q[4]; }\n" + H + " { return Get(self); }",
    "lambda const void* byte local": H + " { auto g = [](const void* p) { const u8* b = static_cast<const u8*>(p); "
                                         "return b[16]; }; return g(self); }",
    "helper after, declared before": "static u32 Get(const void* p);\n" + H + " { return Get(self); }\n"
                                     "static u32 Get(const void* p) { const u8* b = static_cast<const u8*>(p); "
                                     "return b[16]; }",
    "struct member holds void*": H + " { struct { void* p; } h; h.p = self; return ((u32*)h.p)[4]; }",
    "struct member then bytes": H + " { struct { void* p; } h{self}; return *(u32*)((u8*)h.p + 16); }",
    "array of void*": H + " { void* a[1] = { self }; return ((u32*)a[0])[4]; }",
    "array of void* then static_cast": H + " { void* a[2]; a[0] = self; const u32* p = static_cast<const u32*>(a[0]); "
                                           "return p[4]; }",
    "reference then (u32*)&r": H + " { UnkFoo& r = *self; return ((u32*)&r)[4]; }",
    "reference then u32* local": H + " { UnkFoo& r = *self; u32* p = (u32*)&r; return p[4]; }",
    "auto void* local": H + " { auto v = (void*)self; return ((u32*)v)[4]; }",
    "auto* static_cast void": H + " { auto* v = static_cast<void*>(self); u32* p = static_cast<u32*>(v); return p[4]; }",
    "lambda capture of self": H + " { auto f = [self]() { return ((u32*)(void*)self)[4]; }; return f(); }",
    "lambda capture by ref, void* local": H + " { void* v = self; auto f = [&]() { return ((u32*)v)[4]; }; return f(); }",
    "lambda param void*": H + " { auto f = [](void* p) { return ((u32*)p)[4]; }; return f(self); }",
    "helper void* indexing": "static u32 Get(void* p) { return ((u32*)p)[4]; }\n" + H + " { return Get(self); }",
    "helper void* typed local": "static u32 Get(void* p) { const u32* q = static_cast<const u32*>(p); return q[4]; }\n"
                                + H + " { return Get(self); }",
    "memcpy via void* local + 0x10": H + " { u32 v; void* s = self; memcpy(&v, (u8*)s + 0x10, 4); return v; }",
    "__builtin_memcpy from (u8*)self+16": H + " { u32 v; __builtin_memcpy(&v, (const u8*)self + 16, 4); return v; }",
    "std::launder on cast": H + " { return std::launder(reinterpret_cast<u32*>(self))[4]; }",
    "bit_cast to uintptr then +": H + " { return *(u32*)(std::bit_cast<uintptr_t>(self) + 0x10); }",
    "intptr_t local stepped": H + " { intptr_t a = reinterpret_cast<intptr_t>(self) + 0x10; "
                                  "return *reinterpret_cast<u32*>(a); }",
    "functional cast via typedef": "typedef u32* u32p;\n" + H + " { return u32p(self)[4]; }",
    "functional cast via using then local": H + " { using u32p = u32*; u32p p = u32p((void*)self); return p[4]; }",
    "macro in candidate": "#define AT(p, o) (*(u32*)((u8*)(p) + (o)))\n" + H + " { return AT(self, 0x10); }",
    "macro in candidate, word": "#define VIEW(p) ((u32*)(p))\n" + H + " { return VIEW(self)[4]; }",
    "union in candidate": "union UnkPun_7100000100 { UnkFoo* f; u32* w; };\n" + H +
                          " { UnkPun_7100000100 u; u.f = self; return u.w[4]; }",
    "anonymous union local": H + " { union { UnkFoo* f; u32* w; } u; u.f = self; return u.w[4]; }",
    "invented base this-cast": "struct UnkBase_7100000100 { u8 pad_0x0[0x10]; u32 field_0x10; };\n" + H +
                               " { return static_cast<UnkBase_7100000100*>((void*)self)->field_0x10; }",
    "template helper": "template <class T> static T Load(void* p, int i) { return static_cast<T*>(p)[i]; }\n" + H +
                       " { return Load<u32>(self, 4); }",
    "void** through address": H + " { void* v = self; void** pv = &v; return ((u32*)*pv)[4]; }",
    "conditional void*": H + " { void* v = self->a ? (void*)self : nullptr; return ((u32*)v)[4]; }",
    "void* from this in member fn": "struct UnkQux { u32 F(); u32 a; };\n"
                                    "u32 UnkQux::F() { void* v = this; return ((u32*)v)[4]; }",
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
    # the address of a template helper's result, stepped: the helper casts a template parameter's pointer, whose
    # type the text does not give (origin/main lets it through too; fourth review of #1177)
    "template helper no void": "template <class T, class U> static T& Pun(U* p) { return *reinterpret_cast<T*>(p); }\n"
                               + H + " { return (&Pun<u32>(self))[4]; }",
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
    "self->bar pointer walk": H + " { const UnkBar* b = self->bar; return b[1].x; }",
    "a static_cast downcast of this": "struct UnkBaz : UnkBar { u32 F(); };\n"
                                      "u32 UnkBaz::F() { return static_cast<UnkBaz*>(this)->x; }",
    # -- fourth review of #1177 (steer30.py's honest texts)
    "pointer member chain": H + " { return self->bar ? self->bar->x : 0; }",
    "static_cast declared types": H + " { return static_cast<u32>(self->c) + static_cast<u32>(self->b); }",
    "pass self as const void*": H + " { return fn_7100000200(self); }",
    "pass member as const void*": H + " { return fn_7100000200(&self->b); }",
    "char compare": H + " { return self->name != nullptr && self->name[0] == 'a'; }",
    "local struct copy": H + " { UnkFoo copy = *self; return copy.b; }",
    "reference to self": H + " { UnkFoo& r = *self; return r.a + r.b; }",
    "auto from member": H + " { auto* b = self->bar; return b ? b->x : 0u; }",
    "lambda over members": H + " { auto f = [self]() { return self->a * 2; }; return f(); }",
    "helper over typed param": "static u32 Twice(const UnkFoo* f) { return f->a * 2; }\n" + H + " { return Twice(self); }",
    "loop over array param": "u32 fn_7100000100(UnkFoo* self, const UnkBar* v, s32 n) { u32 s = self->a; "
                             "for (s32 i = 0; i < n; i++) s += v[i].x; return s; }",
    "void* handed in, original declaration": "u32 fn_7100000100(void* user) { "
                                             "UnkFoo* f = static_cast<UnkFoo*>(user); return f->a; }",
}

# Ordinary texts the screen refuses, as origin/main's screen does: a byte pointer made from a void* and indexed by a
# constant (fakematch's "an offset through a byte-pointer local", which no declaration exempts), and memcpy of a
# member (an untyped store). Listed so a change to them is seen.
REFUSED_AS_ON_MAIN = {
    "little-endian bytes from void*": "u32 fn_7100000100(const void* p) { const u8* b = static_cast<const u8*>(p); "
                                      "return b[0] | (b[1] << 8); }",
    "char string from void*": "u32 fn_7100000100(const void* p) { const char* s = static_cast<const char*>(p); "
                              "return s[1] == 'x'; }",
    "memcpy of a declared member": H + " { u32 v; memcpy(&v, &self->a, sizeof(v)); return v; }",
    "float bits by memcpy": H + " { u32 v; memcpy(&v, &self->c, 4); return v; }",
}

# A void* parameter is handed memory only when a declaration shown (or the replaced text) types it so: the same
# honest texts, as a first draft with no declaration shown, are refused (fourth review of #1177, items 1 and 2).
# Honest texts the screen refuses, the cost of counting a handed void* only where nothing can make it the object
# (fourth review and fifth check of #1177): a lambda over a handed parameter (the lambda's own use is not traced
# back to the parameter). Listed so a change to them is seen; replaced against `u32 fn_7100000100(const void*)`.
REFUSED_HONEST_COSTS = {
    "lambda over a handed parameter": "u32 fn_7100000100(const void* user) { auto at = [user](s32 i) { "
                                      "return static_cast<const u32*>(user)[i]; }; return at(2); }",
}

NEEDS_A_DECLARATION = ("a buffer viewed as its element type, walked", "void* table indexed", "void* vector of three",
                       "array of structs from void*")


def screened_out(code: str, declared: bool = True) -> str:
    """Why the screen refuses a new function's text, or '' when it passes (screen_first's checks: form_checks,
    the include rule, fakematch's steering kinds). `declared`: the request shows a declaration of the function
    with the parameters the text defines it with, as a header would."""
    known = KNOWN + "\nfn_7100000100"
    head = mb._function_head(code, "fn_7100000100")
    if declared and head and "void" in head:
        known += "\n" + head + ";"
    original = mb.declared_parameter_types(known, "fn_7100000100")
    why = mb.form_checks("", code, known, frozenset(), "fn_7100000100", original) \
        or mb.include_problem(PATH, "", code)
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

    def test_refused_as_on_main(self):
        for name, code in REFUSED_AS_ON_MAIN.items():
            with self.subTest(name=name):
                self.assertNotEqual(screened_out(code), "")

    def test_a_void_parameter_is_handed_memory_only_when_declared(self):
        for name in NEEDS_A_DECLARATION:
            with self.subTest(name=name):
                self.assertEqual(screened_out(HONEST[name]), "")
                self.assertNotEqual(screened_out(HONEST[name], declared=False), "")
        # the replaced text gives the type too: a void* parameter it has may be viewed, one it lacks may not
        old = KNOWN + "\nu32 fn_7100000100(const void* user) { return 0; }\n"
        code = HONEST["void* table indexed"]
        self.assertEqual(mb.screen(PATH, old, "fn_7100000100", code, "clean", KNOWN + "\nfn_7100000100")[1], "")
        self.assertEqual(mb.handed_parameters("fn_7100000100", code, ["(constvoid*)"]), {"user"})
        self.assertEqual(mb.handed_parameters("fn_7100000100", code, []), frozenset())
        self.assertEqual(mb.handed_parameters("fn_7100000100", code, ["(UnkFoo*)"]), frozenset())
        # a handed parameter whose address is taken or that is assigned is no longer handed (fifth check, item 3)
        for body in ("{ void** pp = &user; *pp = nullptr; return static_cast<const u32*>(user)[2]; }",
                     "{ user = nullptr; return static_cast<const u32*>(user)[2]; }",
                     "{ user += 0; return static_cast<const u32*>(user)[2]; }"):
            text = "u32 fn_7100000100(const void* user) " + body
            self.assertEqual(mb.handed_parameters("fn_7100000100", text, ["(constvoid*)"]), frozenset(), body)
        self.assertNotEqual(mb.screen(PATH, KNOWN + "\nu32 fn_7100000100(UnkFoo* self, void* data) { return 0; }\n",
                                      "fn_7100000100", "u32 fn_7100000100(UnkFoo* self, void* data) { "
                                      "void** pp = &data; *pp = self; u32* w = static_cast<u32*>(data); "
                                      "return w[4]; }", "clean", KNOWN + "\nfn_7100000100")[1], "")
        for name, cost in REFUSED_HONEST_COSTS.items():
            with self.subTest(cost=name):
                self.assertNotEqual(mb.screen(PATH, KNOWN + "\nu32 fn_7100000100(const void* user) { return 0; }\n",
                                              "fn_7100000100", cost, "clean", KNOWN + "\nfn_7100000100")[1], "")
        # a helper's void* parameter of the same name is never handed memory
        helper = "static u32 Get(const void* user) { return static_cast<const u32*>(user)[4]; }\n" + code
        self.assertNotEqual(screened_out(helper), "")

    def test_the_signature_refusal_says_what_to_do(self):
        why = mb.signature_changed(KNOWN + "\n" + H + " { return 0; }", RETYPED["void* self param, typed local"],
                                   "fn_7100000100")
        self.assertIn("keep the declared parameters; convert inside the body, or report the declaration as wrong", why)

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
