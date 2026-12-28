#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkU64P_b0237.h"

// The list handed to fn_71001cdba4: a count, packed 8-byte entries and a trailing pointer.
struct UnkBindList_b0237 {
    u32 count;
    UnkU64P_b0237 items[16];
    void* tail;
};
