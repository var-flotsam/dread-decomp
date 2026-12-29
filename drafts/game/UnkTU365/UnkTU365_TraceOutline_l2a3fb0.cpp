// Unit 365 (navmesh::CNavMeshGenerator area): walks outline segments from one end of an edge to the
// other, following the edges the step function hands back, and collects the corners into an outline.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.

#include "base/UnkNoArg.h"
#include "base/math/CVector.h"
#include "base/math/UnkSegment2D.h"
#include "game/UnkTU108.h"
#include "game/UnkTileOutline.h"
#include "game/UnkTilePoint.h"
#include "types.h"

using base::math::CVector2D;

struct UnkNavGenerator_ovb0229;
struct UnkPortalList_l28e928;
struct UnkPolygon_l28e928;
struct UnkPortal_l28e928;

// Segment `index` of an outline (the segment after the last point wraps to the first).
inline UnkSegment2D Segment_l2a3fb0(const UnkTileOutline* outline, u32 index) {
    const UnkTilePoint* points = outline->points.data;
    return UnkSegment2D(reinterpret_cast<const CVector2D&>(points[index]),
                        reinterpret_cast<const CVector2D&>(outline->points.count - 1 == index ? points[0]
                                                                                              : points[index + 1]));
}

// How many segments an outline has: one less than its points when it is open.
inline u32 SegmentCount_l2a3fb0(const UnkTileOutline* outline) {
    return outline->points.count - (!outline->field_0x2c && outline->points.count != 0 ? 1 : 0);
}

inline CVector2D SegmentEnd_l2a3fb0(const UnkTileOutline* outline, u32 index) {
    return Segment_l2a3fb0(outline, index).end;
}

inline const CVector2D& End_l2a3fb0(const UnkSegment2D& segment) { return segment.end; }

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

    CVector2D PointA() const { return outline_a ? End_l2a3fb0(Segment_l2a3fb0(outline_a, index_a)) : point_a; }
    CVector2D PointB() const { return outline_b ? End_l2a3fb0(Segment_l2a3fb0(outline_b, index_b)) : point_b; }
};
static_assert(__builtin_offsetof(UnkNavEdge_l2a3fb0, point_a) == 0x1c, "UnkNavEdge_l2a3fb0 layout");

UnkNavEdge_l2a3fb0* fn_71002a4e74(UnkNoArg, UnkTileOutline* outline, u32 index, u32 next_index, CVector2D* prev,
                                  CVector2D* next, void* context, UnkNavEdge_l2a3fb0* edge, bool flag);

// Whether v lies within a unit of target.
inline bool Within_l2a3fb0(f32 v, f32 target) {
    return v - 1.0f <= target && v + 1.0f >= target;
}

inline bool Near_l2a3fb0(const CVector2D& p, const CVector2D& q) {
    return Within_l2a3fb0(p.x, q.x) && Within_l2a3fb0(p.y, q.y);
}

// Whether the point is further than a unit from `q`.
inline bool Far_l2a3fb0(const CVector2D& p, CVector2D q) {
    return !Within_l2a3fb0(p.x, q.x) || !Within_l2a3fb0(p.y, q.y);
}

inline const CVector2D& LastPoint_l2a3fb0(const UnkTileOutline* outline) {
    u32 last = outline->points.count - 1;
    return reinterpret_cast<const CVector2D&>(outline->points.data[last]);
}

inline void AddPoint_l2a3fb0(UnkTileOutline* outline, const CVector2D& p) {
    UnkTilePoint point = {p.x, p.y, 0.0f};
    fn_7100118b94(outline, reinterpret_cast<UnkVec3_71003e6530*>(&point));
}

u32 fn_71002a3fb0(UnkNavGenerator_ovb0229* self, UnkPortalList_l28e928* portals, UnkPolygon_l28e928* polygon,
                  UnkPortal_l28e928* portal, bool reverse, bool flag) {
    UnkTileOutline* outline = reinterpret_cast<UnkTileOutline*>(polygon);
    UnkNavEdge_l2a3fb0* edge = reinterpret_cast<UnkNavEdge_l2a3fb0*>(portal);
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

    CVector2D target = e.PointA();
    CVector2D prev = e.PointA();
    AddPoint_l2a3fb0(outline, prev);

    UnkTileOutline* cur = e.outline_b;
    u32 cur_index = e.index_b;
    CVector2D next = e.PointB();
    do {
        u32 next_index;
        if (cur) {
            next_index = SegmentCount_l2a3fb0(cur) - 1 == cur_index ? 0 : cur_index + 1;
            next = SegmentEnd_l2a3fb0(cur, cur_index);
        } else {
            next_index = 0xffff;
        }
        CVector2D point = next;

        u32 count = outline->points.count;
        if (count == 0 || Far_l2a3fb0(LastPoint_l2a3fb0(outline), point))
            AddPoint_l2a3fb0(outline, point);

        edge = fn_71002a4e74(UnkNoArg(), cur, cur_index, next_index, &prev, &next, portals, edge, flag);

        if (edge) {
            if (edge->IsA(cur, cur_index)) {
                cur = edge->outline_b;
                next_index = edge->index_b;
                next = edge->PointB();
            } else if (edge->IsB(cur, cur_index)) {
                cur = edge->outline_a;
                next_index = edge->index_a;
                next = edge->PointA();
            } else if (Near_l2a3fb0(next, edge->PointA())) {
                cur = edge->outline_b;
                next_index = edge->index_b;
                next = edge->PointB();
            } else if (Near_l2a3fb0(next, edge->PointB())) {
                cur = edge->outline_a;
                next_index = edge->index_a;
                next = edge->PointA();
            }
        }
        prev = point;
        cur_index = next_index;
    } while (e.outline_a ? !(cur == e.outline_a && cur_index == e.index_a) : !Near_l2a3fb0(next, target));

    fn_7100119f98(outline, true);
    return 0;
}
