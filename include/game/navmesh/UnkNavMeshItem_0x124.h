#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkCountedArray.h"
#include "game/navmesh/UnkNavMeshItem.h"
#include "types.h"

// The entries of a mesh item (game/navmesh/UnkNavMeshItem.h).
struct UnkNavMeshItem_0x124 {
    u8 pad_0x0[0x124];
    base::UnkCountedArray<UnkNavMeshItemEntry, 8> entries;  // 0x124
};
static_assert(__builtin_offsetof(UnkNavMeshItem_0x124, entries) == __builtin_offsetof(UnkNavMeshItem, count),
              "UnkNavMeshItem_0x124 layout");
