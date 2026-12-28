#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

struct UnkPolyPoint108 {
    f32 x, y, z;
};

struct UnkPolygon108 {
    UnkPolyPoint108* points;
    u32 count;  // 0x8
    u8 pad_0xc[0x20];
    u8 open;  // 0x2c

    u32 EdgeCount() const { return count - ((open == 0) & (count != 0)); }
};
