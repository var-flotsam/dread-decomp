// behaviortree::CAutclastComputeAttackPositionAction's unit: walks a polygon's edges and keeps the nearest
// mostly axis-aligned edge to the target whose nearer end is a usable attack position.
// Names and layouts are placeholders.
#include "base/math/CVector.h"
#include "base/math/UnkSegment2D.h"
#include "game/CAutclastChargeAttack.h"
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

struct UnkUnit110Segment;

UnkUnit110Vec2 fn_71001261e8(const UnkUnit110Segment* seg, const UnkUnit110Vec2* p);

struct UnkPolygonPoint_l3b3e10 {
    CVector2D xy;
    f32 z;
};

struct UnkPolygon_l3b3e10 {
    UnkPolygonPoint_l3b3e10* points;  // 0x0
    u32 count;                        // 0x8
    u8 pad_0xc[0x20];
    u8 closed;  // 0x2c
};

struct UnkAutclastAction_l3b3e10 {
    u8 pad_0x0[0x18];
    UnkAutclastBody_ovb0088* actor;  // 0x18
};

bool fn_71003b381c(UnkAutclastAction_l3b3e10* self, u32 edge, const UnkPolygon_l3b3e10* poly,
                   const CVector2D* point);

static inline f32 DistSq(const UnkUnit110Vec2& a, const CVector2D& b) {
    f32 dx = a.x - b.x;
    f32 dy = a.y - b.y;
    return dx * dx + dy * dy;
}

void fn_71003b3e10(UnkAutclastAction_l3b3e10* self, const UnkPolygon_l3b3e10* poly, const CVector2D* target,
                   u32* outEdge, CVector2D* outPos) {
    // An open polygon has one edge fewer than it has points.
    bool open = !poly->closed;
    u32 count = poly->count;
    u32 edges = count - ((count != 0) & open);
    if (edges == 0)
        return;

    f32 best = 3.4028235e+38f;
    for (u32 i = 0;;) {
        const UnkPolygonPoint_l3b3e10* points = poly->points;
        const UnkPolygonPoint_l3b3e10& a = points[i];
        const UnkPolygonPoint_l3b3e10& b = i == count - 1 ? points[0] : points[i + 1];
        UnkSegment2D seg(a.xy, b.xy);

        f32 dx = seg.end.x - seg.start.x;
        f32 dy = seg.end.y - seg.start.y;
        f32 len = sqrtf(dx * dx + dy * dy);
        if (len != 0.0f) {
            f32 inv = 1.0f / len;
            dx *= inv;
            dy *= inv;
        }

        if (__builtin_fabsf(dx) > 0.95f || __builtin_fabsf(dy) > 0.95f) {
            f32 dist = fn_71001262e0(reinterpret_cast<const UnkSegment2D_71001262e0*>(&seg), target, nullptr,
                                     nullptr);
            if (dist < best) {
                UnkUnit110Vec2 point = fn_71001261e8(reinterpret_cast<const UnkUnit110Segment*>(&seg),
                                                     reinterpret_cast<const UnkUnit110Vec2*>(target));
                if (!fn_7100125c64(&seg, outPos, false, 10.0f)) {
                    if (DistSq(point, seg.start) < DistSq(point, seg.end)) {
                        point.x = seg.start.x;
                        point.y = seg.start.y;
                    } else {
                        point.x = seg.end.x;
                        point.y = seg.end.y;
                    }
                    const CVector2D* pos = reinterpret_cast<const CVector2D*>(&point);
                    if (fn_71003b381c(self, i, poly, pos)) {
                        UnkAutclastBody_ovb0088* actor = self->actor;
                        UnkVec2Result normal = fn_7100125e78(&seg);
                        if (fn_71003b514c(actor, pos, reinterpret_cast<const CVector2D*>(&normal))) {
                            *outEdge = i;
                            *outPos = *pos;
                            best = dist;
                        }
                    }
                }
            }
        }

        if (++i == edges)
            break;
        count = poly->count;
    }
}
