#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

// A 2D point made from its x and y. It has no copy constructor of its own, unlike game/UnkVec2.h's, so it is
// passed and returned in registers.
struct UnkPlainPoint2D {
    f32 x;
    f32 y;
    UnkPlainPoint2D(f32 x_, f32 y_) : x(x_), y(y_) {}
};
