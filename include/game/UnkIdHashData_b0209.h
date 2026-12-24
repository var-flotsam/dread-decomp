// Inferred names, layouts and comments are unchecked unless marked.
#pragma once

#include "types.h"

// A string id's data as the maps hash it: two words at +0x30.
struct UnkIdHashData_b0209 {
    u8 pad_0x0[0x30];
    u32 hash_a;
    u32 hash_b;
};
