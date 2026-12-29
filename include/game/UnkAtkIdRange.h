#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

struct UnkAtkIdRange {
    u32 first;
    u32 last;
    u64 field_0x8;

    UnkAtkIdRange() : first(0xffffffff), last(0xffffffff), field_0x8(0) {}
};
