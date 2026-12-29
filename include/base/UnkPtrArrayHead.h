#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

// The first two members of an array of pointers: the pointers and how many there are.
struct UnkPtrArrayHead {
    void** data;
    u32 count;
};
