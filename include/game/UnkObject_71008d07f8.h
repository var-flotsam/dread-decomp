#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

struct UnkEntityWithSound;

struct UnkObject_71008d07f8 {
    u8 pad_0x0[0x30];
    UnkEntityWithSound* field_0x30;
    u8 pad_0x38[0x654 - 0x38];
    s32 field_0x654;
    s32 field_0x658;
};
