#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

// UnkNavMeshIdList<1024> (game/navmesh/UnkNavMeshIdList.h) with its ids in raw storage.
struct UnkRawNavMeshIdList {
    u32 count;
    u8 storage[1024 * sizeof(u16)];

    UnkRawNavMeshIdList() : count(0) {}
    ~UnkRawNavMeshIdList() { count = 0; }

    u16* begin() { return reinterpret_cast<u16*>(storage); }
    u16* end() { return begin() + count; }
};
