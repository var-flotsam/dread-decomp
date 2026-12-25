// Unit 110 (2D geometry): the closest points of two segments, their squared distance and where
// along each segment they lie.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/CVectorOps.h"
#include "base/math/UnkSegment2D.h"
#include "game/UnkTU53.h"
#include "types.h"

using base::math::CVector2D;

// A 3D vector built in place from a 2D one (z = 0) or from three components.
struct UnkVec3_71001262e0 {
    f32 x;
    f32 y;
    f32 z;
    UnkVec3_71001262e0(f32 x_, f32 y_, f32 z_) : x(x_), y(y_), z(z_) {}
    explicit UnkVec3_71001262e0(const CVector2D& v) : x(v.x), y(v.y), z(0.0f) {}
};

static inline void CopyPoint(CVector2D* out, const CVector2D& point) {
    out->x = point.x;
    out->y = point.y;
}

// Whether a coordinate difference is zero within a thousandth.
static inline bool NearZero(f32 v) {
    const f32 tolerance = 0.001f;
    return v + -tolerance <= 0.0f && v + tolerance >= 0.0f;
}

// The squared distance from `point` to a segment (in the plane), with the closest point and where
// along the segment it lies.
static inline f32 PointSegmentDistance(const UnkSegment2D& segment, const CVector2D& point, CVector2D* closest,
                                       f32* fraction) {
    UnkVec3_71001262e0 nearest(0.0f, 0.0f, 0.0f);
    UnkVec3_71001262e0 a(segment.start);
    UnkVec3_71001262e0 b(segment.end);
    UnkVec3_71001262e0 p(point);
    f32 dist = fn_7100076640(&a, &b, &p, &nearest, fraction);
    closest->x = nearest.x;
    closest->y = nearest.y;
    return dist;
}

void fn_7100126550(const UnkSegment2D* seg1, const UnkSegment2D* seg2, f32* dist, f32* s, f32* t,
                   CVector2D* closest1, CVector2D* closest2) {
    const CVector2D u = seg1->end - seg1->start;
    bool point1 = NearZero(u.x) && NearZero(u.y);
    const CVector2D v = seg2->end - seg2->start;
    bool point2 = NearZero(v.x) && NearZero(v.y);

    if (point1 && point2) {
        *dist = LengthSq(seg1->start - seg2->start);
        *s = 0.0f;
        CopyPoint(closest1, seg1->start);
        *t = 0.0f;
        CopyPoint(closest2, seg2->start);
        return;
    }
    if (point1) {
        *dist = PointSegmentDistance(*seg2, seg1->start, closest2, t);
        *s = 0.0f;
        CopyPoint(closest1, seg1->start);
        return;
    }
    if (point2) {
        *dist = PointSegmentDistance(*seg1, seg2->start, closest1, s);
        *t = 0.0f;
        CopyPoint(closest2, seg2->start);
        return;
    }

    const CVector2D w = seg1->start - seg2->start;
    f64 uu = Dot(u, u);
    f64 uv = Dot(u, v);
    f64 vv = Dot(v, v);
    f64 uw = Dot(u, w);
    f64 vw = Dot(v, w);
    f64 denom = uu * vv - uv * uv;
    // Each fraction as a numerator over a denominator, both clamped to the segments' ends.
    f64 tN, tD = denom;
    f64 sN, sD = denom;
    if (denom < 1e-8) {
        // Nearly parallel: start from the first segment's start.
        sN = 0.0;
        sD = 1.0;
        tN = vw;
        tD = vv;
    } else {
        sN = uv * vw - vv * uw;
        tN = uu * vw - uv * uw;
        if (sN < 0.0) {
            sN = 0.0;
            tN = vw;
            tD = vv;
        } else if (sN > sD) {
            sN = sD;
            tN = vw + uv;
            tD = vv;
        }
    }
    if (tN < 0.0) {
        tN = 0.0;
        if (-uw < 0.0) {
            sN = 0.0;
        } else if (-uw > uu) {
            sN = sD;
        } else {
            sN = -uw;
            sD = uu;
        }
    } else if (tN > tD) {
        tN = tD;
        if (-uw + uv < 0.0) {
            sN = 0.0;
        } else if (-uw + uv > uu) {
            sN = sD;
        } else {
            sN = -uw + uv;
            sD = uu;
        }
    }
    f64 sc = __builtin_fabs(sN) < 1e-8 ? 0.0 : sN / sD;
    f64 tc = __builtin_fabs(tN) < 1e-8 ? 0.0 : tN / tD;
    *s = sc;
    *t = tc;
    *closest1 = seg1->start * (f32)(1.0 - sc) + seg1->end * (f32)sc;
    *closest2 = seg2->start * (f32)(1.0 - tc) + seg2->end * (f32)tc;
    *dist = LengthSq(*closest1 - *closest2);
}
