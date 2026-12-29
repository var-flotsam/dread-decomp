#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

struct UnkValueTableOwner {
    u8 pad_0x0[0x78];
    char* table;
};
