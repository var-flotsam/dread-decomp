#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkGuiFrames.h"
#include "types.h"

// A size whose assignment copies the two components one by one.
struct UnkGridSize_ovb0043 {
    f32 x;
    f32 y;
    UnkGridSize_ovb0043(f32 x_, f32 y_) : x(x_), y(y_) {}
    UnkGridSize_ovb0043(const UnkGridSize_ovb0043& other) : x(other.x), y(other.y) {}
    UnkGridSize_ovb0043& operator=(const UnkGridSize_ovb0043& other) {
        x = other.x;
        y = other.y;
        return *this;
    }
    UnkGridSize_ovb0043& operator=(const UnkLabelVec2& other) {
        x = other.x;
        y = other.y;
        return *this;
    }
};
