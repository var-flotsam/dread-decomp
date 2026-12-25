// Unit 442: closes a path with a segment that runs from where its last leg ends to where its first
// leg starts, adding the segment's length and its element. Any other segment is ignored.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "base/math/UnkSegment2D.h"
#include "game/UnkElem.h"
#include "game/UnkTU108.h"
#include "game/UnkTU442.h"
#include "types.h"

using base::math::CVector2D;

struct UnkPathPoint_b0151 {
    CVector2D pos;
    u32 kind;
};

struct UnkPath_b0151 {
    base::global::CRntVector<UnkPathPoint_b0151> points;  // 0x0
    f32 field_0x28;
    u8 closed;  // 0x2c
    u8 pad_0x2d[0x1b];
    base::global::CRntVector<f32> lengths;  // 0x48
    base::global::CRntVector<UnkElem> elems;  // 0x70
    u8 pad_0x98[0x1008];
    void* field_0x10a0;
};
static_assert(__builtin_offsetof(UnkPath_b0151, lengths) == 0x48, "UnkPath_b0151 layout");
static_assert(__builtin_offsetof(UnkPath_b0151, elems) == 0x70, "UnkPath_b0151 layout");
static_assert(__builtin_offsetof(UnkPath_b0151, field_0x10a0) == 0x10a0, "UnkPath_b0151 layout");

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
