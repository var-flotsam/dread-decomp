#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

struct UnkAtkEntry {
    u16 id;  // 0x0
    u16 pad_0x2;
    s32 offset;  // 0x4
    u32 field_0x8;
};
