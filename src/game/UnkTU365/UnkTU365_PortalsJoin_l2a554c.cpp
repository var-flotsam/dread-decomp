// Unit 365 (tools/tu_map.py, hint navmesh::CNavMeshGenerator): whether two portal records join the same
// pair of polygon edges, in either order, with end points within a unit of each other.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/CVector.h"
#include "game/UnkEdgePair_l2a554c.h"
#include "game/UnkTU365.h"
#include "types.h"

using base::math::CVector2D;

// Whether v lies within a unit of target.
static inline bool Within(f32 v, f32 target) {
    return v - 1.0f <= target && v + 1.0f >= target;
}

static inline bool IsNear(const CVector2D& p, const CVector2D& q) {
    return Within(p.x, q.x) && Within(p.y, q.y);
}

bool fn_71002a554c(const UnkNavPortal_l2a554c* first, const UnkNavPortal_l2a554c* second) {
    const UnkEdgePair_l2a554c* a = reinterpret_cast<const UnkEdgePair_l2a554c*>(first);
    const UnkEdgePair_l2a554c* b = reinterpret_cast<const UnkEdgePair_l2a554c*>(second);
    if (a->polygon_a == b->polygon_a && a->edge_a == b->edge_a && a->polygon_b == b->polygon_b &&
        a->edge_b == b->edge_b) {
        if (IsNear(a->PointA(), b->PointA()) && IsNear(a->PointB(), b->PointB()))
            return true;
    } else if (a->polygon_a == b->polygon_b && a->edge_a == b->edge_b && a->polygon_b == b->polygon_a &&
               a->edge_b == b->edge_a) {
        if (IsNear(a->PointA(), b->PointB()) && IsNear(a->PointB(), b->PointA()))
            return true;
    }
    return false;
}
