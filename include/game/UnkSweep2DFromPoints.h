#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/UnkSegment2D.h"
#include "game/UnkSweep2D.h"

// The sweep from `start` to `end`, with its delta (end - start). UnkNavProbeSegment (game/navmesh/UnkNavProbeSegment.h)
// and UnkSegment_7100ebfa7c (game/UnkSegment_7100ebfa7c.h) are other views of a sweep, with constructors that do the
// same.
static inline UnkSweep2D UnkSweep2DFromPoints(const UnkVec2Result& start, const UnkVec2Result& end) {
    return {{start.x, start.y}, {end.x, end.y}, {end.x - start.x, end.y - start.y}};
}
