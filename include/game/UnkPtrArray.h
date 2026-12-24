#pragma once

// UnkPtrArray: one definition for the 2 sources that each wrote it out.
// Inferred names, layouts and comments are unchecked unless marked.
#include "types.h"

// As src/game_s1/fn_71001fcd4c.cpp lays them out.
struct UnkItem {
    s32 id;
};

struct UnkPtrArray {
    UnkItem** data;
    u32 count;
};
