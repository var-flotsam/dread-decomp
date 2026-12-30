#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/CVector.h"
#include "types.h"

// The type-8 shape: an upright capsule, its centre, the half height of its straight part and its radius.
struct UnkCapsule2D_710012ed30 {
    base::math::CVector2D center;
    f32 half_height;
    f32 radius;

    // From the centre to the top circle's centre.
    base::math::CVector2D Up() const {
        base::math::CVector2D v = {0.0f, half_height};
        return v;
    }
    // The half size of the box between the two circles.
    base::math::CVector2D Extent() const {
        base::math::CVector2D v = {radius, half_height};
        return v;
    }
};
