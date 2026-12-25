#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

// A position returned in memory (not a plain vector: the original builds it through x8), copied word by word
// (as base::math::Vector3).
struct UnkSluggerPos {
    f32 x;
    f32 y;
    f32 z;

    UnkSluggerPos(f32 x_, f32 y_, f32 z_) : x(x_), y(y_), z(z_) {}
    UnkSluggerPos(const UnkSluggerPos& other) : x(other.x), y(other.y), z(other.z) {}
    UnkSluggerPos& operator=(const UnkSluggerPos& other) {
        x = other.x;
        y = other.y;
        z = other.z;
        return *this;
    }
};
