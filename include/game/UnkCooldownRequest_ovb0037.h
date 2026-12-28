#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

struct UnkCooldownRequest_ovb0037 {
    u8 pad_0x0[0x49];
    bool field_0x49;
    u8 pad_0x4a[0x2];
    u8 field_0x4c[0x4];  // a vector, 0x4c
    f32 field_0x50;
    u8 pad_0x54[0x74];
    u32 field_0xc8;
};
