#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

struct UnkRound_ldca508 {
    u8 pad_0x0[8];
    f32 field_0x8;
    f32 field_0xc;
    f32 field_0x10;
    f32 field_0x14;
    f32 field_0x18;
};

struct UnkRushTunable_ldca508 {
    u8 pad_0x0[0x98];
    UnkRound_ldca508 later_rounds;  // 0x98
};
