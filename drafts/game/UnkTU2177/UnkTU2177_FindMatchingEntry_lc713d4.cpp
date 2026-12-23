// Unit 2177: finds the list entry that lies on a given entry's position and whose point fifty units
// along its path segment is as far from the owner as the given entry's is. Names and layouts are placeholders.
#include <math.h>

#include "base/math/CVector.h"
#include "base/math/UnkScaleTolerance.h"
#include "base/math/UnkSegment2D.h"
#include "game/malloc.h"
#include "types.h"

using base::math::CVector2D;

struct UnkPathPoint_lc713d4 {
    CVector2D pos;
    u32 field_0x8;
};

// A path: its points, and whether it is closed (the last segment runs back to the first point).
struct UnkPath_lc713d4 {
    UnkPathPoint_lc713d4* points;  // 0x0
    u32 count;                     // 0x8
    u8 pad_0xc[0x20];
    bool closed;  // 0x2c

    // The segment from the point at `index` to the next one, wrapping round at the end; the last index of
    // an open path gives the segment ending at its last point.
    UnkSegment2D Segment(u32 index) const {
        u32 last = count - (!closed && count != 0);
        if (index == last) {
            return UnkSegment2D(points[index - 1].pos, count == index ? points[0].pos : points[index].pos);
        }
        return UnkSegment2D(points[index].pos, count - 1 == index ? points[0].pos : points[index + 1].pos);
    }
};

#pragma pack(push, 4)
struct UnkPathEntry_lc713d4 {
    CVector2D pos;  // 0x0
    u8 pad_0x8[8];
    UnkPath_lc713d4* path;  // 0x10
    u32 index;              // 0x18
    u8 pad_0x1c[0xc];
};

struct UnkPathEntryList_lc713d4 {
    u32 count;
    u8 storage[sizeof(UnkPathEntry_lc713d4)];  // capacity unknown

    const UnkPathEntry_lc713d4* begin() const { return reinterpret_cast<const UnkPathEntry_lc713d4*>(storage); }
    const UnkPathEntry_lc713d4* end() const { return begin() + count; }
};
#pragma pack(pop)
static_assert(sizeof(UnkPathEntry_lc713d4) == 0x28, "UnkPathEntry_lc713d4 size");

struct UnkPathFinder_lc713d4 {
    u8 pad_0x0[0x150];
    CVector2D pos;  // 0x150
};

static inline bool Near(f32 a, f32 b, f32 tolerance) {
    return a - tolerance <= b && b <= a + tolerance;
}

// A segment with no points and its length not yet computed.
static inline void Clear(UnkSegment2D* seg) {
    seg->start = {};
    seg->end = {};
    seg->field_0x10 = -1.0f;
}

static inline void Assign(UnkSegment2D* dst, const UnkSegment2D& src) {
    fn_7100125b44(dst, &src);
}

// The unit direction of a segment (zero for an empty one).
static inline CVector2D UnitDirection(const UnkSegment2D& seg) {
    f32 dy = seg.end.y - seg.start.y;
    f32 dx = seg.end.x - seg.start.x;
    f32 length = sqrtf(dx * dx + dy * dy);
    if (length != 0.0f) {
        f32 inverse = 1.0f / length;
        dx *= inverse;
        dy *= inverse;
    }
    return {dx, dy};
}

bool fn_7100c713d4(UnkPathFinder_lc713d4* self, const UnkPathEntryList_lc713d4* list,
                   const UnkPathEntry_lc713d4* given, s32* out) {
    s32 i = 0;
    for (const UnkPathEntry_lc713d4& entry : *list) {
        const f32 x = entry.pos.x;
        f32 y;
        if (Near(x, given->pos.x, g_unk_7101647774) &&
            Near(y = entry.pos.y, given->pos.y, g_unk_7101647774)) {
            const UnkPath_lc713d4* path = entry.path;
            u32 index = entry.index;

            UnkSegment2D givenSeg;
            Clear(&givenSeg);
            Assign(&givenSeg, given->path->Segment(given->index));
            CVector2D dir = UnitDirection(givenSeg);
            f32 ax = dir.x * 50.0f + given->pos.x - self->pos.x;
            f32 ay = dir.y * 50.0f + given->pos.y - self->pos.y;
            f32 givenDistSq = ax * ax + ay * ay;

            UnkSegment2D seg;
            Clear(&seg);
            Assign(&seg, path->Segment(index));
            dir = UnitDirection(seg);
            f32 bx = x + dir.x * 50.0f - self->pos.x;
            f32 by = dir.y * 50.0f + y - self->pos.y;
            f32 distSq = bx * bx + by * by;

            if (distSq <= givenDistSq + 1e-7f && distSq >= givenDistSq - 1e-7f) {
                *out = i;
                return true;
            }
        }
        ++i;
    }
    return false;
}
