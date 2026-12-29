#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

// A flag set as the ability takes it: the bits, 8-byte aligned.
struct alignas(8) UnkCoolShinesparkMask_ovb0137 {
    u32 bits;
    u8 pad_0x4[0x4];
};
