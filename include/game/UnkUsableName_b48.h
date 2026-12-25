#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

// The id fn_7100de9bf8 gives, as this caller sees its data.
struct UnkUsableName_b48 {
    u8 pad_0x0[0x10];
    u8 name[0x34];
    union {
        u32 uses;
    };
};
