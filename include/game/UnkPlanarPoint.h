#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/CVector.h"
#include "base/math/Vector3.h"
#include "types.h"

// The x and y of a 3D vector, taken by fn_710007b430. It has no copy constructor of its own.
struct UnkPlanarPoint : base::math::CVector2D {
    explicit UnkPlanarPoint(const base::math::Vector3& v) {
        fn_710007b430(this, reinterpret_cast<const base::math::CVector3D*>(&v));
    }
};
