#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/UnkSegment2D.h"
#include "types.h"

struct UnkSideWalk_l315658;

struct UnkSideWalkStep_l315658 {
    UnkSideWalk_l315658** walk;
    f32* remaining;
    UnkVec2Result* position;
    u8* reversed;  // not 0: the walk goes from the sides' end points to their start points
    f32* max_distance;
};
