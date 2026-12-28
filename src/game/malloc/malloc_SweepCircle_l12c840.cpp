// Unit 110 (2D geometry): a moving point against a circle. On a hit it fills the contact: the point,
// the normal at it, the opposite normal and the fraction of the path.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>

#include "base/math/CVectorOps.h"
#include "game/UnkCircle2D.h"
#include "game/UnkContact2D.h"
#include "game/UnkSweep2D.h"
#include "game/malloc.h"
#include "types.h"

using base::math::CVector2D;

static const f32 kDegenerateEpsilon = 1.1920929e-11f;

inline void UnkSetPoint_710012c840(UnkContact2D* out, const CVector2D& p) {
    out->point.x = p.x;
    out->point.y = p.y;
    out->point.z = 0.0f;
    out->flags |= 8;
}

// The normal, the opposite one and the fraction of the path.
inline void UnkSetNormals_710012c840(UnkContact2D* out, const UnkVec2Result& n, f32 t) {
    out->SetNormalA(n);
    out->SetNormalB(UnkVec2Result(-n.x, -n.y));
    out->SetParam(t);
}

bool fn_710012c840(const UnkSweep2D* sweep, const UnkCircle2D* circle, UnkContact2D* out, s32 mode) {
    const CVector2D delta = sweep->delta;
    const CVector2D start = sweep->start;

    // Starting inside the circle is a hit at the start, facing the travel, unless `mode` has bit 1.
    if (!(mode & 2)) {
        f32 radiusSq = circle->radius * circle->radius;
        const CVector2D toCentre{circle->x - start.x, circle->y - start.y};
        if (LengthSq(toCentre) < radiusSq) {
            UnkSetPoint_710012c840(out, start);
            UnkSetNormals_710012c840(out, fn_7100125a64(sweep), 0.0f);
            return true;
        }
    }

    // Solve |start + t * delta - centre| = radius for the first t.
    f32 a = LengthSq(delta);
    const CVector2D fromCentre{start.x - circle->x, start.y - circle->y};
    f32 b = 2.0f * Dot(delta, fromCentre);
    f32 c = LengthSq(fromCentre) - circle->radius * circle->radius;
    if (fabsf(a) <= kDegenerateEpsilon)
        return false;
    f32 disc = b * b - 4.0f * a * c;
    if (disc < 0.0f)
        return false;
    f32 t;
    if (disc == 0.0f) {
        t = -b / (2.0f * a);
    } else {
        f32 root = sqrtf(disc);
        f32 t1 = (-b + root) / (2.0f * a);
        f32 t2 = (-b - root) / (2.0f * a);
        t = t1 > t2 ? t2 : t1;
    }
    if (!(t >= 0.0f && t <= 1.0f))
        return false;

    const CVector2D hit = delta * t + start;
    CVector2D normal{circle->x - hit.x, circle->y - hit.y};
    if (!(Dot(delta, normal) > 0.0f))
        return false;

    out->SetPoint(hit.x, hit.y);
    Normalize(normal);
    UnkSetNormals_710012c840(out, UnkVec2Result(normal.x, normal.y), t);
    return true;
}
