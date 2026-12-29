#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

struct UnkHitVec_l632aac {
    f32 x, y, z;

    UnkHitVec_l632aac(f32 x_, f32 y_, f32 z_) : x(x_), y(y_), z(z_) {}
    UnkHitVec_l632aac& operator=(const UnkHitVec_l632aac& o) {
        x = o.x;
        y = o.y;
        z = o.z;
        return *this;
    }
};
