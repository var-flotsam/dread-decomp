#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

struct UnkCooldownXMsgTarget_ovb0088;

struct UnkCooldownXMsgEntry_ovb0088 {
    u8 pad_0x0[0x30];
    UnkCooldownXMsgTarget_ovb0088* target;  // 0x30
    u8 pad_0x38[0x8];
};
