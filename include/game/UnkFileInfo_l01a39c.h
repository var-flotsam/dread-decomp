#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

struct UnkFileInfo_l01a39c {
    bool found = false;
    u32 flags = 0;  // 0x4
    u64 field_0x8;
    u64 field_0x10;
    s64 time;  // 0x18
};
