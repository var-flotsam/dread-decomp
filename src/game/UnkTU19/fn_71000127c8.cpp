// Unit 19: the 4x4 matrix product a * b (row-major), accumulated element by element into a zeroed
// result.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/Matrix44.h"
#include "types.h"

// NON_MATCHING(functional): Operations differ from the original; behaves the same on every input tools/equiv_test.py --any-kind tried, with full coverage. Owes a match.
base::math::Matrix44 fn_71000127c8(const base::math::Matrix44& a, const base::math::Matrix44& b) {
    base::math::Matrix44 r = {};
    for (s32 row = 0; row < 4; ++row)
        for (s32 col = 0; col < 4; ++col)
            for (s32 k = 0; k < 4; ++k)
                r.m[row * 4 + col] += a.m[row * 4 + k] * b.m[k * 4 + col];
    return r;
}
