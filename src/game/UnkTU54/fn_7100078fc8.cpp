// Unit 54: the matrix of three angles (x, y, z) as a rotation, identity when all are tiny.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>

#include "base/math/Matrix44.h"
#include "game/UnkTU54.h"
#include "types.h"

base::math::Matrix44 fn_7100078fc8(const base::math::Vector3& angles) {
    base::math::Matrix44 r;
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
    r.m[0] = rot[0][0];
    r.m[1] = rot[0][1];
    r.m[2] = rot[0][2];
    r.m[4] = rot[1][0];
    r.m[5] = rot[1][1];
    r.m[6] = rot[1][2];
    r.m[8] = rot[2][0];
    r.m[9] = rot[2][1];
    r.m[10] = rot[2][2];
    r.m[3] = 0.0f;
    r.m[7] = 0.0f;
    r.m[11] = 0.0f;
    r.m[12] = 0.0f;
    r.m[13] = 0.0f;
    r.m[14] = 0.0f;
    r.m[15] = 1.0f;
    return r;
}
