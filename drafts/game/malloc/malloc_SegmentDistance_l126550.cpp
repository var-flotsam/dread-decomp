// Unit 110 (2D geometry): the closest points of two segments, their squared distance and where
// along each segment they lie. Names and layouts are placeholders.
#include "base/math/CVector.h"
#include "base/math/CVectorOps.h"
#include "base/math/UnkSegment2D.h"
#include "game/UnkTU53.h"
#include "types.h"

using base::math::CVector2D;
using base::math::CVector3D;

// Whether a coordinate difference is zero within a thousandth.
static inline bool NearZero(f32 v) {
    const f32 tolerance = 0.001f;
    return v + -tolerance <= 0.0f && v + tolerance >= 0.0f;
}

// The squared distance from `point` to the segment `start`-`end` (in the plane), with the closest
// point and where along the segment it lies.
static inline f32 PointSegmentDistance(const CVector2D& start, const CVector2D& end, const CVector2D& point,
                                       CVector2D* closest, f32* t) {
    CVector3D nearest;
    nearest.x = 0.0f;
    nearest.y = 0.0f;
    nearest.z = 0.0f;
    CVector3D a;
    a.x = start.x;
    a.y = start.y;
    a.z = 0.0f;
    CVector3D b;
    b.x = end.x;
    b.y = end.y;
    b.z = 0.0f;
    CVector3D p;
    p.x = point.x;
    p.y = point.y;
    p.z = 0.0f;
    f32 dist = fn_7100076640(reinterpret_cast<const UnkVec3_71001262e0*>(&a),
                             reinterpret_cast<const UnkVec3_71001262e0*>(&b),
                             reinterpret_cast<const UnkVec3_71001262e0*>(&p),
                             reinterpret_cast<UnkVec3_71001262e0*>(&nearest), t);
    closest->x = nearest.x;
    closest->y = nearest.y;
    return dist;
}

void fn_7100126550(const UnkSegment2D* seg1, const UnkSegment2D* seg2, f32* dist, f32* s, f32* t,
                   CVector2D* closest1, CVector2D* closest2) {
    f32 d1x = seg1->end.x - seg1->start.x;
    f32 d1y = seg1->end.y - seg1->start.y;
    bool point1 = NearZero(d1x) && NearZero(d1y);
    f32 d2x = seg2->end.x - seg2->start.x;
    f32 d2y = seg2->end.y - seg2->start.y;
    bool point2 = NearZero(d2x) && NearZero(d2y);

    if (point1 && point2) {
        f32 rx = seg1->start.x - seg2->start.x;
        f32 ry = seg1->start.y - seg2->start.y;
        *dist = rx * rx + ry * ry;
        *s = 0.0f;
        closest1->x = seg1->start.x;
        closest1->y = seg1->start.y;
    } else if (point1) {
        *dist = PointSegmentDistance(seg2->start, seg2->end, seg1->start, closest2, t);
        *s = 0.0f;
        closest1->x = seg1->start.x;
        closest1->y = seg1->start.y;
        return;
    } else if (point2) {
        *dist = PointSegmentDistance(seg1->start, seg1->end, seg2->start, closest1, s);
    } else {
        f32 rx = seg1->start.x - seg2->start.x;
        f32 ry = seg1->start.y - seg2->start.y;
        f64 a = d1x * d1x + d1y * d1y;
        f64 b = d1x * d2x + d1y * d2y;
        f64 c = d1x * rx + d1y * ry;
        f64 e = d2x * d2x + d2y * d2y;
        f64 f = d2x * rx + d2y * ry;
        f64 denom = a * e - b * b;
        f64 sN = 0.0, sD = denom;
        f64 tN, tD;
        if (denom < 1e-8) {
            sD = 1.0;
            tN = f;
            tD = e;
        } else {
            f64 num = b * f - e * c;
            if (num < 0.0) {
                tN = f;
                tD = e;
            } else if (num > sD) {
                sN = sD;
                tN = f + b;
                tD = e;
            } else {
                sN = num;
                tN = a * f - b * c;
                tD = denom;
            }
        }
        if (tN < 0.0) {
            tN = 0.0;
            if (-c < 0.0)
                sN = 0.0;
            else if (-c > a)
                sN = sD;
            else {
                sN = -c;
                sD = a;
            }
        } else if (tN > tD) {
            tN = tD;
            if (-c + b < 0.0)
                sN = 0.0;
            else if (-c + b > a)
                sN = sD;
            else {
                sN = -c + b;
                sD = a;
            }
        }
        f64 sc = __builtin_fabs(sN) < 1e-8 ? 0.0 : sN / sD;
        f64 tc = __builtin_fabs(tN) < 1e-8 ? 0.0 : tN / tD;
        *s = sc;
        *t = tc;
        const CVector2D on1 = seg1->start * (f32)(1.0 - sc) + seg1->end * (f32)sc;
        closest1->y = on1.y;
        closest1->x = on1.x;
        const CVector2D on2 = seg2->start * (f32)(1.0 - tc) + seg2->end * (f32)tc;
        closest2->x = on2.x;
        closest2->y = on2.y;
        f32 dx = closest1->x - closest2->x;
        f32 dy = closest1->y - closest2->y;
        *dist = dx * dx + dy * dy;
        return;
    }
    *t = 0.0f;
    closest2->x = seg2->start.x;
    closest2->y = seg2->start.y;
}
