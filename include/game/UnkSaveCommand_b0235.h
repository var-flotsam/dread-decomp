#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

struct UnkSaveTarget_b0235;

struct UnkSaveCommand_b0235 {
    u32 kind;  // 0x0
    u8 flag;   // 0x4
    u8 pad_0x5[0xb];
    UnkSaveTarget_b0235* target;  // 0x10
};
