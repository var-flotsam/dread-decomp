// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>
#include "base/math/Matrix44.h"
#include "types.h"

// A rotation about the z axis by `angle` radians.
void MakeZRotationMatrix(f32 angle, base::math::Matrix44* out) {
    f32 s = sinf(angle);
    f32 c = cosf(angle);
    __builtin_memset(out, 0, sizeof(*out));
    out->m[0] = c;
    out->m[1] = -s;
    out->m[4] = s;
    out->m[5] = c;
    out->m[10] = 1.0f;
    out->m[15] = 1.0f;
}
