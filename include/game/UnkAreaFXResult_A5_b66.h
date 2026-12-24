// Inferred names, layouts and comments are unchecked unless marked.
#pragma once

#include "types.h"

// A point of the area effect, returned in memory.
struct UnkAreaFXResult_A5_b66 {
    f32 x;
    f32 y;

    UnkAreaFXResult_A5_b66(f32 x_, f32 y_) : x(x_), y(y_) {}
    UnkAreaFXResult_A5_b66(const UnkAreaFXResult_A5_b66& other) : x(other.x), y(other.y) {}
};
