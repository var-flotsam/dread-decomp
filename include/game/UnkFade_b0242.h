#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkFadeColor_b0242.h"
#include "types.h"

struct WeakHandle;

struct UnkFade_b0242 {
    void** vtable;
    bool field_0x8;
    u8 pad_0x9[0x3];
    UnkFadeColor_b0242 field_0xc;
    UnkFadeColor_b0242 field_0x1c;
    f32 field_0x2c;
    f32 field_0x30;
    u8 pad_0x34[0x4];
    WeakHandle* field_0x38;
};
static_assert(sizeof(UnkFade_b0242) == 0x40, "layout");
static_assert(__builtin_offsetof(UnkFade_b0242, field_0x1c) == 0x1c, "layout");
static_assert(__builtin_offsetof(UnkFade_b0242, field_0x38) == 0x38, "layout");
