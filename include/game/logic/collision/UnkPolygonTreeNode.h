#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

// A node of a polygon collection shape's box tree: its box and, at 0x10, where the walk goes on when the box
// misses (< 0 for a leaf, which is followed by the next node).
struct UnkPolygonTreeNode {
    f32 min_x, min_y;
    f32 max_x, max_y;
    s32 next;
};
static_assert(sizeof(UnkPolygonTreeNode) == 0x14, "UnkPolygonTreeNode layout");
