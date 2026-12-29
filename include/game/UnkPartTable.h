#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

struct UnkSlotRecord252;

struct UnkPartTable {
    u8 pad_0x0[0x2c];
    u32 count;                // 0x2c
    u8 pad_0x30[0x18];
    UnkSlotRecord252** parts;     // 0x48
};
