#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/CVector.h"
#include "types.h"

// One contact point of the 2D shape tests: the position, the normal of each shape and which of them are set.
// Assigned member by member.
struct UnkShapeContactPoint {
    base::math::CVector3D point;
    base::math::CVector3D normal_a;
    base::math::CVector3D normal_b;
    f32 param;
    u32 flags;

    UnkShapeContactPoint() {}
    UnkShapeContactPoint& operator=(const UnkShapeContactPoint& o) {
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

    void SetPoint(const base::math::CVector3D& p) {
        point = p;
        flags |= 8;
    }
};
static_assert(sizeof(UnkShapeContactPoint) == 0x2c, "UnkShapeContactPoint layout");
