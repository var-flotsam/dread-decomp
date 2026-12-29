#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkLinkedList.h"
#include "game/UnkPathNode_ovb0146.h"
#include "types.h"

struct UnkPathList_ovb0146 {
    u8 pad_0x0[8];
    base::UnkLinkedList<UnkPathNode_ovb0146> body;  // 0x8
};
