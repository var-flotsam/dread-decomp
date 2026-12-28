// Wraps each component of an angle vector (radians) into (-pi, pi]: subtract the multiple of
// 2 pi below it, then step back one turn if the remainder is past pi.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkXformNode.h"
#include "types.h"

static inline f32 WrapAngle(f32 v) {
    const f32 two_pi = 6.2831855f;
    f32 a = v - __builtin_floorf(v / two_pi) * two_pi;
    if ((f64)a > 3.141592653589793)
        a += -two_pi;
    return a;
}

base::math::Vector3 WrapAngles3ToPi(const base::math::Vector3* v) {
    f32 x = WrapAngle(v->x);
    f32 y = WrapAngle(v->y);
    f32 z = WrapAngle(v->z);
    base::math::Vector3 r;
    r.x = x;
    r.y = y;
    r.z = z;
    return r;
}
