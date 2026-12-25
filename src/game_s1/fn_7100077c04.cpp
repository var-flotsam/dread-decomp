// A vector through the rotation part of a matrix (unit 54, the math helpers; fn_710007a400 in
// src/game_s1/fn_7100078c9c.cpp calls it).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/Matrix44.h"
#include "game/UnkXformNode.h"

// `v` through the upper-left 3x3 block of `m` (rows by the vector).
base::math::Vector3 TransformDirectionByMatrix3x3(const base::math::Matrix44& m, const base::math::Vector3& v) {
    base::math::Vector3 r;
    r.x = v.x * m.m[0] + v.y * m.m[1] + v.z * m.m[2];
    r.y = v.x * m.m[4] + v.y * m.m[5] + v.z * m.m[6];
    r.z = v.x * m.m[8] + v.y * m.m[9] + v.z * m.m[10];
    return r;
}
