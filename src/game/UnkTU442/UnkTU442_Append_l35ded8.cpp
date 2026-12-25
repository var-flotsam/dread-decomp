// Unit 442: appends a segment to an open path: its end point (and its start too when the path is
// empty), its length and its element. A segment that does not start where the last leg ends is
// dropped.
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

void fn_710035ded8(UnkPath_b0151* self, UnkSegment2D* seg, UnkElem* elem) {
    if (self->closed)
        return;

    u32 kind = 1;
    if (self->field_0x10a0 && fn_710027df74(self->field_0x10a0, elem))
        kind = 2;

    u32 legs = Legs(self);
    if (0 == legs) {
        {
            UnkPathPoint_b0151 first;
            first.pos.x = seg->start.x;
            first.pos.y = seg->start.y;
            first.kind = kind;
            fn_7100118b94(self, reinterpret_cast<UnkVec3_71003e6530*>(&first));
        }
        UnkPathPoint_b0151 second;
        second.pos.x = seg->end.x;
        second.pos.y = seg->end.y;
        second.kind = kind;
        fn_7100118b94(self, reinterpret_cast<UnkVec3_71003e6530*>(&second));
    } else {
        u32 i = legs - 1;
        UnkPathPoint_b0151* points = self->points.data;
        UnkSegment2D last(points[i].pos, i == self->points.count - 1 ? points[0].pos : points[i + 1].pos);
        if (!(Near(last.end.x, seg->start.x) && Near(last.end.y, seg->start.y)))
            return;
        UnkPathPoint_b0151 point;
        point.pos.x = seg->end.x;
        point.pos.y = seg->end.y;
        point.kind = kind;
        fn_7100118b94(self, reinterpret_cast<UnkVec3_71003e6530*>(&point));
    }

    self->lengths.PushBack(fn_7100125fbc(seg));
    fn_710035f70c(&self->elems, elem);
}
