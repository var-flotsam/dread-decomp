#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

struct UnkGuiLayout_b0209 {
    u8 pad_0x0[8];
    s32 kind;  // 0x8
    u8 pad_0xc[0x18];
    f32 width;  // 0x24
    u8 pad_0x28[4];
    f32 height;  // 0x2c
    u8 pad_0x30[0x18];
};
