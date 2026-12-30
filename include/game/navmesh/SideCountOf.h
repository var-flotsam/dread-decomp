#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/navmesh/UnkNavMeshCell_0x70.h"
#include "types.h"

// The number of sides of a cell: the low byte of the word at +0x10.
inline u8 SideCountOf(const UnkNavMeshCell_0x70* cell) {
    return *reinterpret_cast<const u32*>(cell->unk_0x0 + 0x10);
}
