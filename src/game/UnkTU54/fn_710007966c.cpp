// Unit 54: the rotation matrix about an axis (normalised here) by an angle in radians.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>

#include "game/UnkTU54.h"
#include "types.h"

// The vector scaled to unit length (kept finite for a zero vector).
static inline base::math::Vector3 Normalized(const base::math::Vector3& v) {
    f32 inv = 1.0f / (sqrtf(v.x * v.x + v.y * v.y + v.z * v.z) + 0.0001f);
    return base::math::Vector3(v.x * inv, v.y * inv, inv * v.z);
}

base::math::Matrix44 fn_710007966c(const void* value, f32 angle) {
    base::math::Vector3 axis = Normalized(*static_cast<const base::math::Vector3*>(value));
    f32 x = axis.x;
    f32 y = axis.y;
    f32 z = axis.z;
    f32 c = cosf(angle);
    f32 s = sinf(angle);
    f32 t = 1.0f - c;
    base::math::Matrix44 r = {};
    r.m[0] = c + x * x * t;
    r.m[1] = x * y * t - z * s;
    r.m[2] = x * z * t + y * s;
    r.m[4] = x * y * t + z * s;
    r.m[5] = c + y * y * t;
    r.m[6] = y * z * t - x * s;
    r.m[8] = x * z * t - y * s;
    r.m[9] = y * z * t + x * s;
    r.m[10] = c + z * z * t;
    r.m[15] = 1.0f;
    return r;
}
