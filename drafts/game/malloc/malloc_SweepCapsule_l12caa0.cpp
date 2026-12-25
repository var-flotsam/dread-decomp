// Unit 110 (malloc): sweeps a 2D point against a capsule (a segment with a radius) and fills the
// contact on a hit.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.

#include <math.h>

#include "base/math/UnkSegment2D.h"
#include "game/UnkContact2D.h"
#include "game/UnkSweep2D.h"
#include "game/UnkTU110.h"
#include "game/malloc.h"
#include "types.h"

using base::math::CVector2D;

// The squared length of the sweep's movement.
f32 fn_7100125a28(const UnkSweep2D* sweep);

inline f32 DistanceSq(const CVector2D& p, const CVector2D& q) {
    return (p.x - q.x) * (p.x - q.x) + (p.y - q.y) * (p.y - q.y);
}

// The first of the capsule's round ends that the sweep enters, the nearer one tried first: the start's offset
// from the end's centre and the (negated) smaller root of the crossing.
static inline bool FindEnd(const UnkSweep2D* sweep, const CVector2D (&ends)[2], f32 radius_sq, f32 delta_sq,
                           CVector2D& offset, f32& root) {
    const bool b_nearer = DistanceSq(ends[1], sweep->start) < DistanceSq(ends[0], sweep->start);
    const u32 order[2] = {b_nearer, !b_nearer};
    for (u32 i = 0; i < 2; ++i) {
        const CVector2D& end = ends[order[i]];
        offset.x = sweep->start.x - end.x;
        offset.y = sweep->start.y - end.y;
        // The start must be outside the circle.
        const f32 c = offset.x * offset.x + offset.y * offset.y - radius_sq;
        if (c < 0.0f)
            return false;
        const f32 half_b = offset.x * sweep->delta.x + offset.y * sweep->delta.y;
        const f32 disc = half_b * half_b - delta_sq * c;
        if (disc < 0.0f)
            continue;
        const f32 s = half_b + sqrtf(disc);
        root = -s;
        if (s <= 0.0f && delta_sq >= root)
            return true;
    }
    return false;
}

// The sweep against the capsule's round ends.
static inline bool SweepEnds(const UnkSweep2D* sweep, const CVector2D (&ends)[2], f32 radius_sq, UnkContact2D* out) {
    const f32 delta_sq = fn_7100125a28(sweep);
    if (delta_sq < 1.1920929e-07f)
        return false;
    CVector2D offset;
    f32 root;
    if (!FindEnd(sweep, ends, radius_sq, delta_sq, offset, root))
        return false;

    const f32 param = root / delta_sq;
    out->SetParam(param);
    out->SetPoint(param * sweep->delta.x + sweep->start.x, param * sweep->delta.y + sweep->start.y);
    f32 nx = offset.x + param * sweep->delta.x;
    f32 ny = offset.y + param * sweep->delta.y;
    const f32 len = sqrtf(nx * nx + ny * ny);
    if (len != 0.0f) {
        const f32 inv = 1.0f / len;
        nx = nx * inv;
        ny = inv * ny;
    }
    const CVector2D normal = {nx, ny};
    out->SetNormalB(normal);
    out->SetNormalA(fn_7100125a64(sweep));
    return true;
}

bool fn_710012caa0(const UnkSweep2D* sweep, const base::math::CVector2D* a, const base::math::CVector2D* b,
                   UnkContact2D* out, u32 flags, f32 radius) {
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
        closest.x += dx * t;
        closest.y += dy * t;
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
            side[0].x = ax - out_by.x;
            side[0].y = ay - out_by.y;
            side[1].x = bx - out_by.x;
            side[1].y = by - out_by.y;
        } else {
            side[0].x = out_by.x + bx;
            side[0].y = out_by.y + by;
            side[1].x = out_by.x + ax;
            side[1].y = out_by.y + ay;
        }
        const UnkSegment2D segment(side[0], side[1]);
        hit = fn_710012bcd0(sweep, &segment, out);
    }
    if (!hit && !SweepEnds(sweep, ends, radius_sq, out))
        return false;
    return true;
}
