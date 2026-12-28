#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

struct UnkAirGrab_l989278 {
    u8 pad_0x0[0x134];
    s32 state;  // 0x134
    u8 pad_0x138[0x178 - 0x138];
    bool active;  // 0x178
};
