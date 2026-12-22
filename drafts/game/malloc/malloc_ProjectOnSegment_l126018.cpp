// Unit 110: projects a point onto a 2D segment; true when the projection falls within the segment
// (widened by the tolerance) or lands on one of its ends. Names and layouts are placeholders.
#include "base/math/IsNear.h"
#include "base/math/UnkSegment2D.h"
#include "game/malloc.h"

using base::math::CVector2D;

bool fn_7100126018(const UnkSegment2D* seg, const CVector2D* point, CVector2D* out, f32 tolerance) {
    f32 dx = seg->end.x - seg->start.x;
    f32 dy = seg->end.y - seg->start.y;
    f32 lengthSq = dx * dx + dy * dy;
    f32 t = (dx * (point->x - seg->start.x) + dy * (point->y - seg->start.y)) / lengthSq;
    bool inside = (t >= 0.0f - tolerance) & (t <= tolerance + 1.0f);
    if (out != nullptr && inside) {
        out->x = seg->start.x + t * dx;
        out->y = seg->start.y + t * dy;
    }
    if (inside) {
        return true;
    }
    f32 px = seg->start.x + t * (seg->end.x - seg->start.x);
    f32 py = seg->start.y + t * (seg->end.y - seg->start.y);
    if (IsNear(seg->start.x, px) && IsNear(seg->start.y, py)) {
        if (out != nullptr) {
            out->x = seg->start.x;
            out->y = seg->start.y;
        }
        return true;
    }
    if (!IsNear(seg->end.x, px)) {
        return false;
    }
    bool nearEnd = IsNear(seg->end.y, py);
    if (nearEnd && out != nullptr) {
        out->x = seg->end.x;
        out->y = seg->end.y;
        return true;
    }
    return nearEnd;
}
