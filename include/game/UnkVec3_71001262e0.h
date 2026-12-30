#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/CVector.h"
#include "types.h"

// A 3D vector built in place from a 2D one (z = 0) or from three components.
struct UnkVec3_71001262e0 {
    f32 x;
    f32 y;
    f32 z;
    UnkVec3_71001262e0(f32 x_, f32 y_, f32 z_) : x(x_), y(y_), z(z_) {}
    explicit UnkVec3_71001262e0(const base::math::CVector2D& v) : x(v.x), y(v.y), z(0.0f) {}
};
