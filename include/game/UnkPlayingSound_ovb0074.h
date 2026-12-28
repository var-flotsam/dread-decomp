#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

struct UnkPlayingSound_ovb0074 {
    u8 pad_0x0[0xd8];
    u32 variant;  // 0xd8
    u8 pad_0xdc[0x11b - 0xdc];
    bool field_0x11b;
};
