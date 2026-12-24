#pragma once

// Names, layouts and comments in this file: (checked #1411)

#include "types.h"

// A 64-bit key passed as an object: the one at +0x40 of a playing action (fn_7101177be0; fn_710050816c
// compares it with the hashes of names like "patrol" and "chase"), or a bone mask's (CSamusAimAction).
struct UnkId64 {
    u64 value;
};
