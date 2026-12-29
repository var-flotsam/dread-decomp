#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

struct UnkSAlphaParam {
    u8 pad_0x0[8];
    u64 id;
    u8 pad_0x10[4];
    u32 words;
    u8 pad_0x18[0x18];
    void* data;

    // The size of the data in bytes, 0 when there is none.
    s32 Size() const { return data ? words * 4 : 0; }
};
