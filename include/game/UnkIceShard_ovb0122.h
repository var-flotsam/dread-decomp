#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkIceVec3_ovb0122.h"

struct UnkIceShard_ovb0122 {
    u32 kind;      // 0x0
    f32 pos_x;     // 0x4
    f32 pos_y;     // 0x8
    f32 pos_z;     // 0xc
    UnkIceVec3_ovb0122 dir;  // 0x10
    f32 size_a;    // 0x1c
    f32 size_b;    // 0x20
    f32 field_0x24;
    f32 field_0x28;
    f32 field_0x2c;
    f32 field_0x30;
    f32 field_0x34;
    f32 field_0x38;
    f32 field_0x3c;
    f32 field_0x40;
    f32 field_0x44;
    f32 angle;     // 0x48
    f32 field_0x4c;
};
