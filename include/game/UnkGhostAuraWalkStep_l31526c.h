#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/UnkSegment2D.h"
#include "types.h"

struct UnkGhostAuraWalk_l31526c;

// The callback's captures, all by reference.
struct UnkGhostAuraWalkStep_l31526c {
    UnkGhostAuraWalk_l31526c** walk;
    UnkVec2Result* position;
    f32* remaining;
    u8* forward;  // 0: the walk goes to the sides' start points; otherwise to their end points
    f32* max_distance;
};
