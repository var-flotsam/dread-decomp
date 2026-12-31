// build-flags: debug-info
// Unit 365 (navmesh::CNavMeshGenerator area): walks outline segments from one end of an edge to the
// other, following the edges the step function hands back, and collects the corners into an outline.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.

#include "base/UnkNoArg.h"
#include "base/math/CVector.h"
#include "base/math/UnkSegment2D.h"
#include "game/UnkPolygonArray_710028f12c.h"
#include "types.h"

using base::math::CVector2D;
using base::math::CVector3D;

struct UnkNavGenerator_ovb0229;
struct UnkPortalList_l28e928;
struct UnkPolygon_l28e928;
struct UnkPortal_l28e928;

inline const CVector2D& End_l2a3fb0(const UnkSegment2D& segment) { return segment.end; }

inline CVector2D Copy_l2a3fb0(const CVector2D& point) { return point; }

// An edge between two outline segments; each end falls back to a stored point when it has no outline.
struct UnkNavEdge_l2a3fb0 {
    UnkPolygon_710028f12c* outline_a = nullptr;
    u32 index_a = 0;
    UnkPolygon_710028f12c* outline_b = nullptr;
    u32 index_b = 0;
    CVector2D point_a = {0.0f, 0.0f};
    CVector2D point_b = {0.0f, 0.0f};

    bool IsA(const UnkPolygon_710028f12c* outline, u32 index) const {
        return outline_a && outline_a == outline && index_a == index;
    }
    bool IsB(const UnkPolygon_710028f12c* outline, u32 index) const {
        return outline_b && outline_b == outline && index_b == index;
    }

    CVector2D PointA() const { return Copy_l2a3fb0(outline_a ? End_l2a3fb0(outline_a->Edge(index_a)) : point_a); }
    CVector2D PointB() const { return Copy_l2a3fb0(outline_b ? End_l2a3fb0(outline_b->Edge(index_b)) : point_b); }
};
static_assert(__builtin_offsetof(UnkNavEdge_l2a3fb0, point_a) == 0x1c, "UnkNavEdge_l2a3fb0 layout");

// UnkTU365_NextPortal_l2a4e74.cpp has these types for the outline, the portals and the edges.
struct UnkPortalNode_l2a4e74;
struct UnkPolygon_l2a554c;
struct UnkPortalList_l2a4e74;
struct UnkEdgePair_l2a554c;
UnkPortalNode_l2a4e74* fn_71002a4e74(UnkNoArg, const UnkPolygon_l2a554c* polygon, u32 edge, u32 next_edge,
                                     const CVector2D* from, const CVector2D* to, const UnkPortalList_l2a4e74* portals,
                                     const UnkEdgePair_l2a554c* exclude, bool);

inline UnkNavEdge_l2a3fb0* NextEdge_l2a3fb0(const UnkPolygon_710028f12c* outline, u32 index, u32 next_index,
                                            const CVector2D& prev, const CVector2D& next,
                                            const UnkPortalList_l28e928* portals, const UnkNavEdge_l2a3fb0* edge,
                                            bool flag) {
    return reinterpret_cast<UnkNavEdge_l2a3fb0*>(fn_71002a4e74(
        UnkNoArg(), reinterpret_cast<const UnkPolygon_l2a554c*>(outline), index, next_index, &prev, &next,
        reinterpret_cast<const UnkPortalList_l2a4e74*>(portals), reinterpret_cast<const UnkEdgePair_l2a554c*>(edge), flag));
}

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

inline void AddPoint_l2a3fb0(UnkPolygon_710028f12c* outline, const CVector2D& p) {
    outline->AddVertex({p.x, p.y, 0.0f});
}

u32 fn_71002a3fb0(UnkNavGenerator_ovb0229* self, UnkPortalList_l28e928* portals, UnkPolygon_l28e928* polygon,
                  UnkPortal_l28e928* portal, bool reverse, bool flag) {
    UnkPolygon_710028f12c* outline = reinterpret_cast<UnkPolygon_710028f12c*>(polygon);
    UnkNavEdge_l2a3fb0* edge = reinterpret_cast<UnkNavEdge_l2a3fb0*>(portal);
    outline->vertices.count = 0;
    outline->field_0x28 = 0.0f;
    outline->closed = false;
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

    UnkPolygon_710028f12c* cur = e.outline_b;
    u32 cur_index = e.index_b;
    CVector2D next = e.PointB();
    do {
        u32 next_index;
        if (cur) {
            next_index = cur->EdgeCount() - 1 == cur_index ? 0 : cur_index + 1;
            next = Copy_l2a3fb0(cur->Edge(cur_index).end);
        } else {
            next_index = 0xffff;
        }
        CVector2D point = next;

        u32 count = outline->vertices.count;
        if (count == 0 || Far_l2a3fb0(outline->Position(count - 1), point))
            AddPoint_l2a3fb0(outline, point);

        edge = NextEdge_l2a3fb0(cur, cur_index, next_index, prev, next, portals, edge, flag);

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

    outline->SetClosed();
    return 0;
}
