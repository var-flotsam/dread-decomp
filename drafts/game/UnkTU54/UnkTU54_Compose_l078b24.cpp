// Unit 54: composes a transform matrix from a translation, a rotation quaternion and a scale
// (translation * rotation * scale). Names and layouts are placeholders.
#include "base/math/Matrix44.h"
#include "types.h"

struct UnkTrsVec3 {
    f32 x, y, z;
};

struct UnkTrsQuat {
    f32 x, y, z, w;
};

inline void SetIdentity(base::math::Matrix44& mat) {
    f32* m = mat.m;
    for (int i = 0; i < 16; i++) m[i] = 0.0f;
    m[15] = 1.0f;
    m[10] = 1.0f;
    m[5] = 1.0f;
    m[0] = 1.0f;
}

inline base::math::Matrix44 MakeTranslation(UnkTrsVec3 pos) {
    base::math::Matrix44 mat;
    SetIdentity(mat);
    mat.m[3] = pos.x;
    mat.m[7] = pos.y;
    mat.m[11] = pos.z;
    return mat;
}

inline base::math::Matrix44 MakeRotation(const UnkTrsQuat& q) {
    base::math::Matrix44 mat;
    f32* m = mat.m;
    f32 yy = q.y * q.y, xx = q.x * q.x;
    f32 xy = q.x * q.y, xz = q.x * q.z, xw = q.x * q.w;
    f32 yz = q.y * q.z, yw = q.y * q.w;
    f32 zz = q.z * q.z, zw = q.z * q.w;
    m[0] = 1.0f - 2.0f * (yy + zz);
    m[1] = 2.0f * (xy - zw);
    m[2] = 2.0f * (xz + yw);
    m[3] = 0.0f;
    m[4] = 2.0f * (xy + zw);
    m[5] = 1.0f - 2.0f * (xx + zz);
    m[6] = 2.0f * (yz - xw);
    m[7] = 0.0f;
    m[8] = 2.0f * (xz - yw);
    m[9] = 2.0f * (yz + xw);
    m[10] = 1.0f - 2.0f * (xx + yy);
    m[11] = 0.0f;
    m[12] = 0.0f;
    m[13] = 0.0f;
    m[14] = 0.0f;
    m[15] = 1.0f;
    return mat;
}

inline base::math::Matrix44 MakeScale(UnkTrsVec3 scale) {
    base::math::Matrix44 mat;
    SetIdentity(mat);
    mat.m[0] = scale.x;
    mat.m[5] = scale.y;
    mat.m[10] = scale.z;
    return mat;
}

base::math::Matrix44 fn_7100078b24(const UnkTrsVec3* pos, const UnkTrsQuat* q, const UnkTrsVec3* scale) {
    return fn_71000127c8(fn_71000127c8(MakeTranslation(*pos), MakeRotation(*q)), MakeScale(*scale));
}
