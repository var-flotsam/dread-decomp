#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game_s2/WeakHandle.h"
#include "types.h"

struct UnkGuiRootDrag {
    u8 pad_0x0[0x242];
    bool dragging;       // 0x242
    u8 pad_0x243;
    f32 offset_x;        // 0x244
    f32 offset_y;        // 0x248
    u8 pad_0x24c[0x14];
    WeakHandle* dragged;  // 0x260
};
static_assert(__builtin_offsetof(UnkGuiRootDrag, dragged) == 0x260, "UnkGuiRootDrag placeholder layout");
