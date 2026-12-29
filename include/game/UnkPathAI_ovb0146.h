#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkPathList_ovb0146.h"
#include "game/UnkPathShape_ovb0146.h"
#include "types.h"

struct UnkPathAI_ovb0146 {
    u8 pad_0x0[0x1520];
    UnkPathList_ovb0146 list;  // 0x1520
    u8 pad_0x1550[0x1610 - 0x1550];
    UnkPathShape_ovb0146* shape;  // 0x1610
};
static_assert(__builtin_offsetof(UnkPathAI_ovb0146, shape) == 0x1610, "UnkPathAI_ovb0146 layout");
