// Unit 54: the transpose of a 4x4 matrix, returned through x8.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <utility>

#include "base/math/Matrix44.h"
#include "types.h"

base::math::Matrix44 fn_71000782c4(const base::math::Matrix44* src) {
    base::math::Matrix44 r;
    base::math::CopyMatrix(&r, *src);
    std::swap(r.m[1], r.m[4]);
    std::swap(r.m[2], r.m[8]);
    std::swap(r.m[3], r.m[12]);
    std::swap(r.m[6], r.m[9]);
    std::swap(r.m[7], r.m[13]);
    std::swap(r.m[11], r.m[14]);
    return r;
}
