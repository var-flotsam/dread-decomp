#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/CVector.h"
#include "types.h"

// The two corners of a box: Reset empties it, Add grows it to hold another.
struct UnkPathBox {
    base::math::CVector3D min;
    base::math::CVector3D max;

    void Reset() {
        min.x = 3.4028235e38f;
        min.y = 3.4028235e38f;
        min.z = 3.4028235e38f;
        max.x = -3.4028235e38f;
        max.y = -3.4028235e38f;
        max.z = -3.4028235e38f;
    }
    static base::math::CVector3D Min(const base::math::CVector3D& a, const base::math::CVector3D& b) {
        return {a.x < b.x ? a.x : b.x, a.y < b.y ? a.y : b.y, a.z < b.z ? a.z : b.z};
    }
    static base::math::CVector3D Max(const base::math::CVector3D& a, const base::math::CVector3D& b) {
        return {a.x > b.x ? a.x : b.x, a.y > b.y ? a.y : b.y, a.z > b.z ? a.z : b.z};
    }
    void Add(const base::math::CVector3D& lo, const base::math::CVector3D& hi) {
        min = Min(min, lo);
        max = Max(max, hi);
    }
};
