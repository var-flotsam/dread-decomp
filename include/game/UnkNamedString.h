#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

struct UnkNamedString {
    u8 unk_0x0[0x10];
    const char* text;
    u8 unk_0x18[0x2c];
    u32 uses;
};
