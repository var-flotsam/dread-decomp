#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

// The 0x14 bytes at +0x1d0 and +0x218 of the object fn_71009a610c constructs.
struct UnkBlock_71009a610c {
    u32 field_0x0;
    u32 field_0x4;
    u32 field_0x8;
    u32 field_0xc;
    f32 field_0x10 = -1.0f;
};
