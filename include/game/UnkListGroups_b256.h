#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkListGroup_b256.h"

struct UnkListGroups_b256 {
    u8 pad_0x0[0x10];
    u32 count;                // 0x10
    UnkListGroup_b256* head;  // 0x18
};
