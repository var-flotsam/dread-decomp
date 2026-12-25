#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

// The area the item is placed in: its size at +0x14.
struct UnkGuiArea {
    u8 pad_0x0[0x14];
    f32 width;
    f32 height;
};
