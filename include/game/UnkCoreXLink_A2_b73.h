#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

struct UnkCoreXLink_A2_b73 {
    u8 pad_0x0[0x8];
    void* context;
    void (*callback)();
};
