// Unit 54: builds the rotation matrix about a unit axis by an angle.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>

#include "base/math/Matrix44.h"
#include "base/math/CVector.h"
#include "types.h"

using base::math::CVector3D;

void fn_7100079584(const CVector3D* axis, f32 angle, base::math::Matrix44* out) {
    f32 s = sinf(angle);
    f32 c = cosf(angle);
    for (int i = 0; i < 16; i++) out->m[i] = 0.0f;
    f32 t = 1.0f - c;
    f32 x = axis->x, y = axis->y, z = axis->z;
    f32 sx = s * x;
    f32 sy = s * y;
    f32 sz = s * z;
    out->m[0] = c + x * (t * x);
    out->m[1] = x * (t * y) - sz;
    out->m[2] = sy + x * (t * z);
    out->m[4] = y * (t * x) + sz;
    out->m[5] = c + y * (t * y);
    out->m[6] = y * (t * z) - sx;
    out->m[8] = (t * x) * z - sy;
    out->m[9] = sx + z * (t * y);
    out->m[10] = c + z * (t * z);
    out->m[15] = 1.0f;
}
