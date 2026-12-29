#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

struct UnkGfxFrameSource {
    u8 unk_0x0[0x2c];
    f32 field_0x2c;
    f32 field_0x30;
    u8 pad_0x34[0xc];
    f32 field_0x40;
};
static_assert(__builtin_offsetof(UnkGfxFrameSource, field_0x40) == 0x40, "UnkGfxFrameSource placeholder layout");
