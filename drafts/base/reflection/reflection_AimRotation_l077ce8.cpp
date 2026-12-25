// Unit 54: the rotation that turns one chosen axis from a point towards a target, with a second
// chosen axis kept upright. Axes are 1 to 3 for x, y and z, and 4 to 6 for the same axes negated.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>

#include "base/math/Matrix44.h"
#include "base/math/Vector3.h"
#include "game/UnkVec3fOps.h"
#include "types.h"

using base::math::Vector3;

// Turns a negated axis (4 to 6) into its positive one; true when it was negated.
static inline bool UnsignAxis_l077ce8(s32& axis) {
    switch (axis) {
    case 5:
        axis = 2;
        return true;
    case 6:
        axis = 3;
        return true;
    case 4:
        axis = 1;
        return true;
    default:
        return false;
    }
}

static inline void SetIdentity(base::math::Matrix44& mat) {
    f32* m = mat.m;
    for (int i = 0; i < 16; i++) m[i] = 0.0f;
    m[15] = 1.0f;
    m[10] = 1.0f;
    m[5] = 1.0f;
    m[0] = 1.0f;
}

void fn_7100077ce8(base::math::Matrix44* out, const Vector3* from, const Vector3* to, s32 aimAxis, s32 upAxis) {
    const Vector3 origin = *from;
    Vector3 dir = *to - origin;
    f32 length = Length(dir);
    if (!(length >= 0.01f)) {
        SetIdentity(*out);
        return;
    }
    bool aimNegated = UnsignAxis_l077ce8(aimAxis);
    dir = Vector3(dir.x / length, dir.y / length, dir.z / length);
    bool upNegated = UnsignAxis_l077ce8(upAxis);

    Vector3 side = Cross(dir, Vector3(0.0f, 1.0f, 0.0f));
    Vector3 up = Cross(dir, side);
    if (aimNegated) {
        dir = -dir;
        side = -side;
    }
    if (upNegated) {
        up = -up;
        side = -side;
    }

    Vector3 axisX;
    Vector3 axisZ;
    Vector3 axisY;
    switch (aimAxis) {
    case 1:
        if (upAxis == 3) {
            axisX = dir;
            axisY = up;
            axisZ = side;
        } else if (upAxis == 2) {
            axisX = dir;
            axisZ = up;
            axisY = -side;
        } else {
            axisX = dir;
            axisY = -side;
            axisZ = up;
        }
        break;
    case 2:
        axisZ = dir;
        if (upAxis == 3) {
            axisY = up;
            axisX = -side;
        } else {
            axisX = up;
            axisY = side;
        }
        break;
    case 3:
        axisY = dir;
        if (upAxis == 1) {
            axisX = up;
            axisZ = -side;
        } else {
            axisZ = up;
            axisX = side;
        }
        break;
    default:
        axisX = Vector3(0.0f, 0.0f, 0.0f);
        axisY = Vector3(0.0f, 0.0f, 0.0f);
        axisZ = Vector3(0.0f, 0.0f, 0.0f);
        break;
    }

    Vector3 x = Normalized(axisX);
    Vector3 z = Normalized(axisZ);
    Vector3 y = Normalized(axisY);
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
