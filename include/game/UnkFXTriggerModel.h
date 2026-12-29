#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

struct UnkResetOwner;

struct UnkFXTriggerModel {
    u8 pad_0x0[0x130];
    f32 field_0x130;
    u8 pad_0x134[0x18];
    bool field_0x14c;
    u8 pad_0x14d[3];
    UnkResetOwner* field_0x150;
};
static_assert(__builtin_offsetof(UnkFXTriggerModel, field_0x150) == 0x150, "UnkFXTriggerModel layout");
