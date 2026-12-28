#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

// As src/game/CSwarmControllerComponent/CSwarmControllerComponent_Entry_A5_b67.cpp defines it, with
// its destructor (fn_7100026f70).
struct UnkCounted_A5_b67 {
    u8 pad_0x0[0x54];
    s32 count;
};
