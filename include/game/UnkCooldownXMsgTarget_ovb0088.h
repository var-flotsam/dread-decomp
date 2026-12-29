#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

struct UnkEntityState;

struct UnkCooldownXMsgTarget_ovb0088 {
    u8 pad_0x0[0x10];
    UnkEntityState* state;  // 0x10
};
