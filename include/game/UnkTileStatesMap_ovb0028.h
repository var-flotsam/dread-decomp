#pragma once

// UnkTileStatesMap_ovb0028: one definition for the 2 sources that each wrote it out.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "game/UnkTileElem_ovb0028.h"
#include "types.h"

using UnkTileElemVector_ovb0028 = base::global::CRntVector<UnkTileElem_ovb0028>;

struct UnkTileStatesMap_ovb0028 {
    UnkTileElemVector_ovb0028* values;  // 0x0
    base::global::CStrId* keys;                       // 0x8
    u32 count;                          // 0x10
    u32 capacity;                       // 0x14
    u32 step;                           // 0x18
    u32 flags;                          // 0x1c
    base::IAllocator* allocator;      // 0x20
};
