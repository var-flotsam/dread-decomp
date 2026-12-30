#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/GUI/UnkSpriteSheetItem_71011fd160.h"
#include "types.h"

// Another view of GUI::CSpriteGrid (reflected/GUI/CSpriteGrid.h), with its grid size unsigned.
struct UnkSpriteGrid_ovb0043 {
    void** vtable;
    u8 pad_0x8[0x188];
    void* field_0x190;
    u8 pad_0x198[0x8];
    UnkSpriteSheetItem_71011fd160* field_0x1a0;
    u8 pad_0x1a8[0x2c];
    u32 GridSizeX;  // 0x1d4
    u32 GridSizeY;  // 0x1d8
};
