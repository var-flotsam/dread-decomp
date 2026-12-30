#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkFilePathArray.h"
#include "types.h"

// An element (0x50 bytes) of a UnkRecord50Array: a word, a UnkFilePathArray and the values after it.
struct UnkElement_7100ffd5e0 {
    u32 field_0x0;
    UnkFilePathArray field_0x8;
    u64 field_0x30;
    f32 field_0x38;
    f32 field_0x3c;
    u64 field_0x40;
    u32 field_0x48;
    bool field_0x4c;
};
static_assert(sizeof(UnkElement_7100ffd5e0) == 0x50, "UnkElement_7100ffd5e0 layout");
