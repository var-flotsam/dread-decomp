// Unit 110 (2D geometry): a moving point against a segment it may cross from the front. On a hit it
// fills the contact: the crossing point, the travel direction, the segment's normal and the
// fraction of the path.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/CVectorOps.h"
#include "base/math/UnkSegment2D.h"
#include "game/UnkContact2D.h"
#include "game/UnkSweep2D.h"
#include "game/UnkTU110.h"
#include "types.h"

using base::math::CVector2D;

static const f32 kSlop = 1.1920929e-05f;  // 100 float epsilons

static inline bool InRange(f32 value, f32 low, f32 high) {
    return value >= low && value <= high;
}

// NON_MATCHING(minor): the same instructions in another order or with other registers; proved equivalent by tools/equiv_test.py.
bool fn_710012bcd0(const UnkSweep2D* sweep, const UnkSegment2D* seg, UnkContact2D* out) {
    const CVector2D delta = sweep->delta;
    const CVector2D edge = seg->start - seg->end;
    // The edge turned a quarter turn, pointing to the segment's front.
    CVector2D normal{edge.y, -edge.x};
    f32 denom = -Dot(delta, normal);
    // Moving away from the front, or along the segment.
    if (!(denom > kSlop))
        return false;

    const CVector2D start = sweep->start;
    const CVector2D toStart = start - seg->end;
    f32 distance = Dot(toStart, normal);
    if (!(distance >= 0.0f))
        return false;
    f32 deltaSq = LengthSq(delta);
    if (!(distance * distance <= deltaSq * denom * denom))
        return false;

    // The crossing must fall between the segment's ends, widened a little either way.
    f32 along = -delta.x * toStart.y + delta.y * toStart.x;
    f32 high = kSlop * denom + denom;
    f32 low = -kSlop * denom;
    if (!InRange(along, low, high))
        return false;

    f32 t = distance / denom;
    if (!(t <= 1.0f))
        return false;
    out->SetParam(t);
    const CVector2D hit = start + delta * t;
    out->SetPoint(hit.x, hit.y);
    f32 length = sqrtf(deltaSq);
    out->SetNormalA(CVector2D{delta.x / length, delta.y / length});
    Normalize(normal);
    out->SetNormalB(normal);
    return true;
}
