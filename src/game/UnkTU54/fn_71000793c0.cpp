// Unit 54: the matrix of a translation followed by a rotation from three angles (the rotation is
// identity when all angles are tiny).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>

#include "base/math/Matrix44.h"
#include "game/UnkXformNode.h"
#include "types.h"

base::math::Matrix44 fn_71000793c0(const base::math::Vector3& translation, const base::math::Vector3& angle) {
    base::math::Vector3 t = translation;
    base::math::Matrix44 move;
    for (int i = 0; i < 16; i++) move.m[i] = 0.0f;
    move.m[15] = 1.0f;
    move.m[10] = 1.0f;
    move.m[5] = 1.0f;
    move.m[0] = 1.0f;
    move.m[3] = t.x;
    move.m[7] = t.y;
    move.m[11] = t.z;

    f32 a = angle.x, b = angle.y, c = angle.z;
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
    base::math::Matrix44 rotation;
    rotation.m[0] = rot[0][0];
    rotation.m[1] = rot[0][1];
    rotation.m[2] = rot[0][2];
    rotation.m[4] = rot[1][0];
    rotation.m[5] = rot[1][1];
    rotation.m[6] = rot[1][2];
    rotation.m[8] = rot[2][0];
    rotation.m[9] = rot[2][1];
    rotation.m[10] = rot[2][2];
    rotation.m[3] = 0.0f;
    rotation.m[7] = 0.0f;
    rotation.m[11] = 0.0f;
    rotation.m[12] = 0.0f;
    rotation.m[13] = 0.0f;
    rotation.m[14] = 0.0f;
    rotation.m[15] = 1.0f;
    return fn_71000127c8(move, rotation);
}
