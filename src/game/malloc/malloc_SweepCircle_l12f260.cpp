// Unit 110 (2D geometry): a circle moving by a step against the front of a segment: its centre against the
// segment pushed out by the radius, then against the segment's ends.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>

#include "base/math/CVectorOps.h"
#include "base/math/UnkSegment2D.h"
#include "game/UnkCircle2D.h"
#include "game/UnkContact2D.h"
#include "game/UnkSweep2D.h"
#include "game/malloc.h"
#include "types.h"

using base::math::CVector2D;
using base::math::CVector3D;

// The sweep against the segment `start`-`end` grown by `radius`.
bool fn_710012caa0(const UnkSweep2D* sweep, const CVector2D* start, const CVector2D* end, f32 radius, UnkContact2D* out,
                   u32 flags);

static const f32 kSlop = 1.1920929e-05f;  // 100 float epsilons

static inline bool InRange(f32 value, f32 low, f32 high) {
    return value >= low && value <= high;
}

// The moving point against a segment it may cross from the front, as fn_710012bcd0 tests it.
static inline bool SweepSegment(const UnkSweep2D* sweep, const UnkSegment2D* seg, UnkContact2D* out) {
    const CVector2D delta = sweep->delta;
    const CVector2D edge = seg->start - seg->end;
    CVector2D normal{edge.y, -edge.x};
    f32 denom = -Dot(delta, normal);
    if (!(denom > kSlop))
        return false;

    const CVector2D start = sweep->start;
    const CVector2D toStart = start - seg->end;
    f32 distance = Dot(toStart, normal);
    if (!(distance >= 0.0f))
        return false;
    f32 deltaSq = LengthSq(delta);
    if (!(distance * distance <= deltaSq * denom * denom))
        return false;

    f32 along = -delta.x * toStart.y + delta.y * toStart.x;
    f32 high = kSlop * denom + denom;
    f32 low = -kSlop * denom;
    if (!InRange(along, low, high))
        return false;

    f32 t = distance / denom;
    if (!(t <= 1.0f))
        return false;
    out->SetParam(t);
    const CVector2D hit = start + delta * t;
    out->SetPoint(hit.x, hit.y);
    f32 length = sqrtf(deltaSq);
    out->SetNormalA(CVector2D{delta.x / length, delta.y / length});
    Normalize(normal);
    out->SetNormalB(normal);
    return true;
}

// The hit as the circle sees it: the segment's `normal` on its side, the circle's own normal against the hit's,
// and the point of the circle that touches.
static inline void FillContact(UnkContact2D* out, const UnkContact2D& hit, const CVector2D& normal,
                               const UnkCircle2D* circle, const CVector2D* step) {
    f32 t = hit.param;
    out->SetParam(t);
    out->SetNormalB(normal);
    out->SetNormalA(-hit.normal_b);
    CVector2D center = {t * step->x + circle->x, t * step->y + circle->y};
    out->SetPoint(CVector3D{center.x, center.y, 0.0f} - hit.normal_b * circle->radius);
}

bool fn_710012f260(const UnkCircle2D* circle, void* x5, const void* b, UnkContactPoint* out) {
    const CVector2D* step = static_cast<const CVector2D*>(x5);
    const UnkSegment2D* seg = static_cast<const UnkSegment2D*>(b);
    UnkContact2D* contact = reinterpret_cast<UnkContact2D*>(out);

    CVector2D direction = seg->end - seg->start;
    direction = direction * (1.0f / Length(direction));
    const CVector2D normal = {-direction.y, direction.x};
    // Moving away from the segment's front, or behind it.
    if (Dot(*step, normal) > 0.0f)
        return false;
    const CVector2D& center = *reinterpret_cast<const CVector2D*>(circle);
    if (Dot(normal, center - seg->start) <= 0.0f)
        return false;

    UnkSweep2D sweep;
    const CVector2D end = *step + center;
    sweep.start.x = center.x;
    sweep.start.y = center.y;
    sweep.end = end;
    sweep.delta = end - center;
    UnkContact2D hit = {};
    const CVector2D offset = normal * circle->radius;
    const UnkSegment2D front(seg->start + offset, offset + seg->end);
    if (SweepSegment(&sweep, &front, &hit)) {
        FillContact(contact, hit, normal, circle, step);
        return true;
    }

    fn_7100125fbc(seg);
    if (!fn_710012caa0(&sweep, &seg->start, &seg->end, circle->radius, &hit, 2))
        return false;
    if (!(hit.param <= 0.9999999f))
        return false;
    CVector2D face;
    fn_710007b430(&face, &hit.normal_b);
    if (!(Dot(face, normal) >= 0.0f))
        return false;
    FillContact(contact, hit, normal, circle, step);
    return true;
}
