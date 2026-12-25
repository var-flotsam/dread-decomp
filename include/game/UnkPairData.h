#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkPairArrays.h"

struct UnkPairData {
    u8 pad_0x0[0xf0];
    base::UnkPairArrays arrays;
};
