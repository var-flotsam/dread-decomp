#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/DeferredSet.h"
#include "types.h"

struct UnkGuiObjectSub_0x118 {
    u8 pad_0x0[0x11];
    bool field_0x11;
    u8 pad_0x12[0x6];
    base::DeferredSet<void> field_0x18;
    base::DeferredSet<void> field_0x98;
};
static_assert(sizeof(UnkGuiObjectSub_0x118) == 0x118, "UnkGuiObjectSub_0x118 layout");
