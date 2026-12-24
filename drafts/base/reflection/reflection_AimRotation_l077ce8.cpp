// Unit 54: the rotation that turns one chosen axis from a point towards a target, with a second
// chosen axis kept upright. Axes are 1 to 3 for x, y and z, and 4 to 6 for the same axes negated.
// Inferred names, layouts and comments are unchecked unless marked.
#include <math.h>

#include "base/math/CVectorOps.h"
#include "base/math/Matrix44.h"
#include "types.h"

using base::math::CVector3D;

// Turns a negated axis (4 to 6) into its positive one; true when it was negated.
static inline bool UnsignAxis_l077ce8(s32& axis) {
    switch (axis) {
    case 5:
        axis = 2;
        return true;
    case 4:
        axis = 1;
        return true;
    case 6:
        axis = 3;
        return true;
    default:
        return false;
    }
}

void fn_7100077ce8(base::math::Matrix44* out, const CVector3D* from, const CVector3D* to, s32 aimAxis, s32 upAxis) {
    const CVector3D origin = *from;
    const CVector3D target = *to;
    CVector3D dir = target - origin;
    f32 length = Length(dir);
    if (!(length >= 0.01f)) {
        *out = base::math::Matrix44{};
        out->m[15] = 1.0f;
        out->m[10] = 1.0f;
        out->m[5] = 1.0f;
        out->m[0] = 1.0f;
        return;
    }
    bool aimNegated = UnsignAxis_l077ce8(aimAxis);
    dir = CVector3D{dir.x / length, dir.y / length, dir.z / length};
    bool upNegated = UnsignAxis_l077ce8(upAxis);

    CVector3D side = Cross(dir, CVector3D{0.0f, 1.0f, 0.0f});
    if (aimNegated) {
        dir = -dir;
        side = -side;
    }
    CVector3D up = Cross(dir, side);
    if (upNegated) {
        up = -up;
        side = -side;
    }

    CVector3D axisX = {0.0f, 0.0f, 0.0f};
    CVector3D axisZ = {0.0f, 0.0f, 0.0f};
    CVector3D axisY = {0.0f, 0.0f, 0.0f};
    switch (aimAxis) {
    case 1:
        if (upAxis == 3) {
            axisX = dir;
            axisZ = side;
            axisY = up;
        } else if (upAxis == 2) {
            axisX = dir;
            axisZ = up;
            axisY = -side;
        } else {
            axisX = dir;
            axisZ = up;
            axisY = -side;
        }
        break;
    case 3:
        if (upAxis == 1) {
            axisX = up;
            axisZ = -side;
            axisY = dir;
        } else {
            axisX = side;
            axisZ = up;
            axisY = dir;
        }
        break;
    case 2:
        if (upAxis == 3) {
            axisX = -side;
            axisZ = dir;
            axisY = up;
        } else {
            axisX = up;
            axisZ = dir;
            axisY = side;
        }
        break;
    }

    CVector3D x = Normalized(axisX);
    CVector3D z = Normalized(axisZ);
    CVector3D y = Normalized(axisY);
    out->m[0] = x.x;
    out->m[1] = y.x;
    out->m[2] = -z.x;
    out->m[4] = x.y;
    out->m[5] = y.y;
    out->m[6] = -z.y;
    out->m[8] = x.z;
    out->m[9] = y.z;
    out->m[10] = -z.z;
}
