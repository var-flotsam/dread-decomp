#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/DeferredSet.h"
#include "types.h"

struct UnkSubAreaCallbackSets {
    u8 pad_0x0[0x9e0];
    base::DeferredSet<void> field_0x9e0;
    base::DeferredSet<void> field_0xa60;
};
static_assert(__builtin_offsetof(UnkSubAreaCallbackSets, field_0xa60) == 0xa60, "UnkSubAreaCallbackSets layout");
