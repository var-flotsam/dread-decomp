#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkStaticInitIds.h"
#include "types.h"

// A unit's statics as its static initialiser sees them: the header ids, then, at 0x20, the start of the type it
// registers with fn_710009ec00.
struct UnkHeaderStatics {
    unk_static_init::HeaderIds ids;
    u8 pad_0x18[0x8];
    u8 field_0x20[8];
};
static_assert(sizeof(UnkHeaderStatics) == 0x28, "UnkHeaderStatics layout");
