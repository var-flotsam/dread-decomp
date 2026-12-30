#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "game/UnkBreakablePart.h"
#include "types.h"

// What +0x30 of UnkActor_71002a0d14 points to.
struct UnkObject_71002a0d14 {
    u8 pad_0x0[0x30];
    base::global::CStrId field_0x30;
};

// An actor of the list fn_71011267fc returns (UnkActor_l28a764 in game/UnkActor_l28a764.h is another view of it).
struct UnkActor_71002a0d14 {
    u8 pad_0x0[0x30];
    UnkObject_71002a0d14* field_0x30;
    u8 pad_0x38[0x10];
    base::global::CStrId field_0x48;
    u8 pad_0x50[0x1b8 - 0x50];
    UnkBreakablePart field_0x1b8;
};
static_assert(__builtin_offsetof(UnkActor_71002a0d14, field_0x1b8) == 0x1b8, "UnkActor_71002a0d14 layout");
