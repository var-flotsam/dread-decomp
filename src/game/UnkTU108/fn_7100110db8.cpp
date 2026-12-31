// Unit 108: tests whether the segment a-b crosses a plane (normal xyz, distance w) and writes the
// crossing point.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/CVectorOps.h"
#include "types.h"

using base::math::CVector3D;

struct UnkPlane108 {
    CVector3D normal;
    f32 w;
};

inline f32 Distance_7100110db8(const UnkPlane108* plane, const CVector3D& p) {
    return Dot(plane->normal, p) + plane->w;
}

bool fn_7100110db8(const CVector3D* a, const CVector3D* b, const UnkPlane108* plane, CVector3D* out) {
    f32 da = Distance_7100110db8(plane, *a);
    f32 db = Distance_7100110db8(plane, *b);
    if ((da < 0.0f) != (db < 0.0f)) {
        if (out) {
            *out = *a + (*b - *a) * (da / (da - db));
        }
        return true;
    }
    return false;
}
