#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

struct UnkHitVec_l9ee384 {
    f32 x, y, z;

    UnkHitVec_l9ee384(f32 x_, f32 y_, f32 z_) : x(x_), y(y_), z(z_) {}
    UnkHitVec_l9ee384& operator=(const UnkHitVec_l9ee384& o) {
        x = o.x;
        y = o.y;
        z = o.z;
        return *this;
    }
};
