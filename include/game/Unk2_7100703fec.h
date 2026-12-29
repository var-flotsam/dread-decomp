#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

struct Unk2_7100703fec {
    f32 x;
    f32 y;
    f32 z;
    Unk2_7100703fec(f32 x_, f32 y_, f32 z_) : x(x_), y(y_), z(z_) {}
    Unk2_7100703fec(const Unk2_7100703fec& other) : x(other.x), y(other.y), z(other.z) {}
    Unk2_7100703fec& operator=(const Unk2_7100703fec& other) {
        x = other.x;
        y = other.y;
        z = other.z;
        return *this;
    }
};
