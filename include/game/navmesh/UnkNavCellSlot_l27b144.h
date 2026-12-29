#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkNavMeshCell.h"
#include "types.h"

// A cell record of the mesh's array at +0x290 (0x70 bytes).
struct UnkNavCellSlot_l27b144 {
    UnkNavMeshCell cell;
    u8 pad_0x68[0x8];
};
static_assert(sizeof(UnkNavCellSlot_l27b144) == 0x70, "UnkNavCellSlot_l27b144 size");
