#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

struct UnkSettings_1441 {
    u8 pad_0x0[0x69];
    bool enabled;  // 0x69
    u8 pad_0x6a[0x134 - 0x6a];
    bool has_distance;  // 0x134
    u8 pad_0x135[3];
    f32 distance;  // 0x138
    u8 pad_0x13c[0x1ac - 0x13c];
    f32 field_0x1ac;
};
static_assert(__builtin_offsetof(UnkSettings_1441, field_0x1ac) == 0x1ac, "layout");
