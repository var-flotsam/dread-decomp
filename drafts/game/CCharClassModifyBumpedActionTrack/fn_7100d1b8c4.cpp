// A default constructor of a class on the copy-constructed root of fn_7100cf7214.cpp (vtable 0x7101aa7c88),
// with four empty string ids from 0x18; its class object from its refl_GetClass. Out of
// src/game/CCharClassFireActionTrack/fn_7100cf7214.cpp since its verdict under rules 14 (R2-17: no small-body exception
// for a body that calls a helper of its own file, here the class's constructor) is no longer `behaves`.
#include <new>

#include "base/global/CStrId.h"
#include "base/global/timeline/CTrack.h"
#include "base/reflection/UnkClassGetters.h"
#include "types.h"

using base::global::CStrId;

extern void* g_unk_7101aa7c88[];

struct UnkWords2 {
    u64 field_0x0;
    u64 field_0x8;
};

struct UnkClass;
struct UnkRoot;
void fn_710006afb8(UnkRoot* self, UnkClass* cls);  // the root's constructor

struct UnkRoot {
    void** vtable;
    UnkWords2 words;

    explicit UnkRoot(UnkClass* cls) { fn_710006afb8(this, cls); }

    UnkRoot(const UnkRoot& other) : words((SetVtable(g_unk_7101a1a138), other.words)) {}
    // A plain pointer store, as the compiler emits for a real class's vtable.
    void SetVtable(void** v) { *reinterpret_cast<void***>(this) = v + 2; }
};

// Another class on the same root (vtable 0x7101aa7c88) with four string ids from 0x18.
struct UnkRootFourIds : UnkRoot {
    CStrId ids[4];

    UnkRootFourIds(const UnkRootFourIds& other)
        : UnkRoot(other), ids{(SetVtable(g_unk_7101aa7c88), other.ids[0]), other.ids[1], other.ids[2], other.ids[3]} {}
    explicit UnkRootFourIds(UnkClass* cls)
        : UnkRoot(cls), ids{(SetVtable(g_unk_7101aa7c88), CStrId("", true)), CStrId("", true), CStrId("", true),
                            CStrId("", true)} {}
};

extern UnkClass g_unk_71727abcd8 __attribute__((visibility("hidden")));

// NON_MATCHING(functional): Operations differ from the original (as fn_7100c45f60: the post-increment goes to the second id, not the fourth); behaves the same on every input tools/equiv_test.py --any-kind tried, with full coverage. Owes a match.
void fn_7100d1b8c4(UnkRootFourIds* self) {
    fn_7100d1b068();
    new (self) UnkRootFourIds(&g_unk_71727abcd8);
}
