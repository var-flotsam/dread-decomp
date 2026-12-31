#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

struct UnkCopiedRailNode;

struct UnkRecordArray {
    u8 unk_0x0[0x8];
    UnkCopiedRailNode* data;
    u32 count;
};
