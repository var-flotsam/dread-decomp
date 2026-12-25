// malloc unit: the point on a segment closest to a point, clamped to the segment's ends (the start for a
// degenerate segment).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/UnkSegment2D.h"

UnkVec2Result fn_710012c6e0(const base::math::CVector2D* point, const UnkSegment2D* seg) {
    UnkVec2Result result(0.0f, 0.0f);
    f32 dx = seg->end.x - seg->start.x;
    f32 dy = seg->end.y - seg->start.y;
    f32 lenSq = dx * dx + dy * dy;
    f32 t = (dx * (point->x - seg->start.x) + dy * (point->y - seg->start.y)) / lenSq;
    base::math::CVector2D closest = seg->start;
    if (!(lenSq < 0x1p-46f)) {
        t = !(t <= 0.0f) ? (!(t >= 1.0f) ? t : 1.0f) : 0.0f;
        closest.x += dx * t;
        closest.y += dy * t;
    }
    result.x = closest.x;
    result.y = closest.y;
    return result;
}
