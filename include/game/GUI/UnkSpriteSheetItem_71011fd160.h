#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

struct UnkObject_71011fd160 {
    u8 pad_0x0[0x10];
    u32 width;   // 0x10
    u32 height;  // 0x14
};

// A view of GUI::CSpriteSheetItem, which +0x1a0 of GUI::CSpriteGrid (reflected/GUI/CSpriteGrid.h) points to.
struct UnkSpriteSheetItem_71011fd160 {
    u8 pad_0x0[0x10];
    f32 field_0x10;
    f32 field_0x14;
    UnkObject_71011fd160* field_0x18;  // 0x18
};
