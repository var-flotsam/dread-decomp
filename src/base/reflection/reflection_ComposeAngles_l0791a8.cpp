// base::reflection unit: composes a transform matrix from a translation, three rotation angles and a scale
// (translation * rotation * scale).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>

#include "base/math/Matrix44.h"
#include "game/UnkTU54.h"
#include "types.h"

static inline void SetIdentity(base::math::Matrix44& mat) {
    f32* m = mat.m;
    for (int i = 0; i < 16; i++) m[i] = 0.0f;
    m[15] = 1.0f;
    m[10] = 1.0f;
    m[5] = 1.0f;
    m[0] = 1.0f;
}

static inline base::math::Matrix44 MakeTranslation(base::math::Vector3 pos) {
    base::math::Matrix44 mat;
    SetIdentity(mat);
    mat.m[3] = pos.x;
    mat.m[7] = pos.y;
    mat.m[11] = pos.z;
    return mat;
}

// The rotation of three angles (the identity when all are tiny).
static inline base::math::Matrix44 MakeRotation(const base::math::Vector3& angles) {
    base::math::Matrix44 mat;
    f32 a = angles.x, b = angles.y, c = angles.z;
    f32 rot[3][3];
    if (fabsf(a) > 0.0001f || fabsf(b) > 0.0001f || fabsf(c) > 0.0001f) {
        f32 sc = sinf(c);
        f32 cc = cosf(c);
        f32 sb = sinf(b);
        f32 cb = cosf(b);
        f32 sa = sinf(a);
        f32 ca = cosf(a);
        f32 sbsa = sb * sa;
        rot[0][0] = cc * cb;
        rot[0][1] = cc * sbsa - sc * ca;
        f32 sbca = sb * ca;
        rot[0][2] = cc * sbca + sc * sa;
        rot[1][0] = sc * cb;
        rot[1][1] = sc * sbsa + cc * ca;
        rot[1][2] = sc * sbca - cc * sa;
        rot[2][0] = -sb;
        rot[2][1] = cb * sa;
        rot[2][2] = cb * ca;
    } else {
        rot[0][0] = 1.0f;
        rot[0][1] = 0.0f;
        rot[0][2] = 0.0f;
        rot[1][0] = 0.0f;
        rot[1][1] = 1.0f;
        rot[1][2] = 0.0f;
        rot[2][0] = 0.0f;
        rot[2][1] = 0.0f;
        rot[2][2] = 1.0f;
    }
    mat.m[0] = rot[0][0];
    mat.m[1] = rot[0][1];
    mat.m[2] = rot[0][2];
    mat.m[4] = rot[1][0];
    mat.m[5] = rot[1][1];
    mat.m[6] = rot[1][2];
    mat.m[8] = rot[2][0];
    mat.m[9] = rot[2][1];
    mat.m[10] = rot[2][2];
    mat.m[3] = 0.0f;
    mat.m[7] = 0.0f;
    mat.m[11] = 0.0f;
    mat.m[12] = 0.0f;
    mat.m[13] = 0.0f;
    mat.m[14] = 0.0f;
    mat.m[15] = 1.0f;
    return mat;
}

static inline base::math::Matrix44 MakeScale(base::math::Vector3 scale) {
    base::math::Matrix44 mat;
    f32* m = mat.m;
    for (int i = 0; i < 16; i++) m[i] = 0.0f;
    m[0] = scale.x;
    m[5] = scale.y;
    m[10] = scale.z;
    m[15] = 1.0f;
    return mat;
}

base::math::Matrix44 fn_71000791a8(const base::math::Vector3& translation, const base::math::Vector3& angle,
                                   const base::math::Vector3& scale) {
    return fn_71000127c8(fn_71000127c8(MakeTranslation(translation), MakeRotation(angle)), MakeScale(scale));
}
