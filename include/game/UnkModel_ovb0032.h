#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

struct UnkModelSlots_ovb0032;

struct UnkModel_ovb0032 {
    u8 pad_0x0[0x8];
    u8 item[0x130];  // 0x8
    UnkModelSlots_ovb0032* slots;  // 0x138
};
