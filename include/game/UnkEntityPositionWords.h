#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

// An entity's position, read as raw words (game/UnkActor.h has the same three as floats).
struct UnkEntityPositionWords {
    u8 pad_0x0[0x44];
    u32 x;  // 0x44
    u8 pad_0x48[0xc];
    u32 y;  // 0x54
    u8 pad_0x58[0xc];
    u32 z;  // 0x64
};
static_assert(sizeof(UnkEntityPositionWords) == 0x68, "UnkEntityPositionWords layout");
