// Unit 365 (tools/tu_map.py, hint navmesh::CNavMeshGenerator): picks the portal that turns least from a
// segment, measured as the angle swept round the segment's end point to the portal's far point.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>

#include "base/UnkNoArg.h"
#include "base/math/CVector.h"
#include "base/math/UnkSegment2D.h"
#include "game/UnkTU365.h"
#include "types.h"

using base::math::CVector2D;

struct UnkNavVertex_l2a554c {
    CVector2D pos;
    f32 field_0x8;
};

struct UnkNavPolygon_l2a554c {
    UnkNavVertex_l2a554c* vertices;
    u32 count;

    UnkSegment2D Edge(u32 i) const {
        return UnkSegment2D(vertices[i].pos, count - 1 == i ? vertices[0].pos : vertices[i + 1].pos);
    }
};

inline const CVector2D& EndOf_l2a554c(const UnkSegment2D& segment) {
    return segment.end;
}

// One side of a portal: an edge of a polygon, or a free point when there is no polygon.
struct UnkNavPortal_l2a554c {
    UnkNavPolygon_l2a554c* polygon_a;
    u32 edge_a;
    UnkNavPolygon_l2a554c* polygon_b;
    u32 edge_b;
    CVector2D point_a;
    CVector2D point_b;

    CVector2D PointA() const { return polygon_a ? EndOf_l2a554c(polygon_a->Edge(edge_a)) : point_a; }
    CVector2D PointB() const { return polygon_b ? EndOf_l2a554c(polygon_b->Edge(edge_b)) : point_b; }
};

// A portal in the generator's list.
struct UnkPortalNode_l2a4e74 : UnkNavPortal_l2a554c {
    UnkPortalNode_l2a4e74* next;  // 0x30
};
static_assert(__builtin_offsetof(UnkPortalNode_l2a4e74, next) == 0x30, "UnkPortalNode_l2a4e74 layout");

struct UnkPortalList_l2a4e74 {
    u8 pad_0x0[0x10];
    UnkPortalNode_l2a4e74* head;  // 0x10
};

// Whether v lies within a unit of target.
inline bool Within_l2a4e74(f32 v, f32 target) {
    return v - 1.0f <= target && v + 1.0f >= target;
}

inline bool IsNear_l2a4e74(const CVector2D& p, const CVector2D& q) {
    return Within_l2a4e74(p.x, q.x) && Within_l2a4e74(p.y, q.y);
}

// Scales (x, y) to unit length, unless it is zero.
inline void Normalize_l2a4e74(f32& x, f32& y) {
    f32 length = sqrtf(x * x + y * y);
    if (length != 0.0f) {
        f32 inv = 1.0f / length;
        x *= inv;
        y *= inv;
    }
}

// The angle (0 to 2 pi) between the unit directions `back` and `out`, more than pi when `out` points against the
// normal.
inline f32 AngleBetween_l2a4e74(f32 back_x, f32 back_y, f32 out_x, f32 out_y, const UnkVec2Result& normal) {
    f32 cosine = back_x * out_x + back_y * out_y;
    f32 clamped = !(cosine <= -1.0f) ? (!(cosine >= 1.0f) ? cosine : 1.0f) : -1.0f;
    f32 angle = acosf(clamped);
    if (out_x * normal.x + out_y * normal.y < 0.0f)
        angle = 6.2831855f - angle;
    return angle;
}

// The angle from the segment's start to the point `far()` gives, swept round the segment's end in the direction of
// its normal.
template <class Far>
inline f32 TurnAngle_l2a4e74(const UnkSegment2D& segment, const UnkVec2Result& normal, Far far) {
    f32 back_x = segment.start.x - segment.end.x;
    f32 back_y = segment.start.y - segment.end.y;
    Normalize_l2a4e74(back_x, back_y);
    CVector2D p = far();
    f32 out_x = p.x - segment.end.x;
    f32 out_y = p.y - segment.end.y;
    Normalize_l2a4e74(out_x, out_y);
    return AngleBetween_l2a4e74(back_x, back_y, out_x, out_y, normal);
}

// The same for a side of the polygon's portals.
template <class Far>
inline f32 SideAngle_l2a4e74(const UnkSegment2D& segment, const UnkVec2Result& normal, Far far) {
    f32 back_x = segment.start.x - segment.end.x;
    f32 back_y = segment.start.y - segment.end.y;
    Normalize_l2a4e74(back_x, back_y);
    CVector2D out = far();
    out.x -= segment.end.x;
    out.y -= segment.end.y;
    Normalize_l2a4e74(out.x, out.y);
    return AngleBetween_l2a4e74(back_x, back_y, out.x, out.y, normal);
}

// NON_MATCHING(minor): w9 and w10, and s11 and s12, are swapped where the next edge's angle is worked out before the loop.
UnkPortalNode_l2a4e74* fn_71002a4e74(UnkNoArg, const UnkNavPolygon_l2a554c* polygon, u32 edge,
                                     u32 next_edge, const CVector2D* from, const CVector2D* to,
                                     const UnkPortalList_l2a4e74* portals, const UnkNavPortal_l2a554c* exclude, bool) {
    UnkPortalNode_l2a4e74* best = nullptr;
    if (polygon) {
        UnkSegment2D segment(*from, EndOf_l2a554c(polygon->Edge(edge)));
        UnkVec2Result normal = fn_7100125e78(&segment);
        f32 best_angle = TurnAngle_l2a4e74(segment, normal, [&] { return EndOf_l2a554c(polygon->Edge(next_edge)); });
        for (UnkPortalNode_l2a4e74* node = portals->head; node; node = node->next) {
            if (exclude && fn_71002a554c(exclude, node))
                continue;
            if (node->polygon_a == polygon && node->edge_a == edge) {
                UnkVec2Result normal = fn_7100125e78(&segment);
                f32 angle = SideAngle_l2a4e74(segment, normal, [&] { return node->PointB(); });
                if (best_angle >= angle) {
                    best_angle = angle;
                    best = node;
                }
            } else if (node->polygon_b == polygon && node->edge_b == edge) {
                UnkVec2Result normal = fn_7100125e78(&segment);
                f32 angle = SideAngle_l2a4e74(segment, normal, [&] { return node->PointA(); });
                if (best_angle >= angle) {
                    best_angle = angle;
                    best = node;
                }
            }
        }
    } else {
        f32 best_angle = 3.4028235e38f;
        for (UnkPortalNode_l2a4e74* node = portals->head; node; node = node->next) {
            if (exclude && fn_71002a554c(exclude, node))
                continue;
            UnkSegment2D segment(*from, *to);
            if (IsNear_l2a4e74(node->PointA(), *to)) {
                UnkVec2Result normal = fn_7100125e78(&segment);
                f32 angle = TurnAngle_l2a4e74(segment, normal, [&] { return node->PointB(); });
                if (best_angle >= angle) {
                    best_angle = angle;
                    best = node;
                }
            } else if (IsNear_l2a4e74(node->PointB(), *to)) {
                UnkVec2Result normal = fn_7100125e78(&segment);
                f32 angle = TurnAngle_l2a4e74(segment, normal, [&] { return node->PointA(); });
                if (best_angle >= angle) {
                    best_angle = angle;
                    best = node;
                }
            }
        }
    }
    return best;
}
