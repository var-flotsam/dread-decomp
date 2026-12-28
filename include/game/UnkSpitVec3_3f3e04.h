#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

// Three floats assigned one by one.
struct UnkSpitVec3_3f3e04 {
    f32 x, y, z;

    UnkSpitVec3_3f3e04& operator=(const UnkSpitVec3_3f3e04& other) {
        x = other.x;
        y = other.y;
        z = other.z;
        return *this;
    }
};
