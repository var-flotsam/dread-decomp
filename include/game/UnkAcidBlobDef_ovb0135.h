#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

struct UnkAcidBlobDef_ovb0135 {
    u8 pad_0x0[0x11a];
    bool follow;  // 0x11a
    u8 pad_0x11b;
    f32 follow_scale;  // 0x11c
    u8 pad_0x120[0x14];
    f32 spin;  // 0x134
};
