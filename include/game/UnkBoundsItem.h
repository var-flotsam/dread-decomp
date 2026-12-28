#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

struct UnkBoundsNode;

struct UnkBoundsItem {
    UnkBoundsNode* node;
    u8 unk_0x8[0x18];
};
