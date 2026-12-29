#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

struct UnkSize2f {
    f32 x, y;
    UnkSize2f(f32 x, f32 y) : x(x), y(y) {}
    UnkSize2f(const UnkSize2f& o) : x(o.x), y(o.y) {}
};
