#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkNavMeshCell.h"
#include "types.h"

// An element of the mesh's array of cells (UnkNavCellSlot_l27b144.h is another view of it).
struct UnkPaddedNavMeshCell {
    UnkNavMeshCell cell;
    u8 pad[0x70 - sizeof(UnkNavMeshCell)];
};
static_assert(sizeof(UnkPaddedNavMeshCell) == 0x70, "UnkPaddedNavMeshCell layout");
