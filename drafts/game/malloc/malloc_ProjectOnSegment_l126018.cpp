// Unit 110: projects a point onto a 2D segment; true when the projection falls within the segment
// (widened by the tolerance) or lands on one of its ends.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/IsNear.h"
#include "base/math/UnkSegment2D.h"
#include "game/malloc.h"

using base::math::CVector2D;

// From the segment's start to its end.
static inline CVector2D Delta(const UnkSegment2D* seg) {
    return CVector2D{seg->end.x - seg->start.x, seg->end.y - seg->start.y};
}

bool fn_7100126018(const UnkSegment2D* seg, const CVector2D* point, CVector2D* out, f32 tolerance) {
    CVector2D d = Delta(seg);
    f32 length_sq = d.x * d.x + d.y * d.y;
    f32 t = (d.x * (point->x - seg->start.x) + d.y * (point->y - seg->start.y)) / length_sq;
    bool inside = t >= 0.0f - tolerance && t <= tolerance + 1.0f;
    if (out && inside) {
        CVector2D step = Delta(seg);
        out->x = seg->start.x + t * step.x;
        out->y = seg->start.y + t * step.y;
    }
    if (inside)
        return true;

    CVector2D step = Delta(seg);
    f32 x = seg->start.x + t * step.x;
    f32 y = seg->start.y + t * step.y;
    if (IsNear(seg->start.x, x) && IsNear(seg->start.y, y)) {
        if (out) {
            out->x = seg->start.x;
            out->y = seg->start.y;
        }
        return true;
    }
    bool near_end = IsNear(seg->end.x, x) && IsNear(seg->end.y, y);
    if (near_end && out) {
        out->x = seg->end.x;
        out->y = seg->end.y;
    }
    return near_end;
}
