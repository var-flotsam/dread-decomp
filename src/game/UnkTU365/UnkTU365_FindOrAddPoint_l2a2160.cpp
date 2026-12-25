// Unit 365 (tools/tu_map.py, hint navmesh::CNavMeshGenerator): the index of a point in an array of
// 2D points, matching within a tenth on each axis; a point not there yet is appended first.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "types.h"

struct UnkNavPoint_l2a2160 {
    f32 x;
    f32 y;
    UnkNavPoint_l2a2160(const UnkNavPoint_l2a2160& other) : x(other.x), y(other.y) {}

    // Whether v lies within a tenth of c.
    static bool Near(f32 c, f32 v) {
        return v >= c - 0.1f && v <= c + 0.1f;
    }

    bool IsNear(f32 px, f32 py) const { return Near(x, px) && Near(y, py); }
};

struct UnkNavPointOwner_l2a2160 {
    u8 pad_0x0[0x2b8];
    base::global::CRntVector<UnkNavPoint_l2a2160> points;  // 0x2b8
};

struct UnkNavGenerator_l2a2160;

static inline s32 IndexOf(const base::global::CRntVector<UnkNavPoint_l2a2160>& points, const UnkNavPoint_l2a2160& point) {
    const UnkNavPoint_l2a2160* it = points.data;
    for (s32 index = 0; it != points.end(); ++index) {
        const UnkNavPoint_l2a2160& other = *it++;
        if (other.IsNear(point.x, point.y))
            return index;
    }
    return -1;
}

u32 fn_71002a2160(UnkNavGenerator_l2a2160* self, const UnkNavPoint_l2a2160* point, UnkNavPointOwner_l2a2160* owner) {
    base::global::CRntVector<UnkNavPoint_l2a2160>& points = owner->points;
    s32 found = IndexOf(points, *point);
    if (found != -1)
        return found;
    u32 n = points.count;
    u32 old_capacity = points.capacity;
    u32 new_capacity = old_capacity;
    if (old_capacity <= n && points.step != 0)
        new_capacity = (n / points.step + 1) * points.step;
    if ((s32)n >= (s32)new_capacity)
        for (;;) {
        }
    points.Reserve(new_capacity);
    n = points.count;
    new (&points.data[n]) UnkNavPoint_l2a2160(*point);
    return points.count++;
}
