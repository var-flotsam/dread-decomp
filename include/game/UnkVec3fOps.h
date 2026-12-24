// Inferred names, layouts and comments are unchecked unless marked.
#pragma once

// The 3D vector operations of base/math/CVectorOps.h for base::math::Vector3 (game/UnkXformNode.h), in the
// same forms: plain inline (not static), reference parameters, each expression in the order the
// original evaluates it. base::math::Vector3 copies itself word by word and is returned in memory, so these
// return through x8 where the CVector3D ones return in s0-s2; the arithmetic is the same.
//
// Six sources in src/game_s1/ define a different struct of the same name (a member-wise float
// copy); they do not include this header.

#include <math.h>

#include "game/UnkXformNode.h"
#include "types.h"

inline base::math::Vector3 operator+(const base::math::Vector3& a, const base::math::Vector3& b) {
    return base::math::Vector3(a.x + b.x, a.y + b.y, a.z + b.z);
}

inline base::math::Vector3 operator-(const base::math::Vector3& a, const base::math::Vector3& b) {
    return base::math::Vector3(a.x - b.x, a.y - b.y, a.z - b.z);
}

inline base::math::Vector3 operator-(const base::math::Vector3& v) {
    return base::math::Vector3(-v.x, -v.y, -v.z);
}

inline base::math::Vector3 operator*(const base::math::Vector3& v, f32 s) {
    return base::math::Vector3(v.x * s, v.y * s, v.z * s);
}

inline f32 Dot(const base::math::Vector3& a, const base::math::Vector3& b) {
    return a.x * b.x + a.y * b.y + a.z * b.z;
}

inline f32 LengthSq(const base::math::Vector3& v) {
    return v.x * v.x + v.y * v.y + v.z * v.z;
}

inline f32 Length(const base::math::Vector3& v) {
    return sqrtf(LengthSq(v));
}

// The squared distance between two points.
inline f32 DistanceSq(const base::math::Vector3& a, const base::math::Vector3& b) {
    return (a.x - b.x) * (a.x - b.x) + (a.y - b.y) * (a.y - b.y) + (a.z - b.z) * (a.z - b.z);
}

// The distance between two points: the length of their difference.
inline f32 Distance(const base::math::Vector3& a, const base::math::Vector3& b) {
    return Length(a - b);
}

inline base::math::Vector3 Cross(const base::math::Vector3& a, const base::math::Vector3& b) {
    return base::math::Vector3(a.y * b.z - a.z * b.y, a.z * b.x - a.x * b.z, a.x * b.y - a.y * b.x);
}

// The engine's safe normalisation (base/math/CVectorOps.h): the reciprocal of the length plus a
// small epsilon.
inline f32 InvLengthEps(const base::math::Vector3& v) {
    return 1.0f / (Length(v) + 0.0001f);
}

inline base::math::Vector3 Normalized(const base::math::Vector3& v) {
    return v * InvLengthEps(v);
}
base::math::Vector3 fn_710007a320(const base::math::Vector3* v, f32 angle);
base::math::Vector3 RotateVec3AboutZ(const base::math::Vector3& v, f32 angle);
