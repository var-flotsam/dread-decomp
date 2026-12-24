#pragma once

// UnkEntityBox: one definition for the 6 sources that each wrote it out.
// Inferred names, layouts and comments are unchecked unless marked.
#include "base/math/CVector.h"
#include "types.h"

struct UnkEntityBox {
    base::math::CVector3D min;
    base::math::CVector3D max;
};
