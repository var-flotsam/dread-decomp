#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

struct UnkRecord58;

struct UnkRecordArray {
    u8 unk_0x0[0x8];
    UnkRecord58* data;
    u32 count;
};
