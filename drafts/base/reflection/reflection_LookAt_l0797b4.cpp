// base::reflection unit: the view matrix of an eye looking at a target with an up direction (the
// rotation onto the side, up and backward axes times the translation by minus the eye).
// Names and layouts are placeholders.
#include "base/math/CVectorOps.h"
#include "base/math/Matrix44.h"
#include "types.h"

using base::math::CVector3D;

struct UnkVec3_197 {
    f32 x, y, z;
};

using base::math::operator-;

static inline base::math::Matrix44 Zero() {
    base::math::Matrix44 m;
    for (int i = 0; i < 16; i++) m.m[i] = 0.0f;
    m.m[15] = 1.0f;
    return m;
}

static inline base::math::Matrix44 Translation(f32 x, f32 y, f32 z) {
    base::math::Matrix44 m = Zero();
    m.m[10] = 1.0f;
    m.m[5] = 1.0f;
    m.m[0] = 1.0f;
    m.m[3] = x;
    m.m[7] = y;
    m.m[11] = z;
    return m;
}

base::math::Matrix44 fn_71000797b4(const UnkVec3_197* eye, const UnkVec3_197* target,
                                   const UnkVec3_197* up) {
    base::math::Matrix44 rot = Zero();

    const CVector3D& e = reinterpret_cast<const CVector3D&>(*eye);
    const CVector3D& t = reinterpret_cast<const CVector3D&>(*target);
    const CVector3D f = base::math::Normalized(t - e);
    const CVector3D s = base::math::Normalized(
        CVector3D{up->z * f.y - up->y * f.z, f.z * up->x - up->z * f.x,
                  up->y * f.x - f.y * up->x});
    const CVector3D u =
        CVector3D{f.z * s.y - f.y * s.z, f.x * s.z - f.z * s.x, f.y * s.x - f.x * s.y};
    const f32 inv = base::math::InvLengthEps(u);

    rot.m[0] = s.x;
    rot.m[1] = s.y;
    rot.m[2] = s.z;
    rot.m[4] = inv * u.x;
    rot.m[5] = inv * u.y;
    rot.m[6] = inv * u.z;
    rot.m[8] = -f.x;
    rot.m[9] = -f.y;
    rot.m[10] = -f.z;

    return fn_71000127c8(rot, Translation(-eye->x, -eye->y, -eye->z));
}
