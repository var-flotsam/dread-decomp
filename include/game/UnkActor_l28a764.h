#pragma once

// The list of actors fn_71011267fc returns, as the navmesh generator walks it.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "game/UnkTU365.h"
#include "types.h"

struct UnkWeakTarget;

struct UnkTargetHolder_l28a764 {
    u8 pad_0x0[0x10];
    UnkWeakTarget* target;  // 0x10
};

struct UnkActor_l28a764 {
    u8 pad_0x0[0x48];
    base::global::CStrId type;  // 0x48
    u8 pad_0x50[0x168];
    u8 part[0x10];  // 0x1b8, a UnkBreakablePart

    UnkWeakTarget* Target() {
        auto* holder = reinterpret_cast<UnkTargetHolder_l28a764*>(
            *fn_71002a76a4(reinterpret_cast<UnkBreakablePart*>(part)));
        return holder ? holder->target : nullptr;
    }
};
static_assert(__builtin_offsetof(UnkActor_l28a764, part) == 0x1b8, "layout");

struct UnkActorEntry_l28a764 {
    u8 pad_0x0[0x10];
    UnkActor_l28a764* actor;  // 0x10
};

struct UnkActorList_l28a764 {
    UnkActorEntry_l28a764** data;
    u32 count;

    UnkActorEntry_l28a764** begin() const { return data; }
    UnkActorEntry_l28a764** end() const { return data + count; }
};
UnkActorList_l28a764* fn_71011267fc();
