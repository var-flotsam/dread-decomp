#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

struct UnkShakernautOwner_l6a5258;

struct UnkShakernautShockAttack_l6a5258 {
    void** vtable;
    UnkShakernautOwner_l6a5258* owner;  // 0x8
    u8 pad_0x10[0x30 - 0x10];
    u32 state;  // 0x30
    s32 field_0x34;
};
