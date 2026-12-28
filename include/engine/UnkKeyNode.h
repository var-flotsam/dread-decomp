#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

struct UnkKeyNode {
    u64 key;
    u8 field_0x8[0x18];
    UnkKeyNode* next;
};
