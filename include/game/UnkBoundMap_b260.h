#pragma once

// UnkBoundMap_b260: one definition for the 2 sources that each wrote it out.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkIdMap_b260.h"
#include "types.h"

struct UnkBoundMap_b260 {
    void* vtable;                   // 0x0
    base::global::CStrId name;                    // 0x8
    UnkIdMap_b260 map;              // 0x10
};
