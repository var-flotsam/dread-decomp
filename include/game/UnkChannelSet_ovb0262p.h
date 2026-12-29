#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

struct UnkChannelSet_ovb0262p {
    u8 pad_0x0[8];
    u32 flags;  // 0x8
    u8 channels[1];  // 0xc
};
