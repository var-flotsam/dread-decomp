#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkNavMeshCell.h"
#include "game/UnkTU367.h"
#include "types.h"

// A cell of the array at +0x290 of CNavMesh (0x70 bytes), destroyed by fn_71002af6a0.
// UnkNavMeshCell_0x70 (game/navmesh/UnkNavMeshCell_0x70.h) is the same element, without the destructor.
struct UnkElement_71002af6a0 {
    UnkNavMeshCell cell;
    u8 pad[0x70 - sizeof(UnkNavMeshCell)];

    ~UnkElement_71002af6a0() { fn_71002af6a0(&cell); }
};
static_assert(sizeof(UnkElement_71002af6a0) == 0x70, "UnkElement_71002af6a0 layout");
