#pragma once

// A vector turned by three angles (radians): about z, then x, then y, the z and x turns skipped when their
// angles are zero. The engine has it twice, once returning a base::math::Vector3 (fn_710007a450) and once
// storing a base::math::CVector3D (fn_710007a620). Names are inferred.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.

#include <math.h>

#include "types.h"

namespace base::math {

static inline void SinCos(f32 angle, f32* s, f32* c) {
    *s = sinf(angle);
    *c = cosf(angle);
}

// `v` turned about y.
template <class Vec>
static inline void RotateY(const Vec& v, f32 angle, Vec* out) {
    f32 s, c;
    SinCos(angle, &s, &c);
    f32 x = c * v.x + s * v.z;
    f32 y = v.y;
    f32 z = -s * v.x + c * v.z;
    out->y = y;
    out->x = x;
    out->z = z;
}

// `v` turned about x, then y.
template <class Vec>
static inline void RotateXY(const Vec& v, f32 angle_x, f32 angle_y, Vec* out) {
    f32 x = v.x;
    f32 y = v.y;
    f32 z = v.z;
    f32 sx, cx, sy, cy;
    SinCos(angle_x, &sx, &cx);
    SinCos(angle_y, &sy, &cy);
    f32 y1 = y * cx - z * sx;
    f32 z1 = y * sx + z * cx;
    f32 x2 = x * cy + sy * z1;
    f32 z2 = -x * sy + cy * z1;
    out->y = y1;
    out->x = x2;
    out->z = z2;
}

// `v` turned about z, then x, then y.
template <class Vec>
static inline void RotateZXY(const Vec& v, const Vec& angles, Vec* out) {
    f32 x = v.x;
    f32 y = v.y;
    f32 z = v.z;
    f32 sx, cx, sy, cy, sz, cz;
    SinCos(angles.x, &sx, &cx);
    SinCos(angles.y, &sy, &cy);
    SinCos(angles.z, &sz, &cz);
    f32 x1 = x * cz - y * sz;
    f32 y1 = x * sz + y * cz;
    f32 y2 = cx * y1 - z * sx;
    f32 z2 = z * cx + sx * y1;
    f32 x2 = cy * x1 + sy * z2;
    f32 z3 = cy * z2 - sy * x1;
    out->x = x2;
    out->y = y2;
    out->z = z3;
}

template <class Vec>
static inline void RotateByAngles(const Vec& v, const Vec& angles, Vec* out) {
    if (angles.z == 0.0f) {
        if (angles.x == 0.0f)
            RotateY(v, angles.y, out);
        else
            RotateXY(v, angles.x, angles.y, out);
    } else {
        RotateZXY(v, angles, out);
    }
}

}  // namespace base::math
