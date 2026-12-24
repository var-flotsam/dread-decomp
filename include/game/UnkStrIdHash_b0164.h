// Inferred names, layouts and comments are unchecked unless marked.
#pragma once

#include "types.h"

// A string id's pool hash (the u64 at +0x30 of its entry).
struct UnkStrIdHash_b0164 {
    u8 pad_0x0[0x30];
    u64 hash;
};
