#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

struct UnkCondition_b0235;

struct UnkConditionList_b0235 {
    u8 pad_0x0[0x10];
    UnkCondition_b0235* data;  // 0x10
    u32 count;                 // 0x18
};
