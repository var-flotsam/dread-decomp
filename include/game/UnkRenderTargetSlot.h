#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

// What fn_710015f810 fills in (a pointer to a UnkGfxTexture, null when it makes none), then two words and a bool.
struct UnkRenderTargetSlot {
    u64 field_0x0;
    u32 field_0x8;
    u32 field_0xc;
    bool field_0x10;
};
static_assert(sizeof(UnkRenderTargetSlot) == 0x18, "UnkRenderTargetSlot placeholder layout");
