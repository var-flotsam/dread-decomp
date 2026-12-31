// Unit 19: the 4x4 matrix product a * b (row-major), accumulated element by element into a zeroed
// result.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/Matrix44.h"
#include "types.h"

base::math::Matrix44 fn_71000127c8(const base::math::Matrix44& a, const base::math::Matrix44& b) {
    base::math::Matrix44 r = {};
    for (s32 row = 0; row < 4; ++row) {
        for (s32 col = 0; col < 4; ++col) {
            r.m[row * 4 + col] += a.m[row * 4 + 0] * b.m[0 * 4 + col];
            r.m[row * 4 + col] += a.m[row * 4 + 1] * b.m[1 * 4 + col];
            r.m[row * 4 + col] += a.m[row * 4 + 2] * b.m[2 * 4 + col];
            r.m[row * 4 + col] += a.m[row * 4 + 3] * b.m[3 * 4 + col];
        }
    }
    return r;
}
