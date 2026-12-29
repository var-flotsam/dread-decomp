#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/CVector.h"

// The segment a collision query takes: its two ends and the vector between them, stored one by one.
// UnkHitSegmentDelta2D (game/UnkHitSegmentDelta2D.h) builds the same from vectors.
struct UnkHitSegment2D {
    base::math::CVector2D start;
    base::math::CVector2D end;
    base::math::CVector2D delta;

    UnkHitSegment2D(const base::math::CVector2D& s, const base::math::CVector2D& e) {
        start.x = s.x;
        start.y = s.y;
        end.x = e.x;
        end.y = e.y;
        delta.x = e.x - s.x;
        delta.y = e.y - s.y;
    }
};
