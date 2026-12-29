#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

struct UnkBlendLayer_710019c284 {
    u8 pad_0x0[0xf0];
    s32 kind;  // 0xf0
    u8 pad_0xf4[0x54];
    u32 mode;  // 0x148
    u8 pad_0x14c[0x35];
    bool additive;  // 0x181
};
static_assert(__builtin_offsetof(UnkBlendLayer_710019c284, additive) == 0x181, "UnkBlendLayer_710019c284 layout");
