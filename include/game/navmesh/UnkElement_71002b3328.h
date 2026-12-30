#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkTU372.h"
#include "types.h"

// An element (0x208 bytes) of the array at +0x3d8 of CNavMesh: a UnkNavMeshItem (game/navmesh/UnkNavMeshItem.h),
// destroyed by fn_71002b3328.
struct UnkElement_71002b3328 {
    u8 data[0x208];

    ~UnkElement_71002b3328() { fn_71002b3328(reinterpret_cast<UnkNavMeshItem*>(data)); }
};
