#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

// The three flag bytes of a queued sub-area request, after its id.
struct UnkSubAreaRequestFlags {
    u8 field_0x0;
    u8 field_0x1;
    u8 field_0x2;
};
