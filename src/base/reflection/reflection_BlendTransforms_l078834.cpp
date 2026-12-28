// base::reflection unit: blends two transforms by `weight`: each is split into translation, rotation
// (a quaternion) and scale, the parts are interpolated and put back together.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/CVector.h"
#include "base/math/CVector4D.h"
#include "base/math/CVectorOps.h"
#include "base/math/Matrix44.h"
#include "base/math/Vector3.h"
#include "game/UnkTU54.h"
#include "game/UnkVec3fOps.h"
#include "types.h"

using base::math::CVector3D;
using base::math::CVector4D;
using base::math::Matrix44;
using base::math::UnkVector4D;
using base::math::Vector3;

// Splits a transform matrix into translation, rotation and scale.
void fn_7100077620(const Matrix44* mat, CVector3D* translation, CVector4D* rotation, CVector3D* scale);

static inline void Decompose(const Matrix44* mat, Vector3* translation, CVector4D* rotation, Vector3* scale) {
    fn_7100077620(mat, reinterpret_cast<CVector3D*>(translation), rotation, reinterpret_cast<CVector3D*>(scale));
}

inline Vector3 Scaled_l078834(f32 s, const Vector3& v) {
    return Vector3(s * v.x, s * v.y, s * v.z);
}

inline Vector3 Lerp_l078834(const Vector3& from, const Vector3& to, f32 t) {
    if (t >= 1.0f)
        return to;
    return Scaled_l078834(1.0f - t, from) + to * t;
}

// Normalized linear interpolation; the target is flipped when the two point apart, so the turn
// takes the shorter way round.
static inline UnkVector4D NLerp(const CVector4D& from, const CVector4D& to, f32 t) {
    f32 to_weight = Dot(from, to) >= 0.0f ? t : -t;
    return Normalized(from * (1.0f - t) + to * to_weight);
}

static inline void SetIdentity(Matrix44& mat) {
    f32* m = mat.m;
    for (int i = 0; i < 16; i++) m[i] = 0.0f;
    m[15] = 1.0f;
    m[10] = 1.0f;
    m[5] = 1.0f;
    m[0] = 1.0f;
}

static inline Matrix44 MakeTranslation(Vector3 pos) {
    Matrix44 mat;
    SetIdentity(mat);
    mat.m[3] = pos.x;
    mat.m[7] = pos.y;
    mat.m[11] = pos.z;
    return mat;
}

static inline Matrix44 MakeRotation(const CVector4D& q) {
    Matrix44 mat;
    f32* m = mat.m;
    const f32 xx = q.x * q.x, xy = q.x * q.y, xz = q.x * q.z, xw = q.x * q.w;
    const f32 yy = q.y * q.y, yz = q.y * q.z, yw = q.y * q.w;
    const f32 zz = q.z * q.z, zw = q.z * q.w;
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

static inline Matrix44 MakeScale(Vector3 scale) {
    Matrix44 mat;
    f32* m = mat.m;
    for (int i = 0; i < 16; i++) m[i] = 0.0f;
    m[0] = scale.x;
    m[5] = scale.y;
    m[10] = scale.z;
    m[15] = 1.0f;
    return mat;
}

static inline Matrix44 Compose(const Vector3& pos, const CVector4D& q, const Vector3& scale) {
    return fn_71000127c8(fn_71000127c8(MakeTranslation(pos), MakeRotation(q)), MakeScale(scale));
}

Matrix44 fn_7100078834(const UnkKeyedEntry* entry, const Matrix44* matrix, f32 weight) {
    Vector3 from_translation(0.0f, 0.0f, 0.0f);
    Vector3 to_translation(0.0f, 0.0f, 0.0f);
    UnkVector4D from_rotation;
    UnkVector4D to_rotation;
    UnkVector4D rotation;
    Vector3 from_scale(0.0f, 0.0f, 0.0f);
    Vector3 to_scale(0.0f, 0.0f, 0.0f);
    Decompose(reinterpret_cast<const Matrix44*>(entry), &from_translation, &from_rotation, &from_scale);
    Decompose(matrix, &to_translation, &to_rotation, &to_scale);
    Vector3 translation = Lerp_l078834(from_translation, to_translation, weight);
    Assign(rotation, NLerp(from_rotation, to_rotation, weight));
    Vector3 scale = Lerp_l078834(from_scale, to_scale, weight);
    return Compose(translation, rotation, scale);
}
