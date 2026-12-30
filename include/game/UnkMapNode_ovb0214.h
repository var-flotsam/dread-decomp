#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "types.h"

struct UnkMapNode_ovb0214 {
    base::global::CStrId key;
    u8 value[0x30];  // an UnkMapValue_b0213
    UnkMapNode_ovb0214* next;
};
