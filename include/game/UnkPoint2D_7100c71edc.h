#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

struct UnkPoint2D_7100c71edc {
    f32 x;
    f32 y;

    UnkPoint2D_7100c71edc() : x(0.0f), y(0.0f) {}
    UnkPoint2D_7100c71edc(const UnkPoint2D_7100c71edc& o) : x(o.x), y(o.y) {}
    UnkPoint2D_7100c71edc& operator=(const UnkPoint2D_7100c71edc& o) {
        x = o.x;
        y = o.y;
        return *this;
    }
};
