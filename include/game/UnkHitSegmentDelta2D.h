#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/CVector.h"
#include "base/math/CVectorOps.h"

// The segment a collision query takes: its two ends and the vector between them, built from vectors.
// UnkHitSegment2D (game/UnkHitSegment2D.h) stores the same one by one.
struct UnkHitSegmentDelta2D {
    base::math::CVector2D start;
    base::math::CVector2D end;
    base::math::CVector2D delta;

    UnkHitSegmentDelta2D(const base::math::CVector2D& s, const base::math::CVector2D& e)
        : start(s), end(e), delta(e - s) {}
};
