// Unit 365 (navmesh::CNavMeshGenerator area): walks outline segments from one end of an edge to the
// other, following the edges the step function hands back, and collects the corners into an outline.
// Names and layouts are placeholders.

#include "base/UnkNoArg.h"
#include "base/math/CVector.h"
#include "base/math/UnkSegment2D.h"
#include "game/UnkTU108.h"
#include "game/UnkTileOutline.h"
#include "game/UnkTilePoint.h"
#include "types.h"

using base::math::CVector2D;

// Segment `index` of an outline (the segment after the last point wraps to the first).
static inline UnkSegment2D Segment_l2a3fb0(const UnkTileOutline* outline, u32 index) {
    const UnkTilePoint* points = outline->points.data;
    const UnkTilePoint* next = outline->points.count - 1 == index ? points : &points[index + 1];
    return UnkSegment2D(reinterpret_cast<const CVector2D&>(points[index]), reinterpret_cast<const CVector2D&>(*next));
}

static inline CVector2D SegmentEnd_l2a3fb0(const UnkTileOutline* outline, u32 index) {
    return Segment_l2a3fb0(outline, index).end;
}

// The end point of segment `index`, or `fallback` without an outline.
static inline const CVector2D& End_l2a3fb0(const UnkSegment2D& segment) { return segment.end; }

static inline CVector2D EndPoint_l2a3fb0(const UnkTileOutline* outline, u32 index, const CVector2D& fallback) {
    return outline ? End_l2a3fb0(Segment_l2a3fb0(outline, index)) : fallback;
}

// An edge between two outline segments; each end falls back to a stored point when it has no outline.
struct UnkNavEdge_l2a3fb0 {
    UnkTileOutline* outline_a = nullptr;
    u32 index_a = 0;
    UnkTileOutline* outline_b = nullptr;
    u32 index_b = 0;
    CVector2D point_a = {0.0f, 0.0f};
    CVector2D point_b = {0.0f, 0.0f};

    bool IsA(const UnkTileOutline* outline, u32 index) const {
        return outline_a && outline_a == outline && index_a == index;
    }
    bool IsB(const UnkTileOutline* outline, u32 index) const {
        return outline_b && outline_b == outline && index_b == index;
    }

    CVector2D PointA() const { return EndPoint_l2a3fb0(outline_a, index_a, point_a); }
    CVector2D PointB() const { return EndPoint_l2a3fb0(outline_b, index_b, point_b); }
};
static_assert(__builtin_offsetof(UnkNavEdge_l2a3fb0, point_a) == 0x1c, "UnkNavEdge_l2a3fb0 layout");

UnkNavEdge_l2a3fb0* fn_71002a4e74(UnkNoArg, UnkTileOutline* outline, u32 index, u32 next_index, CVector2D* prev,
                                  CVector2D* next, void* context, UnkNavEdge_l2a3fb0* edge, bool flag);

static inline bool Near_l2a3fb0(const CVector2D& a, const CVector2D& b) {
    return a.x + 1.0f >= b.x && a.x - 1.0f <= b.x && a.y + 1.0f >= b.y && a.y - 1.0f <= b.y;
}

static inline void AddPoint_l2a3fb0(UnkTileOutline* outline, const CVector2D& p) {
    UnkTilePoint point = {p.x, p.y, 0.0f};
    fn_7100118b94(outline, reinterpret_cast<UnkVec3_71003e6530*>(&point));
}

u32 fn_71002a3fb0(void* self, void* context, UnkTileOutline* outline, UnkNavEdge_l2a3fb0* edge, bool reverse,
                  bool flag) {
    outline->points.count = 0;
    outline->field_0x28 = 0.0f;
    outline->field_0x2c = false;
    outline->field_0x2d = true;

    UnkNavEdge_l2a3fb0 e;
    if (reverse) {
        e.outline_a = edge->outline_b;
        e.index_a = edge->index_b;
        e.point_a = edge->PointB();
        e.outline_b = edge->outline_a;
        e.index_b = edge->index_a;
        e.point_b = edge->PointA();
    } else {
        e.outline_a = edge->outline_a;
        e.index_a = edge->index_a;
        e.point_a = edge->PointA();
        e.outline_b = edge->outline_b;
        e.index_b = edge->index_b;
        e.point_b = edge->PointB();
    }

    UnkTileOutline* start = e.outline_a;
    u32 start_index = e.index_a;
    CVector2D target = e.PointA();
    CVector2D prev = e.PointA();
    AddPoint_l2a3fb0(outline, prev);

    UnkTileOutline* cur = e.outline_b;
    u32 cur_index = e.index_b;
    CVector2D next = e.PointB();
    do {
        u32 next_index;
        if (cur) {
            u32 count = cur->points.count;
            u32 segments = count - ((count != 0 && !cur->field_0x2c) ? 1 : 0);
            next_index = cur_index == segments - 1 ? 0 : cur_index + 1;
            next = SegmentEnd_l2a3fb0(cur, cur_index);
        } else {
            next_index = 0xffff;
        }
        CVector2D point = next;

        u32 count = outline->points.count;
        if (count == 0 ||
            !Near_l2a3fb0(reinterpret_cast<const CVector2D&>(outline->points.data[count - 1]), point))
            AddPoint_l2a3fb0(outline, point);

        edge = fn_71002a4e74(UnkNoArg(), cur, cur_index, next_index, &prev, &next, context, edge, flag);

        UnkTileOutline* to = cur;
        u32 to_index = next_index;
        if (edge) {
            bool at_a = edge->IsA(cur, cur_index);
            bool at_b = !at_a && edge->IsB(cur, cur_index);
            if (at_a || (!at_b && Near_l2a3fb0(next, edge->PointA()))) {
                to = edge->outline_b;
                to_index = edge->index_b;
                next = edge->PointB();
            } else if (at_b || Near_l2a3fb0(next, edge->PointB())) {
                to = edge->outline_a;
                to_index = edge->index_a;
                next = edge->PointA();
            }
        }
        prev = point;
        cur = to;
        cur_index = to_index;
    } while (start ? !(cur == start && cur_index == start_index) : !Near_l2a3fb0(next, target));

    fn_7100119f98(outline, true);
    return 0;
}
