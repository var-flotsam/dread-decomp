#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkNavMeshHits.h"
#include "types.h"

// An UnkNavMeshHits (game/UnkNavMeshHits.h) with room for 16 hits after its count. UnkNavFixedArray
// (game/UnkTU356.h) is another array of that layout, without the constructor and the destructor.
struct UnkNavMeshHits16 {
    UnkNavMeshHits hits;
    u8 storage[0xc0];

    UnkNavMeshHits16() { hits.count = 0; }
    ~UnkNavMeshHits16() { hits.Clear(); }
};
static_assert(sizeof(UnkNavMeshHits16) == 0xc4, "UnkNavMeshHits16 layout");
