// Unit 110: projects a point onto a 2D segment; true when the projection falls within the segment
// (widened by the tolerance) or lands on one of its ends.
#include "base/math/CVectorOps.h"
#include "base/math/IsNear.h"
#include "base/math/UnkSegment2D.h"
#include "game/malloc.h"

using base::math::CVector2D;

bool fn_7100126018(const UnkSegment2D* seg, const CVector2D* point, CVector2D* out, f32 tolerance) {
    f32 dx = seg->end.x - seg->start.x;
    f32 dy = seg->end.y - seg->start.y;
    f32 length_sq = dx * dx + dy * dy;
    f32 t = (dx * (point->x - seg->start.x) + dy * (point->y - seg->start.y)) / length_sq;
    bool inside = t >= 0.0f - tolerance && t <= tolerance + 1.0f;
    if (out && inside) {
        CVector2D d = seg->end - seg->start;
        out->x = seg->start.x + t * d.x;
        out->y = seg->start.y + t * d.y;
    }
    if (inside)
        return true;

    CVector2D p = (seg->end - seg->start) * t + seg->start;
    if (IsNear(seg->start.x, p.x) && IsNear(seg->start.y, p.y)) {
        if (out) {
            out->x = seg->start.x;
            out->y = seg->start.y;
        }
        return true;
    }
    if (IsNear(seg->end.x, p.x) && IsNear(seg->end.y, p.y) && out) {
        out->x = seg->end.x;
        out->y = seg->end.y;
        return true;
    }
    return IsNear(seg->end.x, p.x) && IsNear(seg->end.y, p.y);
}
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
