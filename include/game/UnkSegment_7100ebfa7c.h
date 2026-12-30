#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkMeshPlace_l54a3a8.h"
#include "types.h"

inline UnkPoint_l54a3a8 operator*(const UnkPoint_l54a3a8& v, f32 s) { return UnkPoint_l54a3a8(v.x * s, v.y * s); }

// What fn_7100ebfa7c takes as a UnkSweep2D: a start, an end and the difference (end - start).
// game/navmesh/UnkNavProbeSegment.h is the same with UnkPlainPoint2D points.
struct UnkSegment_7100ebfa7c {
    UnkPoint_l54a3a8 start;
    UnkPoint_l54a3a8 end;
    UnkPoint_l54a3a8 delta;

    UnkSegment_7100ebfa7c(const UnkPoint_l54a3a8& s, const UnkPoint_l54a3a8& e) : start(s), end(e), delta(e - s) {}
};
