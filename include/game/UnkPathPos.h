#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>

#include "types.h"

// The 2D position of a path search's node.
struct UnkPathPos {
    f32 x;
    f32 y;
    UnkPathPos(f32 x, f32 y) : x(x), y(y) {}
    UnkPathPos(const UnkPathPos& other) : x(other.x), y(other.y) {}
    f32 Length() const { return sqrtf(x * x + y * y); }
};

static inline UnkPathPos operator-(const UnkPathPos& a, const UnkPathPos& b) {
    return UnkPathPos(a.x - b.x, a.y - b.y);
}
