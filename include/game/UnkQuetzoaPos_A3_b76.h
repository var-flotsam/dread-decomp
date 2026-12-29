#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

struct UnkQuetzoaPos_A3_b76 {
    alignas(8) u32 v[4];
    UnkQuetzoaPos_A3_b76(u32 x, u32 y, u32 z) {
        v[0] = x;
        v[1] = y;
        v[2] = z;
    }
};
