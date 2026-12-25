#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/CVector.h"
#include "types.h"

struct UnkBox3 {
    base::math::CVector3D min;
    base::math::CVector3D max;
};
