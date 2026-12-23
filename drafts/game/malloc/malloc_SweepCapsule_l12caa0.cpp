// Unit 110 (malloc): sweeps a 2D point against a capsule (a segment with a radius) and fills the
// contact on a hit. Names and layouts are placeholders.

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

// The sweep against the capsule's round ends, the nearer one first.
static inline bool SweepEnds(const UnkSweep2D* sweep, const CVector2D (&ends)[2], f32 radius_sq, UnkContact2D* out) {
    const f32 delta_sq = fn_7100125a28(sweep);
    if (delta_sq < 1.1920929e-07f)
        return false;
    const bool b_nearer = DistanceSq(ends[1], sweep->start) < DistanceSq(ends[0], sweep->start);
    const u32 order[2] = {b_nearer, !b_nearer};
    bool hit = false;
    f32 off_x;
    f32 off_y;
    f32 s;
    for (u32 i = 0; i < 2 && !hit; ++i) {
        const u32 index = order[i];
        off_x = sweep->start.x - ends[index].x;
        off_y = sweep->start.y - ends[index].y;
        // The start must be outside the circle.
        const f32 c = off_x * off_x + off_y * off_y - radius_sq;
        if (c < 0.0f)
            return false;
        const f32 half_b = off_x * sweep->delta.x + off_y * sweep->delta.y;
        const f32 disc = half_b * half_b - delta_sq * c;
        if (disc < 0.0f)
            continue;
        s = half_b + sqrtf(disc);
        hit = s <= 0.0f && delta_sq >= -s;
    }
    if (!hit)
        return false;

    const f32 param = -s / delta_sq;
    out->SetParam(param);
    out->SetPoint(param * sweep->delta.x + sweep->start.x, param * sweep->delta.y + sweep->start.y);
    f32 nx = off_x + param * sweep->delta.x;
    f32 ny = off_y + param * sweep->delta.y;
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
    f32 cy = ay;
    f32 cx = ax;
    if (!(len_sq < 1.4210855e-14f)) {
        f32 t = (dx * (px - ax) + dy * (py - ay)) / len_sq;
        t = !(t <= 0.0f) ? (!(t >= 1.0f) ? t : 1.0f) : 0.0f;
        cx = ax + dx * t;
        cy = ay + dy * t;
    }
    const f32 dist_sq = (cx - px) * (cx - px) + (cy - py) * (cy - py);
    const f32 radius_sq = radius * radius;
    if (dist_sq <= radius_sq)
        return (flags & 2) == 0;

    const CVector2D ends[2] = {{ax, ay}, {bx, by}};
    // The side of the capsule that faces the start: the segment moved out by the radius.
    const f32 cross = dx * (ay - py) - dy * (ax - px);
    bool hit = false;
    if (!(cross * cross <= radius_sq * len_sq)) {
        const f32 scale = radius / sqrtf(len_sq);
        const f32 ox = dx * scale;
        const f32 oy = dy * scale;
        CVector2D side[2] = {};
        if (cross < 0.0f) {
            side[0].x = ax - oy;
            side[0].y = ox + ay;
            side[1].x = bx - oy;
            side[1].y = ox + by;
        } else {
            side[0].x = oy + bx;
            side[0].y = by - ox;
            side[1].x = oy + ax;
            side[1].y = ay - ox;
        }
        const UnkSegment2D segment(side[0], side[1]);
        hit = fn_710012bcd0(sweep, &segment, out);
    }
    if (!hit && !SweepEnds(sweep, ends, radius_sq, out))
        return false;
    return true;
}
