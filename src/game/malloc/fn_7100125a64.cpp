// malloc unit: the unit direction of a sweep's delta, or zero when its two points coincide.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>

#include "base/math/UnkScaleTolerance.h"
#include "base/math/UnkSegment2D.h"
#include "game/UnkSweep2D.h"
#include "game/malloc.h"

UnkVec2Result fn_7100125a64(const UnkSweep2D* sweep) {
    const base::math::CVector2D& a = sweep->start;
    const base::math::CVector2D& b = sweep->end;
    if (a.x - g_unk_7101647774 <= b.x && a.x + g_unk_7101647774 >= b.x) {
        if (a.y - g_unk_7101647774 <= b.y && a.y + g_unk_7101647774 >= b.y)
            return UnkVec2Result(0.0f, 0.0f);
    }
    const base::math::CVector2D& d = sweep->delta;
    f32 inv = 1.0f / sqrtf(d.x * d.x + d.y * d.y);
    return UnkVec2Result(inv * d.x, inv * d.y);
}
