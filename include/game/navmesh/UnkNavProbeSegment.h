#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/UnkPlainPoint2D.h"
#include "types.h"

// The segment probed on the navigation mesh (fn_7100ebfa7c takes it as a UnkSweep2D): its two ends and the
// vector between them.
struct UnkNavProbeSegment {
    UnkPlainPoint2D start;
    UnkPlainPoint2D end;
    UnkPlainPoint2D delta;
    UnkNavProbeSegment(const UnkPlainPoint2D& s, const UnkPlainPoint2D& e)
        : start(s), end(e), delta(e.x - s.x, e.y - s.y) {}
};
