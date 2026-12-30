#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

// An element of the array of 17 at +0x18 of the object fn_7100e0f89c takes.
struct UnkElement_7100e0f89c {
    u64 field_0x0;
    u64 field_0x8;
    s32 field_0x10;
    s32 pad_0x14;
};
static_assert(sizeof(UnkElement_7100e0f89c) == 0x18, "UnkElement_7100e0f89c layout");
