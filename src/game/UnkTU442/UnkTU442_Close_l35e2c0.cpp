// Unit 442: closes a path with a segment that runs from where its last leg ends to where its first
// leg starts, adding the segment's length and its element. Any other segment is ignored.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/UnkSegment2D.h"
#include "game/UnkElem.h"
#include "game/UnkPath_b0151.h"
#include "game/UnkTU108.h"
#include "game/UnkTU442.h"
#include "types.h"

static inline u32 Legs(const UnkPath_b0151* p) {
    u32 not_closed = p->closed == 0;
    u32 n = p->points.count;
    u32 open = (u32)(n != 0) & not_closed;
    return n - open;
}

static inline bool Near(f32 a, f32 b) {
    const f32 eps = 0.001f;
    return a - eps <= b && a + eps >= b;
}

void fn_710035e2c0(UnkPath_b0151* self, UnkSegment2D* seg, UnkElem* elem) {
    if (Legs(self) == 0)
        return;

    UnkPathPoint_b0151* points = self->points.data;
    UnkSegment2D first(points[0].pos, self->points.count == 1 ? points[0].pos : points[1].pos);
    u32 i = Legs(self) - 1;
    points = self->points.data;
    UnkSegment2D last(points[i].pos, i == self->points.count - 1 ? points[0].pos : points[i + 1].pos);

    if (!(Near(last.end.x, seg->start.x) && Near(last.end.y, seg->start.y) && Near(first.start.x, seg->end.x) &&
          Near(first.start.y, seg->end.y)))
        return;

    fn_7100119f98(reinterpret_cast<UnkTileOutline*>(self), true);
    self->lengths.PushBack(fn_7100125fbc(seg));
    fn_710035f70c(&self->elems, elem);
}
