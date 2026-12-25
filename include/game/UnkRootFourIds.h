#pragma once

// The root of a group of character-class tracks (vtable g_unk_7101a1a138, include/base/global/timeline/CTrack.h:
// two words at 8) and one class on it with four string ids from 0x18 (vtable g_unk_7101aa7c88; the
// CCharClassModifyBumpedActionTrack unit constructs it). Used by
// src/game/CCharClassFireActionTrack/fn_7100cf7214.cpp and by the draft of that unit's constructor.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "base/global/timeline/CTrack.h"
#include "types.h"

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

// The class on the root (vtable 0x7101aa7c88) with four string ids from 0x18.
struct UnkRootFourIds : UnkRoot {
    // Four members, not an array: the default constructor's code steps through them as members.
    base::global::CStrId id_0x18;
    base::global::CStrId id_0x20;
    base::global::CStrId id_0x28;
    base::global::CStrId id_0x30;

    UnkRootFourIds(const UnkRootFourIds& other)
        : UnkRoot(other), id_0x18((SetVtable(g_unk_7101aa7c88), other.id_0x18)), id_0x20(other.id_0x20),
          id_0x28(other.id_0x28), id_0x30(other.id_0x30) {}
    explicit UnkRootFourIds(UnkClass* cls)
        : UnkRoot(cls), id_0x18((SetVtable(g_unk_7101aa7c88), base::global::CStrId("", true))),
          id_0x20("", true), id_0x28("", true), id_0x30("", true) {}
};
