#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/CVector.h"
#include "base/math/Vector3.h"
#include "types.h"

// A point in the plane, copied component by component.
struct UnkPoint2D_71003d7c70 {
    f32 x;
    f32 y;

    UnkPoint2D_71003d7c70(const UnkPoint2D_71003d7c70& o) : x(o.x), y(o.y) {}
    // The projection of a point in space.
    explicit UnkPoint2D_71003d7c70(const base::math::Vector3& v) {
        fn_710007b430(reinterpret_cast<base::math::CVector2D*>(this),
                      reinterpret_cast<const base::math::CVector3D*>(&v));
    }
    UnkPoint2D_71003d7c70& operator=(const UnkPoint2D_71003d7c70& o) {
        x = o.x;
        y = o.y;
        return *this;
    }
};
