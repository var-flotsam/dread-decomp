// malloc unit (tools/tu_map.py unit 110): a circle moving by a step against the front side of a
// segment: first the side pushed out by the radius, then its ends.
// Inferred names, layouts and comments are unchecked unless marked.
#include <math.h>

#include "base/math/CVector.h"
#include "base/math/UnkSegment2D.h"
#include "game/UnkContact2D.h"
#include "game/UnkSweep2D.h"
#include "game/malloc.h"
#include "types.h"

using base::math::CVector2D;
using base::math::CVector3D;

// The circle the tests take: its centre, then its radius.
struct UnkCircleShape {
    CVector2D center;
    f32 radius;
};

// The moving circle against the segment `a`-`b` taken as a capsule (`mode` 2 at the ends).
bool fn_710012caa0(const UnkSweep2D* sweep, const CVector2D* a, const CVector2D* b, f32 radius,
                   UnkContact2D* out, s32 mode);

static const f32 kEpsilon = 1.1920929e-05f;

// The contact as the circle sees it: the segment's normal on its side, the circle's own normal
// against it, and the point on the circle where it touches.
static inline void FillResult(UnkContact2D* result, const UnkContact2D& hit, const CVector2D& normal,
                              const UnkCircleShape* circle, const CVector2D* step) {
    result->SetNormalA(CVector3D{-hit.normal_b.x, -hit.normal_b.y, -hit.normal_b.z});
    result->SetNormalB(normal);
    result->SetParam(hit.param);
    f32 t = hit.param;
    f32 radius = circle->radius;
    result->SetPoint(CVector3D{t * step->x + circle->center.x - hit.normal_b.x * radius,
                               t * step->y + circle->center.y - hit.normal_b.y * radius,
                               0.0f - hit.normal_b.z * radius});
}

bool fn_710012f260(const UnkCircle2D* a, void* x5, const void* b, UnkContactPoint* out) {
    const UnkCircleShape* circle = reinterpret_cast<const UnkCircleShape*>(a);
    const CVector2D* step = static_cast<const CVector2D*>(x5);
    const UnkSegment2D* seg = static_cast<const UnkSegment2D*>(b);
    UnkContact2D* result = reinterpret_cast<UnkContact2D*>(out);

    f32 dx = seg->end.x - seg->start.x;
    f32 dy = seg->end.y - seg->start.y;
    f32 inv = 1.0f / sqrtf(dx * dx + dy * dy);
    CVector2D dir = {dx * inv, dy * inv};
    CVector2D normal = {-dir.y, dir.x};
    // Moving away from the segment's front.
    if (step->y * dir.x - step->x * dir.y > 0.0f)
        return false;
    // Behind it.
    if (normal.x * (circle->center.x - seg->start.x) + normal.y * (circle->center.y - seg->start.y) <= 0.0f)
        return false;

    UnkSweep2D sweep;
    sweep.start.x = circle->center.x;
    sweep.start.y = circle->center.y;
    sweep.end.x = step->x + circle->center.x;
    sweep.end.y = step->y + circle->center.y;
    sweep.delta.x = sweep.end.x - sweep.start.x;
    sweep.delta.y = sweep.end.y - sweep.start.y;
    UnkContact2D hit = {};
    f32 r = circle->radius;
    CVector2D offset = {normal.x * r, normal.y * r};
    UnkSegment2D front(CVector2D{seg->start.x + offset.x, seg->start.y + offset.y},
                       CVector2D{offset.x + seg->end.x, offset.y + seg->end.y});

    CVector2D e = {front.start.x - front.end.x, front.start.y - front.end.y};
    f32 denom = sweep.delta.x * e.y - sweep.delta.y * e.x;
    if (denom < -kEpsilon) {
        CVector2D toCenter = {sweep.start.x - front.end.x, sweep.start.y - front.end.y};
        CVector2D perp = {e.y, -e.x};
        f32 num = perp.x * toCenter.x + perp.y * toCenter.y;
        if (num >= 0.0f) {
            f32 len2 = sweep.delta.x * sweep.delta.x + sweep.delta.y * sweep.delta.y;
            f32 negDenom = -denom;
            if (num * num <= len2 * negDenom * negDenom) {
                f32 along = sweep.delta.y * toCenter.x - sweep.delta.x * toCenter.y;
                f32 tolerance = negDenom * kEpsilon;
                if (along >= -tolerance && along <= negDenom + tolerance) {
                    f32 t = num / negDenom;
                    if (t <= 1.0f) {
                        hit.SetParam(t);
                        hit.SetPoint(sweep.start.x + sweep.delta.x * t, sweep.start.y + sweep.delta.y * t);
                        f32 len = sqrtf(len2);
                        hit.SetNormalA(CVector2D{sweep.delta.x / len, sweep.delta.y / len});
                        f32 elen = sqrtf(e.x * e.x + e.y * e.y);
                        if (elen != 0.0f) {
                            perp.x /= elen;
                            perp.y /= elen;
                        }
                        hit.SetNormalB(perp);
                        FillResult(result, hit, normal, circle, step);
                        return true;
                    }
                }
            }
        }
    }

    fn_7100125fbc(seg);
    if (!fn_710012caa0(&sweep, &seg->start, &seg->end, circle->radius, &hit, 2))
        return false;
    if (!(hit.param <= 0.9999999f))
        return false;
    CVector2D face;
    fn_710007b430(&face, &hit.normal_b);
    if (!(normal.x * face.x + normal.y * face.y >= 0.0f))
        return false;
    FillResult(result, hit, normal, circle, step);
    return true;
}
