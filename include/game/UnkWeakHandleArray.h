#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game_s2/WeakHandle.h"
#include "types.h"

// An array of weak handles and its count.
struct UnkWeakHandleArray {
    WeakHandle** data;
    u32 count;
};
