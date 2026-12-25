#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

struct UnkBoundObj {
    u8 unk_0x0[0xc8];
    void* field_0xc8;  // the functor attached to it
};
