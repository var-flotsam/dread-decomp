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

// The rotation block alone (the identity's when all angles are tiny).
static inline void SetRotation(base::math::Matrix44& mat, f32 a, f32 b, f32 c) {
    if (fabsf(a) > 0.0001f || fabsf(b) > 0.0001f || fabsf(c) > 0.0001f) {
        f32 sc = sinf(c);
        f32 cc = cosf(c);
        f32 sb = sinf(b);
        f32 cb = cosf(b);
        f32 sa = sinf(a);
        f32 ca = cosf(a);
        mat.m[0] = cc * cb;
        f32 sbsa = sb * sa;
        mat.m[2] = sc * sa + cc * (sb * ca);
        mat.m[1] = cc * sbsa - sc * ca;
        mat.m[4] = sc * cb;
        mat.m[5] = sc * sbsa + cc * ca;
        mat.m[6] = sc * (sb * ca) - cc * sa;
        mat.m[8] = -sb;
        mat.m[9] = cb * sa;
        mat.m[10] = cb * ca;
    } else {
        mat.m[0] = 1.0f;
        mat.m[1] = 0.0f;
        mat.m[2] = 0.0f;
        mat.m[4] = 0.0f;
        mat.m[5] = 1.0f;
        mat.m[6] = 0.0f;
        mat.m[8] = 0.0f;
        mat.m[9] = 0.0f;
        mat.m[10] = 1.0f;
    }
}

static inline base::math::Matrix44 MakeRotation(const base::math::Vector3& angles) {
    base::math::Matrix44 mat;
    SetRotation(mat, angles.x, angles.y, angles.z);
    f32* m = mat.m;
    m[3] = 0.0f;
    m[7] = 0.0f;
    m[11] = 0.0f;
    m[12] = 0.0f;
    m[13] = 0.0f;
    m[14] = 0.0f;
    m[15] = 1.0f;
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

// NON_MATCHING(minor): the same instructions in another order or with other registers; proved equivalent by tools/equiv_test.py.
base::math::Matrix44 fn_71000791a8(const base::math::Vector3& translation, const base::math::Vector3& angle,
                                   const base::math::Vector3& scale) {
    return fn_71000127c8(fn_71000127c8(MakeTranslation(translation), MakeRotation(angle)), MakeScale(scale));
}
