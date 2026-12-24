// Inferred names, layouts and comments are unchecked unless marked.
#pragma once

#include "types.h"

struct UnkNavMeshPoint_b0252 {
    u16 cell;  // 0xffff for none
    u8 side;   // 0xff for none
    u8 pad_0x3;
    f32 x;  // 0x4
    f32 y;  // 0x8
};
