#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

template <class Payload>
struct UnkVariantValueHolder {
    u8 pad_0x0[8];
    void* value;  // 0x8
    u8 pad_0x10[8];
    Payload payload;  // 0x18
};
