#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkPbCounted_ovb0015.h"
#include "types.h"

struct UnkPbNode_ovb0015 {
    u8 pad_0x0[0x8];
    UnkPbCounted_ovb0015* object;  // 0x8
    UnkPbNode_ovb0015* next;       // 0x10
};
