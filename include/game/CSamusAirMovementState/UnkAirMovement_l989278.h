#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

struct UnkAirMovement_l989278 {
    u8 pad_0x0[0x1dc];
    f32 speed_y;  // 0x1dc
    u8 pad_0x1e0[0x7e4 - 0x1e0];
    bool field_0x7e4;
    u8 pad_0x7e5[0x2325 - 0x7e5];
    bool field_0x2325;
};
