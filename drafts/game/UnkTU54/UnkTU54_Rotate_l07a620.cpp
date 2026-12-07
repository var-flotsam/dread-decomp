// Unit 54: rotates a vector by Euler angles (z, then x, then y), skipping the axes whose angle is zero.
// Names and layouts are placeholders.
#include <math.h>

#include "base/math/CVector.h"
#include "types.h"

using base::math::CVector3D;

void fn_710007a620(const CVector3D* axis, const CVector3D* rot, CVector3D* out) {
    if (rot->z == 0.0f) {
        f32 ax = rot->x;
        f32 ay = rot->y;
        if (ax == 0.0f) {
            f32 sy = sinf(ay);
            f32 cy = cosf(ay);
            f32 vx = axis->x;
            f32 vz = axis->z;
            f32 x = cy * vx + sy * vz;
            f32 z = cy * vz - sy * vx;
            out->y = axis->y;
            out->x = x;
            out->z = z;
        } else {
            f32 vx = axis->x;
            f32 vy = axis->y;
            f32 vz = axis->z;
            f32 sx = sinf(ax);
            f32 cx = cosf(ax);
            f32 sy = sinf(ay);
            f32 cy = cosf(ay);
            f32 y1 = vy * cx - vz * sx;
            f32 z1 = vy * sx + vz * cx;
            out->x = vx * cy + sy * z1;
            out->y = y1;
            out->z = cy * z1 - vx * sy;
        }
    } else {
        f32 vz = axis->z;
        f32 ax = rot->x;
        f32 vx = axis->x;
        f32 vy = axis->y;
        f32 sx = sinf(ax);
        f32 cx = cosf(ax);
        f32 ay = rot->y;
        f32 sy = sinf(ay);
        f32 cy = cosf(ay);
        f32 az = rot->z;
        f32 sz = sinf(az);
        f32 cz = cosf(az);
        f32 x1 = vx * cz - vy * sz;
        f32 y1 = vx * sz + vy * cz;
        f32 y2 = cx * y1 - vz * sx;
        f32 z2 = vz * cx + sx * y1;
        out->x = cy * x1 + sy * z2;
        out->y = y2;
        out->z = cy * z2 - sy * x1;
    }
}
