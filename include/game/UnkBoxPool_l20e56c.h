#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

struct UnkBoxPool_l20e56c {
    u8 pad_0x0[0xa810];
    u8 seen[0x1004];  // 0xa810
    u32 seenCount;    // 0xb814
};
