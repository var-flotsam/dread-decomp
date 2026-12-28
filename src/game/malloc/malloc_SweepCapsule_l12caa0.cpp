// Unit 110 (malloc): sweeps a 2D point against a capsule (a segment with a radius) and fills the
// contact on a hit.
#include <math.h>

#include "base/math/CVectorOps.h"
#include "base/math/UnkSegment2D.h"
#include "game/UnkContact2D.h"
#include "game/UnkSweep2D.h"
#include "game/UnkTU110.h"
#include "game/malloc.h"
#include "types.h"

using base::math::CVector2D;

// The squared length of the sweep's movement.
f32 fn_7100125a28(const UnkSweep2D* sweep);

inline f32 DistanceSq_l12caa0(const CVector2D& p, const CVector2D& q) {
    return (p.x - q.x) * (p.x - q.x) + (p.y - q.y) * (p.y - q.y);
}

// The sweep against the capsule's round ends: the first one entered, the nearer one tried first.
static inline bool SweepEnds(const UnkSweep2D* sweep, const CVector2D (&ends)[2], f32 radius_sq, UnkContact2D* out) {
    const f32 delta_sq = fn_7100125a28(sweep);
    if (delta_sq < 1.1920929e-07f)
        return false;
    const bool b_nearer = DistanceSq_l12caa0(ends[1], sweep->start) < DistanceSq_l12caa0(ends[0], sweep->start);
    const u32 order[2] = {b_nearer, !b_nearer};
    for (u32 i = 0; i < 2; ++i) {
        // The start must be outside the circle.
        const CVector2D offset = sweep->start - ends[order[i]];
        const f32 c = LengthSq(offset) - radius_sq;
        if (c < 0.0f)
            return false;
        const f32 half_b = Dot(offset, sweep->delta);
        const f32 disc = half_b * half_b - delta_sq * c;
        if (disc < 0.0f)
            continue;
        const f32 s = half_b + sqrtf(disc);
        const f32 root = -s;
        if (s <= 0.0f && delta_sq >= root) {
            const f32 param = root / delta_sq;
            out->SetParam(param);
            out->SetPoint(param * sweep->delta.x + sweep->start.x, param * sweep->delta.y + sweep->start.y);
            CVector2D normal = offset + sweep->delta * param;
            const f32 len = Length(normal);
            if (len != 0.0f) {
                const f32 inv = 1.0f / len;
                normal.x = normal.x * inv;
                normal.y = inv * normal.y;
            }
            out->SetNormalB(normal);
            out->SetNormalA(fn_7100125a64(sweep));
            return true;
        }
    }
    return false;
}

bool fn_710012caa0(const UnkSweep2D* sweep, const base::math::CVector2D* a, const base::math::CVector2D* b,
                   f32 radius, UnkContact2D* out, u32 flags) {
    const f32 bx = b->x;
    const f32 by = b->y;
    const f32 ax = a->x;
    const f32 ay = a->y;
    const f32 px = sweep->start.x;
    const f32 py = sweep->start.y;
    const f32 dx = bx - ax;
    const f32 dy = by - ay;
    const f32 len_sq = dx * dx + dy * dy;

    // Closest point of the segment to the sweep's start.
    CVector2D closest = {ax, ay};
    if (!(len_sq < 1.4210855e-14f)) {
        f32 t = (dx * (px - ax) + dy * (py - ay)) / len_sq;
        t = !(t <= 0.0f) ? (!(t >= 1.0f) ? t : 1.0f) : 0.0f;
        closest = closest + CVector2D{dx, dy} * t;
    }
    const f32 dist_sq = (closest.x - px) * (closest.x - px) + (closest.y - py) * (closest.y - py);
    const f32 radius_sq = radius * radius;
    if (dist_sq <= radius_sq)
        return (flags & 2) == 0;

    const CVector2D ends[2] = {{ax, ay}, {bx, by}};
    // The side of the capsule that faces the start: the segment moved out by the radius.
    const f32 ex = ax - px;
    const f32 ey = ay - py;
    const f32 cross = dx * ey - dy * ex;
    bool hit = false;
    if (!(cross * cross <= radius_sq * len_sq)) {
        const f32 scale = radius / sqrtf(len_sq);
        const CVector2D out_by = {dy * scale, -(dx * scale)};
        CVector2D side[2] = {};
        if (cross < 0.0f) {
            side[0] = ends[0] - out_by;
            side[1] = ends[1] - out_by;
        } else {
            side[0] = out_by + ends[1];
            side[1] = out_by + ends[0];
        }
        const UnkSegment2D segment(side[0], side[1]);
        hit = fn_710012bcd0(sweep, &segment, out);
    }
    if (!hit && !SweepEnds(sweep, ends, radius_sq, out))
        return false;
    return true;
}
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
