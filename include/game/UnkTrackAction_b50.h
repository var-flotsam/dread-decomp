#pragma once

// The object fn_710070d8a8 starts and fn_710070d970 advances (unit 1134 of tools/tu_map.py).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.

#include "game/UnkStruct_71007142e8.h"
#include "types.h"

struct UnkTrackListener_b50;

struct UnkTrackAction_b50 {
    u8 pad_0x0[0x10];
    UnkTrackListener_b50* listener;
    u8 pad_0x18[0x20];
    UnkStruct_71007142e8 field_0x38;
    u32 field_0xa8;
    u8 pad_0xac[0xb4];
    f32 start_time;  // 0x160
};
static_assert(__builtin_offsetof(UnkTrackAction_b50, field_0xa8) == 0xa8, "UnkTrackAction_b50 layout");
