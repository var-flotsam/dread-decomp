#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

struct UnkYamplotXCandidate_l6f2de0 {
    s16 id;    // 0x0, -1 for none
    u8 slot;   // 0x2, 0xff for none
    u8 pad_0x3[9];
    f32 x;     // 0xc
    f32 y;     // 0x10
};
