#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkDrawRange_l1cfe44.h"
#include "types.h"

struct UnkShape_l1cfe44 {
    void* field_0x0;
    void* field_0x8;
    u8 pad_0x10[4];
    u32 range_count;               // 0x14
    UnkDrawRange_l1cfe44* ranges;  // 0x18
};
