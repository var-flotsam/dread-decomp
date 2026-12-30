// Unit 54: a rotation frame from a direction and an up vector: rows side, corrected up, direction.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>

#include "game/UnkMat4f.h"
#include "game/UnkTU54.h"
#include "types.h"

using base::math::Vector3;

inline Vector3 Cross_l079c60(const Vector3& a, const Vector3& b) {
    return Vector3(a.y * b.z - a.z * b.y, a.z * b.x - a.x * b.z, a.x * b.y - a.y * b.x);
}

inline Vector3 Normalized_l079c60(const Vector3& v) {
    f32 inv = 1.0f / (sqrtf(v.x * v.x + v.y * v.y + v.z * v.z) + 0.0001f);
    return Vector3(v.x * inv, v.y * inv, v.z * inv);
}

UnkMat4f fn_7100079c60(const Vector3* from, const Vector3* to) {
    const Vector3 side = Normalized_l079c60(Cross_l079c60(*to, *from));
    const Vector3 up = Normalized_l079c60(Cross_l079c60(*from, side));
    UnkMat4f r = {};
    r.m[3][3] = 1.0f;
    r.m[0][0] = side.x;
    r.m[1][0] = up.x;
    r.m[2][0] = from->x;
    r.m[0][1] = side.y;
    r.m[1][1] = up.y;
    r.m[2][1] = from->y;
    r.m[0][2] = side.z;
    r.m[1][2] = up.z;
    r.m[2][2] = from->z;
    return r;
}
