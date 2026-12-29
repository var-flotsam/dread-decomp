#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

struct UnkBlendLayer224 {
    u8 pad_0x0[0x148];
    s32 kind;  // 0x148
    u8 pad_0x14c[0x58];
    u32 mode;  // 0x1a4
    u8 pad_0x1a8[0x7];
    bool additive;  // 0x1af
};
static_assert(__builtin_offsetof(UnkBlendLayer224, additive) == 0x1af, "UnkBlendLayer224 layout");
