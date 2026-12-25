#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/CVector.h"
#include "types.h"

struct UnkSweep2D {
    base::math::CVector2D start;
    base::math::CVector2D end;
    base::math::CVector2D delta;
};
