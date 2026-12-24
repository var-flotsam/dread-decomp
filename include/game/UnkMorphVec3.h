// Inferred names, layouts and comments are unchecked unless marked.
#pragma once

#include "types.h"

// A 3D vector returned in memory (its user-provided copy keeps it out of registers).
struct UnkMorphVec3 {
    f32 x;
    f32 y;
    f32 z;

    UnkMorphVec3() {}
    UnkMorphVec3(const UnkMorphVec3& other) : x(other.x), y(other.y), z(other.z) {}
};
