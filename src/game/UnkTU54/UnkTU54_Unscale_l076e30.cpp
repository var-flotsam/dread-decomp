// Unit 54: a matrix with its translation cleared and its rotation columns scaled to unit length
// (a zero-length column is left as it is).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>

#include "base/math/Matrix44.h"
#include "base/math/CVectorOps.h"
#include "types.h"

using base::math::CVector3D;

static inline base::math::Matrix44 Scaling(f32 x, f32 y, f32 z) {
    base::math::Matrix44 s;
    for (int i = 0; i < 16; i++) s.m[i] = 0.0f;
    s.m[15] = 1.0f;
    s.m[0] = x;
    s.m[5] = y;
    s.m[10] = z;
    return s;
}

static inline f32 Inverse(f32 len) {
    return len == 0.0f ? 1.0f : 1.0f / len;
}

base::math::Matrix44 fn_7100076e30(const base::math::Matrix44& src) {
    const f32* m = src.m;
    f32 lx = Length(CVector3D{m[0], m[4], m[8]});
    f32 ly = Length(CVector3D{m[1], m[5], m[9]});
    f32 lz = Length(CVector3D{m[2], m[6], m[10]});
    base::math::Matrix44 result;
    base::math::CopyMatrix(&result, src);
    result.m[3] = 0.0f;
    result.m[7] = 0.0f;
    result.m[11] = 0.0f;
    base::math::CopyMatrix(&result, fn_71000127c8(Scaling(Inverse(lx), Inverse(ly), Inverse(lz)), result));
    return result;
}
