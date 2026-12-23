// behaviortree::CAutclastComputeAttackPositionAction's unit: walks a polygon's edges and keeps the nearest
// mostly axis-aligned edge to the target whose nearer end is a usable attack position.
// Names and layouts are placeholders.
#include <math.h>

#include "base/math/CVector.h"
#include "base/math/UnkSegment2D.h"
#include "base/spatial/UnkPolygon2D.h"
#include "game/CAutclastChargeAttack.h"
#include "game/UnkPolygonEdges.h"
#include "game/malloc.h"
#include "types.h"

using base::math::CVector2D;

struct UnkUnit110Vec2 {
    f32 x;
    f32 y;
    UnkUnit110Vec2() {}
    UnkUnit110Vec2(f32 x_, f32 y_) : x(x_), y(y_) {}
    UnkUnit110Vec2(const UnkUnit110Vec2& o) : x(o.x), y(o.y) {}
};

struct UnkUnit110Segment {
    UnkUnit110Vec2 start;
    UnkUnit110Vec2 end;
};

UnkUnit110Vec2 fn_71001261e8(const UnkUnit110Segment* seg, const UnkUnit110Vec2* p);

struct UnkAutclastAction_l3b3e10 {
    u8 pad_0x0[0x18];
    UnkAutclastBody_ovb0088* actor;  // 0x18
};

bool fn_71003b381c(UnkAutclastAction_l3b3e10* self, u32 edge, const UnkPolygon2D* polygon, const CVector2D* point);

static inline f32 DistSq(const UnkUnit110Vec2& a, const CVector2D& b) {
    f32 dx = a.x - b.x;
    f32 dy = a.y - b.y;
    return dx * dx + dy * dy;
}

void fn_71003b3e10(UnkAutclastAction_l3b3e10* self, const UnkPolygon2D* polygon, const CVector2D* target,
                   u32* outEdge, CVector2D* outPos) {
    u32 edges = polygon_edges::EdgeCount(polygon);
    f32 best = 3.4028235e+38f;
    for (u32 i = 0; i < edges; ++i) {
        UnkSegment2D seg = polygon_edges::EdgeAt(polygon, i);

        f32 dy, dx;
        dx = seg.end.x - seg.start.x;
        dy = seg.end.y - seg.start.y;
        f32 length = sqrtf(dx * dx + dy * dy);
        if (length != 0.0f) {
            f32 inv = 1.0f / length;
            dx *= inv;
            dy *= inv;
        }
        if (fabsf(dx) > 0.95f || fabsf(dy) > 0.95f) {
            f32 distance =
                fn_71001262e0(reinterpret_cast<const UnkSegment2D_71001262e0*>(&seg), target, nullptr, nullptr);
            if (!(distance < best))
                continue;

            UnkUnit110Vec2 point = fn_71001261e8(reinterpret_cast<const UnkUnit110Segment*>(&seg),
                                                 reinterpret_cast<const UnkUnit110Vec2*>(target));
            if (fn_7100125c64(&seg, outPos, false, 10.0f))
                continue;

            // Attack from the end nearer to the target.
            if (DistSq(point, seg.start) < DistSq(point, seg.end)) {
                point.x = seg.start.x;
                point.y = seg.start.y;
            } else {
                point.x = seg.end.x;
                point.y = seg.end.y;
            }
            const CVector2D* position = reinterpret_cast<const CVector2D*>(&point);
            if (!fn_71003b381c(self, i, polygon, position))
                continue;

            UnkAutclastBody_ovb0088* actor = self->actor;
            UnkVec2Result normal = fn_7100125e78(&seg);
            if (fn_71003b514c(actor, position, reinterpret_cast<const CVector2D*>(&normal))) {
                *outEdge = i;
                outPos->x = point.x;
                outPos->y = point.y;
                best = distance;
            }
        }
    }
}
