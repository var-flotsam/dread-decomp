// Unit 110 (malloc): an aligned box moving by `step` against a segment. The box's outline swept along the
// segment is walked edge by edge for the earliest crossing of the box centre's path; the contact point is then
// placed on the segment.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <float.h>
#include <math.h>

#include "base/math/CVector.h"
#include "base/math/UnkSegment2D.h"
#include "game/UnkBox2D.h"
#include "game/UnkContact2D.h"
#include "game/malloc.h"
#include "types.h"

using base::math::CVector2D;
using base::math::CVector3D;

// The outline of a box of `size` swept from `a` to `b`: up to six corners, written to `out`.
void fn_710012d4f0(const CVector2D* size, const CVector2D* a, const CVector2D* b, CVector2D* out, s32* count);

static inline bool IsNear(f32 v, f32 target, f32 eps) {
    return v + eps >= target && v - eps <= target;
}

static inline f32 ClampTo(f32 v, f32 lo, f32 hi) {
    f32 r = v >= hi ? hi : v;
    return v > lo ? r : lo;
}

// How far `step` goes along the segment's normal.
static inline f32 Along(const UnkSegment2D* seg, const UnkVec2Result& step) {
    UnkVec2Result normal = fn_7100125e78(seg);
    return step.x * normal.x + step.y * normal.y;
}

// Whether `n`, projected to 2D, points along the segment's normal.
static inline bool Faces(const UnkSegment2D* seg, const CVector3D& n) {
    UnkVec2Result normal = fn_7100125e78(seg);
    CVector2D facing;
    fn_710007b430(&facing, &n);
    return facing.x * normal.x + facing.y * normal.y > 0.0f;
}

bool fn_710012ce70(const UnkBox2D* box, const UnkVec2Result& step, const UnkSegment2D* seg, UnkContact2D* out) {
    if (IsNear(Along(seg, step), 0.0f, 1e-5f))
        return false;

    f32 w = box->x1 - box->x0;
    f32 h = box->y1 - box->y0;
    CVector2D size;
    size.x = w;
    size.y = h;
    CVector2D corners[6] = {};
    s32 count = 0;
    fn_710012d4f0(&size, &seg->start, &seg->end, corners, &count);

    UnkContact2D hit = {};

    f32 cx = (box->x0 + box->x1) * 0.5f;
    f32 cy = (box->y0 + box->y1) * 0.5f;
    f32 dx = (cx + step.x) - cx;
    f32 dy = (cy + step.y) - cy;
    f32 lensq = dx * dx + dy * dy;
    const f32 kEps = 1.1920929e-05f;

    UnkContact2D best = {};
    best.SetParam(FLT_MAX);
    for (s32 i = 0; i < count; i++) {
        s32 next = i == count - 1 ? 0 : i + 1;
        UnkSegment2D edge(corners[i], corners[next]);
        f32 ex = edge.start.x - edge.end.x;
        f32 ey = edge.start.y - edge.end.y;
        f32 den = dx * ey - dy * ex;
        if (den < -kEps) {
            f32 rx = cx - edge.end.x;
            f32 ry = cy - edge.end.y;
            f32 nx = ey;
            f32 ny = -ex;
            f32 num = rx * nx + ry * ny;
            f32 neg = -den;
            f32 cross = dy * rx - dx * ry;
            f32 t = num / neg;
            if (num >= 0.0f && num * num <= lensq * neg * neg && cross >= den * kEps &&
                cross <= den * -kEps - den && t <= 1.0f) {
                f32 len = sqrtf(lensq);
                f32 elen = sqrtf(nx * nx + ny * ny);
                if (elen != 0.0f) {
                    nx /= elen;
                    ny /= elen;
                }
                if (t < best.param) {
                    UnkContact2D c = {};
                    c.SetPoint(cx + dx * t, cy + dy * t);
                    CVector2D dir;
                    dir.x = dx / len;
                    dir.y = dy / len;
                    c.SetNormalA(dir);
                    CVector2D n;
                    n.x = nx;
                    n.y = ny;
                    c.SetNormalB(n);
                    c.SetParam(t);
                    best = c;
                }
            }
        }
    }
    if (best.param > 1.0f)
        return false;
    hit = best;

    if (!Faces(seg, hit.normal_b))
        return false;

    f32 sx0 = seg->start.x;
    f32 sy0 = seg->start.y;
    f32 sx1 = seg->end.x;
    f32 sy1 = seg->end.y;
    if (IsNear(sx1 - sx0, 0.0f, 0.001f)) {
        f32 half = h *0.5f;
        f32 lo = sy0 < sy1 ? sy0 : sy1;
        f32 hi = sy0 > sy1 ? sy0 : sy1;
        if (half + hi == hit.point.y)
            return false;
        if (lo - half == hit.point.y)
            return false;
        out->SetPoint(sx0, ClampTo(hit.point.y, lo, hi));
    } else if (IsNear(sy1 - sy0, 0.0f, 0.001f)) {
        f32 half = w *0.5f;
        f32 lo = sx0 < sx1 ? sx0 : sx1;
        f32 hi = sx0 > sx1 ? sx0 : sx1;
        if (half + hi == hit.point.x)
            return false;
        if (lo - half == hit.point.x)
            return false;
        out->SetPoint(ClampTo(hit.point.x, lo, hi), sy0);
    } else {
        f32 t = hit.param;
        f32 nbx = hit.normal_b.x;
        if (IsNear(nbx, 1.0f, 1e-5f)) {
            const CVector2D* p = sx0 < sx1 ? &seg->end : &seg->start;
            out->SetPoint(p->x, ClampTo(p->y, box->y0 + t * step.y, box->y1 + t * step.y));
        } else if (IsNear(nbx, -1.0f, 1e-5f)) {
            const CVector2D* p = sx0 > sx1 ? &seg->end : &seg->start;
            out->SetPoint(p->x, ClampTo(p->y, box->y0 + t * step.y, box->y1 + t * step.y));
        } else {
            f32 nby = hit.normal_b.y;
            if (IsNear(nby, 1.0f, 1e-5f)) {
                const CVector2D* p = sy0 < sy1 ? &seg->end : &seg->start;
                out->SetPoint(ClampTo(p->x, box->x0 + t * step.x, box->x1 + t * step.x), p->y);
            } else if (IsNear(nby, -1.0f, 1e-5f)) {
                const CVector2D* p = sy0 > sy1 ? &seg->end : &seg->start;
                out->SetPoint(ClampTo(p->x, box->x0 + t * step.x, box->x1 + t * step.x), p->y);
            } else {
                f32 x = (nbx > 0.0f ? w *-0.5f : w *0.5f) + hit.point.x;
                f32 y = (nby > 0.0f ? h *-0.5f : h *0.5f) + hit.point.y;
                out->SetPoint(x, y);
            }
        }
    }
    out->SetNormalB(hit.normal_b);
    CVector3D back;
    back.x = -hit.normal_b.x;
    back.y = -hit.normal_b.y;
    back.z = -hit.normal_b.z;
    out->SetNormalA(back);
    out->SetParam(hit.param);
    return true;
}
