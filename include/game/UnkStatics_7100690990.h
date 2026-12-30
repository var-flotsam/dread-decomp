#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkStaticInitIds.h"
#include "types.h"

// A unit's statics as its static initialiser sees them: the header ids, two string ids, then, at 0x38 and 0x170, the
// starts of two objects it passes to fn_710009ec00.
struct UnkStatics_7100690990 {
    unk_static_init::HeaderIds ids;
    base::global::StrIdBase field_0x18;
    base::global::StrIdBase field_0x20;
    u8 pad_0x28[0x10];
    u8 field_0x38[8];
    u8 pad_0x40[0x130];
    u8 field_0x170[8];
};
static_assert(sizeof(UnkStatics_7100690990) == 0x178, "UnkStatics_7100690990 layout");
