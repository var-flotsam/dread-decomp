#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkContactShape_ovb0048.h"
#include "types.h"

struct UnkContact_ovb0048 {
    UnkContactShape_ovb0048* shape;
    u8 pad_0x8[0x18];
    f32 normal_x, normal_y, normal_z;  // 0x20
};
