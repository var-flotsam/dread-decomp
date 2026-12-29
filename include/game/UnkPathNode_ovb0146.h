#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkPathSeg_ovb0146.h"

struct UnkPathNode_ovb0146 : UnkPathSeg_ovb0146 {
    UnkPathNode_ovb0146* next;  // 0x20
};
static_assert(sizeof(UnkPathNode_ovb0146) == 0x28, "UnkPathNode_ovb0146 layout");
