#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

struct UnkGroundPlayerSlot_b52;
struct UnkGroundPlayerState_b52;

struct UnkGroundPlayer_b52 {
    u8 unk_0x0[0x128];
    UnkGroundPlayerSlot_b52* field_0x128;
    u8 unk_0x130[0x24];
    f32 dir_x;  // 0x154
    f32 dir_y;
    f32 dir_z;
    u8 unk_0x160[0x2d08 - 0x160];
    UnkGroundPlayerState_b52* state;  // 0x2d08
};
