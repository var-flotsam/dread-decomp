// A translation matrix: the 4x4 identity with (x, y, z) in elements [3], [7] and [11]. The scale
// matrix counterpart is fn_7100079138. Called by fn_7100aa5e84 and fn_7100aa6a2c.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.

#include <math.h>

#include "base/math/Matrix44.h"
#include "base/math/UnkSegment2D.h"
#include "game/UnkMatrix44_7100078c9c.h"
#include "game/UnkTU54.h"
#include "game/UnkXformNode.h"
#include "types.h"

UnkMatrix44_7100078c9c fn_7100078c9c(f32 x, f32 y, f32 z) {
    UnkMatrix44_7100078c9c r = {};
    r.m[5] = 1.0f;
    r.m[10] = 1.0f;
    r.m[15] = 1.0f;
    r.m[0] = 1.0f;
    r.m[3] = x;
    r.m[7] = y;
    r.m[11] = z;
    return r;
}

base::math::Vector3 RotateVec3ByAngles(const base::math::Vector3& v, const base::math::Vector3& angles) {
    return TransformDirectionByMatrix3x3(fn_7100078fc8(angles), v);
}

// The same translation matrix from a vector (its three components read first).
UnkMatrix44_7100078c9c BuildTranslationMatrixFromVec3(const base::math::Vector3& t) {
    f32 x = t.x;
    f32 y = t.y;
    f32 z = t.z;
    UnkMatrix44_7100078c9c r = {};
    r.m[5] = 1.0f;
    r.m[10] = 1.0f;
    r.m[15] = 1.0f;
    r.m[0] = 1.0f;
    r.m[3] = x;
    r.m[7] = y;
    r.m[11] = z;
    return r;
}

// The rotation about z by `angle` (radians): the 4x4 identity with cos and sin in the upper-left
// 2x2 block.
base::math::Matrix44 MakeRotationMatrixZ(f32 angle) {
    f32 s = sinf(angle);
    f32 c = cosf(angle);
    base::math::Matrix44 r = {};
    r.m[10] = 1.0f;
    r.m[15] = 1.0f;
    r.m[0] = c;
    r.m[1] = -s;
    r.m[4] = s;
    r.m[5] = c;
    return r;
}

// `v` turned by `angle` (radians) in the plane.
UnkVec2Result RotateVec2ByAngle(const UnkVec2Result& v, f32 angle) {
    f32 s = sinf(angle);
    f32 c = cosf(angle);
    return UnkVec2Result(c * v.x - s * v.y, s * v.x + c * v.y);
}


// The rotation angles that turn the z axis to `dir`: the yaw about y, the pitch about x, no roll.
base::math::Vector3 fn_710007a7f0(const base::math::Vector3& dir) {
    base::math::Vector3 r;
    r.z = 0.0f;
    r.y = atan2f(dir.x, dir.z);
    r.x = atan2f(-dir.y, sqrtf(dir.x * dir.x + dir.z * dir.z));
    return r;
}

// `v` turned by `angle` (radians) about z, its z kept.
base::math::Vector3 RotateVec3AboutZ(const base::math::Vector3& v, f32 angle) {
    f32 s = sinf(angle);
    f32 c = cosf(angle);
    f32 x = v.x;
    f32 y = v.y;
    base::math::Vector3 r;
    r.z = v.z;
    r.x = c * x - s * y;
    r.y = s * x + c * y;
    return r;
}
