#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"
#include "game/UnkRecord_b218.h"

// The records follow a 4-byte count, so they are only 4-aligned.
#pragma pack(push, 4)

struct UnkRecordList_b218 {
    u32 count;
    UnkRecord_b218 items[16];
};

#pragma pack(pop)
