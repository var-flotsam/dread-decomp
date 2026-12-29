#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

// The string data's use count (see fn_7100ae9a10).
struct UnkStringUse {
    u8 unk_0x0[0x44];
    u32 use_count;
};
