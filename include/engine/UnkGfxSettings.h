#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

// What fn_71001c9718 (src/engine/UnkGraphicsSystem.cpp) and fn_71002183e0 are given, or null. UnkRenderSetup
// (src/engine/HostArguments.cpp) is another view.
struct UnkGfxSettings {
    u32 width;
    u32 height;
    f32 field_0x8;  // copied to g_unk_7101a1e758
    bool field_0xc;
    u8 height_shift;
    bool field_0xe;
};
