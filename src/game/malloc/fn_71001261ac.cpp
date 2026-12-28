// Where along a segment (base/math/UnkSegment2D.h) a point projects: 0 at the start, 1 at the end.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/UnkSegment2D.h"

f32 fn_71001261ac(const UnkSegment2D* seg, UnkVec2Result point) {
    f32 dx = seg->end.x - seg->start.x;
    f32 dy = seg->end.y - seg->start.y;
    f32 length = dx * dx + dy * dy;
    f32 px = point.x - seg->start.x;
    f32 py = point.y - seg->start.y;
    return (dy * py + px * dx) / length;
}
