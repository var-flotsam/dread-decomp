#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkTunableEntry_b0235.h"

struct UnkTunableObjects_b0235 {
    UnkTunableEntry_b0235** objects;
    u8 pad_0x8[8];
    u32 count;  // 0x10
};
