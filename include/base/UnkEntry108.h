#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

struct UnkEntry108 {
    u32 field_0x0;
    u32 field_0x4;
    u32 field_0x8;
};

struct UnkEntryArray108 {
    UnkEntry108* data;
    u32 count;  // 0x8
};
