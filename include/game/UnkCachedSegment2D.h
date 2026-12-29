#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

struct UnkCachedSegment2D {
    f32 x0, y0;  // 0x0
    f32 x1, y1;  // 0x8
    f32 length;  // 0x10, < 0 when not computed yet
};
