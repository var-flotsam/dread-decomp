#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

struct UnkRect_le96824 {
    f32 x;
    f32 y;
    f32 width;
    f32 height;

    UnkRect_le96824(f32 x_, f32 y_, f32 width_, f32 height_) : x(x_), y(y_), width(width_), height(height_) {}
    UnkRect_le96824& operator=(const UnkRect_le96824& other) {
        x = other.x;
        y = other.y;
        width = other.width;
        height = other.height;
        return *this;
    }
};
