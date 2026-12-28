#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

// A string id's data as the maps hash it: two words at +0x30.
struct UnkIdHashData_b0209 {
    u8 pad_0x0[0x30];
    u32 hash_a;
    u32 hash_b;
};
