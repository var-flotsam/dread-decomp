#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/CNavMeshItemStage/Array.h"
#include "types.h"

namespace navmesh_item_stage {

struct Item {
    u8 pad_0x0[0xc8];
    Array<u16> cells;
};

}  // namespace navmesh_item_stage
