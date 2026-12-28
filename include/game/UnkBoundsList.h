#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

struct UnkBoundsItem;

struct UnkBoundsList {
    u8 unk_0x0[0x34];
    u32 count;
    UnkBoundsItem* items;
};
