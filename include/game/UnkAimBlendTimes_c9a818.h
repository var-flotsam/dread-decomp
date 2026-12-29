#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

struct UnkAimBlendTimes_c9a818 {
    u8 pad_0x0[0x24];
    f32 aim;          // 0x24
    f32 from_recoil;  // 0x28
    f32 to_aim;       // 0x2c
    f32 to_default;   // 0x30
};
