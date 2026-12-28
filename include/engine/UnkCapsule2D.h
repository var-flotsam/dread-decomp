#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"
#include "base/math/UnkSegment2D.h"

// A capsule standing on the y axis: its centre, the half length of its straight part and its radius.
struct UnkCapsule2D {
    UnkVec2Result center;
    f32 half_height;
    f32 radius;
};
