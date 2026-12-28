// Unit 442: prepends a segment to an open path: its start point (and its end too when the path is
// empty), its length and its element, all at the front. A segment that does not end where the first
// leg starts is dropped.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "base/math/UnkSegment2D.h"
#include "game/UnkElem.h"
#include "game/UnkTU108.h"
#include "game/UnkTU442.h"
#include "game/navmesh/CNavMesh.h"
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

// Inserts a point at `index` (the out-of-line insert next to fn_7100118b94's append).
void fn_7100118bc0(void* sink, UnkVec3_71003e6530* point, u32 index);
// CRntVector<f32>::Insert, out of line.
void fn_71000d48a0(base::global::CRntVector<f32>* self, f32* value, u32 index);

static inline void InsertLength(base::global::CRntVector<f32>* lengths, f32 length, u32 index) {
    fn_71000d48a0(lengths, &length, index);
}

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

void fn_710035e124(UnkPath_b0151* self, UnkSegment2D* seg, UnkElem* elem) {
    if (self->closed)
        return;

    u32 kind = 1;
    if (self->field_0x10a0 && fn_710027df74(self->field_0x10a0, elem))
        kind = 2;

    if (Legs(self) != 0) {
        UnkPathPoint_b0151* points = self->points.data;
        UnkSegment2D first(points[0].pos, self->points.count == 1 ? points[0].pos : points[1].pos);
        if (!(Near(first.start.x, seg->end.x) && Near(first.start.y, seg->end.y)))
            return;
        UnkPathPoint_b0151 point;
        point.pos.x = seg->start.x;
        point.pos.y = seg->start.y;
        point.kind = kind;
        fn_7100118bc0(self, reinterpret_cast<UnkVec3_71003e6530*>(&point), 0);
    } else {
        {
            UnkPathPoint_b0151 start;
            start.pos.x = seg->start.x;
            start.pos.y = seg->start.y;
            start.kind = kind;
            fn_7100118b94(self, reinterpret_cast<UnkVec3_71003e6530*>(&start));
        }
        UnkPathPoint_b0151 end;
        end.pos.x = seg->end.x;
        end.pos.y = seg->end.y;
        end.kind = kind;
        fn_7100118b94(self, reinterpret_cast<UnkVec3_71003e6530*>(&end));
    }

    InsertLength(&self->lengths, fn_7100125fbc(seg), 0);
    fn_710035f810(&self->elems, elem, 0);
}
