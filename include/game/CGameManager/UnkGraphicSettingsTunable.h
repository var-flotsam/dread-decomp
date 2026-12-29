#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkTUProperty.h"
#include "types.h"

// The graphic settings tunable, as far as its default gamma.
struct UnkGraphicSettingsTunable : UnkTunable {
    u8 pad_0x8[0x1c];
    f32 gamma;  // 0x24
};
static_assert(__builtin_offsetof(UnkGraphicSettingsTunable, gamma) == 0x24, "layout");
