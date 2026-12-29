#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/DeferredSet.h"
#include "types.h"

struct UnkSubAreaListenerSets {
    u8 pad_0x0[0x8];
    base::DeferredSet<void> field_0x8;
    base::DeferredSet<void> field_0x88;
};
static_assert(__builtin_offsetof(UnkSubAreaListenerSets, field_0x88) == 0x88, "UnkSubAreaListenerSets layout");
