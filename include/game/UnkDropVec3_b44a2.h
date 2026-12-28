#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

// Copied member by member (the original loads and stores each component).
struct UnkDropVec3_b44a2 {
    f32 x, y, z;
    UnkDropVec3_b44a2(f32 x_, f32 y_, f32 z_) : x(x_), y(y_), z(z_) {}
    UnkDropVec3_b44a2(const UnkDropVec3_b44a2& o) : x(o.x), y(o.y), z(o.z) {}
};
