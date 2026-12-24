#pragma once

// Names, layouts and comments in this file: (checked #1412)

#include "types.h"

// A 2D point: x and y hold floats, copied here as words.
struct UnkPoint_ovb0229 {
    u32 x;
    u32 y;
    UnkPoint_ovb0229(const UnkPoint_ovb0229& other) : x(other.x), y(other.y) {}
};
