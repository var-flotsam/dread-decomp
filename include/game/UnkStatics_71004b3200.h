#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkStaticInitIds.h"
#include "types.h"

// A unit's statics as its static initialiser sees them: the header ids, then, at 0x38, 0x170, 0x2a8 and 0x3e0, the
// starts of four objects it passes to fn_710009ec00.
struct UnkStatics_71004b3200 {
    unk_static_init::HeaderIds ids;
    u8 pad_0x18[0x20];
    u8 field_0x38[8];
    u8 pad_0x40[0x130];
    u8 field_0x170[8];
    u8 pad_0x178[0x130];
    u8 field_0x2a8[8];
    u8 pad_0x2b0[0x130];
    u8 field_0x3e0[8];
};
static_assert(sizeof(UnkStatics_71004b3200) == 0x3e8, "UnkStatics_71004b3200 layout");
