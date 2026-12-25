#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"
#include "base/math/CVector.h"

struct UnkCapsuleCircle {
    base::math::CVector2D center;
    f32 radius;
    UnkCapsuleCircle(const base::math::CVector2D& c, f32 r) : center(c), radius(r) {}
};

struct UnkCapsuleBox {
    base::math::CVector2D min;
    base::math::CVector2D max;
};

// A contact as the 2D tests fill it; copied member by member.
struct UnkCapsuleContact {
    base::math::CVector3D point;
    base::math::CVector3D normal_a;
    base::math::CVector3D normal_b;
    f32 param;
    u32 flags;

    UnkCapsuleContact& operator=(const UnkCapsuleContact& o) {
        point.x = o.point.x;
        point.y = o.point.y;
        point.z = o.point.z;
        normal_a.x = o.normal_a.x;
        normal_a.y = o.normal_a.y;
        normal_a.z = o.normal_a.z;
        normal_b.x = o.normal_b.x;
        normal_b.y = o.normal_b.y;
        normal_b.z = o.normal_b.z;
        param = o.param;
        flags = o.flags;
        return *this;
    }
};
