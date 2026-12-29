#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/CVector.h"

// The x and y of a 3D point or vector (fn_710007b430), as a temporary.
struct UnkProjected2D : base::math::CVector2D {
    explicit UnkProjected2D(const base::math::CVector3D& v) { fn_710007b430(this, &v); }
};
