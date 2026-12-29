#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkIdKindKey.h"
#include "types.h"

struct UnkPathSeg_ovb0146 {
    UnkIdKindKey key;
    f32 start[2];  // 0x4
    f32 end[2];    // 0xc
    f32 length;    // 0x14
    f32 dir[2];    // 0x18
};
