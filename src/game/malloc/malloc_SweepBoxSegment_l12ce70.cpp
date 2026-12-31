// Unit 110 (2D geometry): an aligned box moving by a step against the front of a segment: its centre against the
// outline that fn_710012d4f0 builds from the box's size and the segment, then the touching point placed on the
// segment.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <float.h>
#include <math.h>

#include "base/math/CVectorOps.h"
#include "base/math/UnkSegment2D.h"
#include "game/UnkBox2D.h"
#include "game/UnkContact2D.h"
#include "game/UnkSweep2D.h"
#include "game/malloc.h"
#include "types.h"

using base::math::CVector2D;
using base::math::CVector3D;

// The outline of a box of `size` swept from `a` to `b`: up to six corners, written to `out`.
void fn_710012d4f0(const CVector2D* size, const CVector2D* a, const CVector2D* b, CVector2D* out, s32* count);

static const f32 kSlop = 1.1920929e-05f;  // 100 float epsilons

static inline bool InRange(f32 value, f32 low, f32 high) {
    return value >= low && value <= high;
}

static inline bool IsNear(f32 value, f32 target, f32 tolerance) {
    return value - tolerance <= target && value + tolerance >= target;
}

static inline bool Below(f32 a, f32 b) {
    return !(a >= b);
}

static inline bool Above(f32 a, f32 b) {
    return !(a <= b);
}

static inline f32 ClampTo(f32 value, f32 low, f32 high) {
    return value <= low ? low : (value >= high ? high : value);
}

static inline f32 DotNormal(const CVector2D& v, const UnkVec2Result& normal) {
    return v.x * normal.x + v.y * normal.y;
}

// How far `step` goes along the segment's normal.
static inline f32 AlongNormal(const UnkSegment2D* seg, const UnkVec2Result& step) {
    UnkVec2Result normal = fn_7100125e78(seg);
    return step.x * normal.x + step.y * normal.y;
}

