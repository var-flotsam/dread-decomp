#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/reflection.h"

struct UnkSubareaEvent_ovb0139 {
    void** vtable;
    u8 pad_0x8[0x8];
    CStrId setup;      // 0x10
    bool all;          // 0x18
    bool bits[9];      // 0x19
};
