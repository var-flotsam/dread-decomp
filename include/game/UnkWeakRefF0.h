// Inferred names, layouts and comments are unchecked unless marked.
#pragma once

#include "game_s2/WeakHandle.h"

// Refers the reference at 0xf0 to `other`'s weak handle.
struct UnkWeakRefF0 {
    u8 unk_0x0[0xf0];
    WeakHandle* field_0xf0;
};
