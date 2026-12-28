#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/Matrix44.h"
#include "types.h"

struct UnkAimSample_b8fb48 {
    f32 time;
    base::math::Matrix44 matrix;

    explicit UnkAimSample_b8fb48(f32 t) : matrix() {
        matrix.m[15] = 1.0f;
        matrix.m[10] = 1.0f;
        matrix.m[5] = 1.0f;
        matrix.m[0] = 1.0f;
        time = t;
    }
};
