#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/CountedRef.h"
#include "types.h"

struct UnkBaseTriggerRef {
    void** vtable;
    u8 source[0x30 - 0x8];
    s32 state;
    u8 pad_0xa04[4];
    base::CountedRef handle;
};
