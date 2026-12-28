#pragma once

// UnkCallback_kr: one definition for the 3 sources that each wrote it out.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

struct UnkCallback_kr {
    void* object;
    void (*fn)();
};
