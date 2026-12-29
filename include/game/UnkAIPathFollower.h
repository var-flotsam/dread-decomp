#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

struct UnkAIPathFollower {
    u8 pad_0x0[0x8];
    u32 count;
    u8 pad_0xc[0x20];
    u8 flag;

    bool IsReady() const { return count != (u32)((count != 0) & !flag); }
};
