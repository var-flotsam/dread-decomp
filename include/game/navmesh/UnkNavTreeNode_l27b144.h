#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

// A node of the mesh's flattened box tree: a leaf (index < 0) or the index to skip to when the box misses.
struct UnkNavTreeNode_l27b144 {
    f32 min_x;
    f32 min_y;
    f32 max_x;
    f32 max_y;
    s32 index;
};
