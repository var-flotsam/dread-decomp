#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

struct UnkTimerB56 {
    u8 pad_0x0[0x48];
    u32 start;  // 0x48
    u8 pad_0x4c[0x4];
    u32 value;  // 0x50
};
