#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

struct UnkVec3Result_b44a2 {
    f32 x;
    f32 y;
    f32 z;
    UnkVec3Result_b44a2(f32 x_, f32 y_, f32 z_) : x(x_), y(y_), z(z_) {}
    UnkVec3Result_b44a2(const UnkVec3Result_b44a2& o) : x(o.x), y(o.y), z(o.z) {}
};
