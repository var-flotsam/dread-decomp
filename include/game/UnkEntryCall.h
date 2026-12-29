#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkActionEntry_lc976e4.h"
#include "types.h"

struct UnkEntryCall {
    UnkActionEntry_lc976e4* entry;
    f32 priority;
    u64 field_0x10;
    u32 field_0x18;
};
