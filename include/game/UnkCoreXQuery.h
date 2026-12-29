#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game_s2/WeakHandle.h"
#include "types.h"

// What fn_710110c438 (game/UnkTU2702.h) returns: weak handles at +0x8 and a word.
struct UnkCoreXQuery_A2_b73 {
    u8 pad_0x0[0x8];
    WeakHandle** field_0x8;
    u32 field_0x10;
};
static_assert(sizeof(UnkCoreXQuery_A2_b73) == 0x18, "UnkCoreXQuery_A2_b73 layout");
