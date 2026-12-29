#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkTU365.h"
#include "game/UnkVec2_ovb0229.h"
#include "types.h"

// Points in order along a direction, each once: fn_71002a5e50 inserts one, with its key along the direction from
// the origin.
struct UnkProjection_l2a5e50 {
    UnkPoints_ovb0229* points;   // 0x0
    UnkKeys_ovb0229* keys;       // 0x8
    UnkVec2_ovb0229* direction;  // 0x10
    UnkVec2_ovb0229* origin;     // 0x18
};
