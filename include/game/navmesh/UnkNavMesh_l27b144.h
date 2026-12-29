#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkNavVertex_l27b144.h"
#include "game/navmesh/UnkNavCellSlot_l27b144.h"
#include "types.h"

struct UnkNavTreeNode_l27b144;

struct UnkNavMesh_l27b144 {
    u8 pad_0x0[0x290];
    UnkNavCellSlot_l27b144* cells;  // +0x290
    u32 cell_count;                 // +0x298
    u8 pad_0x29c[0x1c];
    UnkNavVertex_l27b144* vertices;  // +0x2b8
    u8 pad_0x2c0[0x140];
    UnkNavTreeNode_l27b144* nodes;  // +0x400
    u32 node_count;                 // +0x408
};
static_assert(__builtin_offsetof(UnkNavMesh_l27b144, node_count) == 0x408, "UnkNavMesh_l27b144 layout");
