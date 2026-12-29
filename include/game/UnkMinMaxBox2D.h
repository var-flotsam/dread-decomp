#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/CVector.h"
#include "types.h"

// An axis-aligned 2D box as its minimum and maximum corners.
struct UnkMinMaxBox2D {
    base::math::CVector2D min;  // 0x0
    base::math::CVector2D max;  // 0x8
};
