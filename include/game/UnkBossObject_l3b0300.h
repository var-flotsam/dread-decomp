#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/CountedRef.h"
#include "types.h"

struct UnkBossObject_l3b0300 {
    u8 pad_0x0[0x68];
    u8 path[0x28];  // 0x68
    u32 state;           // 0x90
    u8 pad_0x94[0x4];
    base::CountedRef handle;  // 0x98
};
static_assert(__builtin_offsetof(UnkBossObject_l3b0300, handle) == 0x98, "layout");