// The moving point against a segment it may cross from the front, as fn_710012bcd0 tests it.
static inline bool SweepSegment(const UnkSweep2D* sweep, const UnkSegment2D* seg, UnkContact2D* out) {
    const CVector2D delta = sweep->delta;
    const CVector2D edge = seg->start - seg->end;
    CVector2D normal{edge.y, -edge.x};
    f32 dot = Dot(delta, normal);
    const CVector2D start = sweep->start;
    const CVector2D toStart = start - seg->end;
    if (!(dot < -kSlop))
        return false;
    f32 denom = -dot;

    f32 distance = Dot(toStart, normal);
    if (!(distance >= 0.0f))
        return false;
    f32 deltaSq = LengthSq(delta);
    if (!(distance * distance <= deltaSq * denom * denom))
        return false;

    f32 along = -delta.x * toStart.y + delta.y * toStart.x;
    f32 slop = kSlop * denom;
    if (!InRange(along, -slop, slop + denom))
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

// Copies a contact member by member (the engine's own assignment).
inline void UnkCopyContact_710012ce70(UnkContact2D* to, const UnkContact2D& from) {
    to->point.x = from.point.x;
    to->point.y = from.point.y;
    to->point.z = from.point.z;
    to->normal_a.x = from.normal_a.x;
    to->normal_a.y = from.normal_a.y;
    to->normal_a.z = from.normal_a.z;
    to->normal_b.x = from.normal_b.x;
    to->normal_b.y = from.normal_b.y;
    to->normal_b.z = from.normal_b.z;
    to->param = from.param;
    to->flags = from.flags;
}

// The moving point against each edge of a closed outline: the earliest crossing within the step.
static inline bool SweepOutline(const UnkSweep2D* sweep, const CVector2D* corners, u64 count, UnkContact2D* out) {
    UnkContact2D best = {};
    best.SetParam(FLT_MAX);
    const CVector2D* corner = corners;
    for (u64 i = 0; i < count; ++i, ++corner) {
        const UnkSegment2D edge(*corner, corners[i + 1 == count ? 0 : static_cast<u32>(i + 1)]);
        UnkContact2D hit = {};
        if (SweepSegment(sweep, &edge, &hit) && hit.param < best.param)
            UnkCopyContact_710012ce70(&best, hit);
    }
    if (!(best.param <= 1.0f))
        return false;
    UnkCopyContact_710012ce70(out, best);
    return true;
}

bool fn_710012ce70(const UnkBox2D* box, const UnkVec2Result& step, const UnkSegment2D* seg, UnkContact2D* out) {
    if (IsNear(AlongNormal(seg, step), 0.0f, 1e-5f))
        return false;

    const f32 width = box->x1 - box->x0;
    const f32 height = box->y1 - box->y0;
    const CVector2D size{width, height};
    CVector2D corners[6] = {};
    s32 count = 0;
    fn_710012d4f0(&size, &seg->start, &seg->end, corners, &count);

    const CVector2D center = CVector2D{box->x0 + box->x1, box->y0 + box->y1} * 0.5f;
    const CVector2D moved{center.x + step.x, center.y + step.y};
    UnkSweep2D sweep;
    sweep.start = center;
    sweep.end = moved;
    sweep.delta = moved - center;
    UnkContact2D hit = {};
    if (count <= 0)
        return false;
    {
        CVector2D facing;
        if (!SweepOutline(&sweep, corners, static_cast<u32>(count), &hit))
            return false;
        // Only the segment's front stops the box.
        const UnkVec2Result normal = fn_7100125e78(seg);
        fn_710007b430(&facing, &hit.normal_b);
        if (!(DotNormal(facing, normal) > 0.0f))
            return false;
    }

    const CVector2D end = seg->end;
    const CVector2D start = seg->start;
    if (IsNear(end.x - start.x, 0.0f, 0.001f)) {
        // A vertical segment.
        f32 half = height * 0.5f;
        f32 low = start.y < end.y ? start.y : end.y;
        f32 high = start.y > end.y ? start.y : end.y;
        if (half + high == hit.point.y || low - half == hit.point.y)
            return false;
        out->SetPoint(start.x, ClampTo(hit.point.y, low, high));
    } else if (IsNear(end.y - start.y, 0.0f, 0.001f)) {
        // A horizontal one.
        f32 half = width * 0.5f;
        f32 low = start.x < end.x ? start.x : end.x;
        f32 high = start.x > end.x ? start.x : end.x;
        if (half + high == hit.point.x || low - half == hit.point.x)
            return false;
        out->SetPoint(ClampTo(hit.point.x, low, high), start.y);
    } else {
        // The box where it touches.
        UnkBox2D moved_box = *box;
        moved_box.x0 += hit.param * step.x;
        moved_box.y0 += hit.param * step.y;
        moved_box.x1 += hit.param * step.x;
        moved_box.y1 += hit.param * step.y;
        if (IsNear(hit.normal_b.x, 1.0f, 1e-5f)) {
            const CVector2D& corner = Below(start.x, end.x) ? seg->end : seg->start;
            out->SetPoint(corner.x, ClampTo(corner.y, moved_box.y0, moved_box.y1));
        } else if (IsNear(hit.normal_b.x, -1.0f, 1e-5f)) {
            const CVector2D& corner = Above(start.x, end.x) ? seg->end : seg->start;
            out->SetPoint(corner.x, ClampTo(corner.y, moved_box.y0, moved_box.y1));
        } else if (IsNear(hit.normal_b.y, 1.0f, 1e-5f)) {
            const CVector2D& corner = Below(start.y, end.y) ? seg->end : seg->start;
            out->SetPoint(ClampTo(corner.x, moved_box.x0, moved_box.x1), corner.y);
        } else if (IsNear(hit.normal_b.y, -1.0f, 1e-5f)) {
            const CVector2D& corner = Above(start.y, end.y) ? seg->end : seg->start;
            out->SetPoint(ClampTo(corner.x, moved_box.x0, moved_box.x1), corner.y);
        } else {
            const f32 half_height = height * 0.5f;
            const f32 half_width = width * 0.5f;
            const f32 neg_half_width = -half_width;
            const f32 neg_half_height = -half_height;
            const CVector2D point{hit.point.x, hit.point.y};
            out->SetPoint((hit.normal_b.x > 0.0f ? neg_half_width : half_width) + point.x,
                          (hit.normal_b.y > 0.0f ? neg_half_height : half_height) + point.y);
        }
    }
    out->SetParam(hit.param);
    out->SetNormalB(hit.normal_b);
    out->SetNormalA(-hit.normal_b);
    return true;
}
