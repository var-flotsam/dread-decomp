// Unit 110 (malloc): sweeps a 2D point against a capsule (a segment with a radius) and fills the
// contact on a hit. Names and layouts are placeholders.

#include <math.h>

#include "base/math/UnkSegment2D.h"
#include "game/UnkContact2D.h"
#include "game/UnkSweep2D.h"
#include "game/UnkTU110.h"
#include "game/malloc.h"
#include "types.h"

f32 fn_7100125a28(char* p0);

bool fn_710012caa0(const UnkSweep2D* sweep, const base::math::CVector2D* a, const base::math::CVector2D* b,
                   UnkContact2D* out, u32 flags, f32 radius) {
    f32 bx = b->x;
    f32 by = b->y;
    f32 ax = a->x;
    f32 ay = a->y;
    f32 dx = bx - ax;
    f32 dy = by - ay;
    f32 px = sweep->start.x;
    f32 py = sweep->start.y;
    f32 len_sq = dx * dx + dy * dy;

    // Closest point of the segment to the sweep's start.
    f32 cx = ax;
    f32 cy = ay;
    if (!(len_sq < 1.4210855e-14f)) {
        f32 t = (dx * (px - ax) + dy * (py - ay)) / len_sq;
        f32 clamped = !(t >= 1.0f) ? t : 1.0f;
        t = t <= 0.0f ? 0.0f : clamped;
        cx = ax + dx * t;
        cy = ay + dy * t;
    }
    f32 radius_sq = radius * radius;
    if ((cx - px) * (cx - px) + (cy - py) * (cy - py) <= radius_sq)
        return (flags & 2) == 0;

    base::math::CVector2D ends[2];
    ends[0].x = ax;
    ends[0].y = ay;
    ends[1].x = bx;
    ends[1].y = by;

    // The side of the capsule facing the start: the segment moved out by the radius.
    f32 cross = dx * (ay - py) - dy * (ax - px);
    if (!(cross * cross <= radius_sq * len_sq)) {
        f32 scale = radius / sqrtf(len_sq);
        f32 ox = dx * scale;
        f32 oy = dy * scale;
        base::math::CVector2D from;
        base::math::CVector2D to;
        if (cross >= 0.0f) {
            from.x = oy + bx;
            from.y = by - ox;
            to.x = oy + ax;
            to.y = ay - ox;
        } else {
            from.x = ax - oy;
            from.y = ox + ay;
            to.x = bx - oy;
            to.y = ox + by;
        }
        UnkSegment2D side(from, to);
        if (fn_710012bcd0(sweep, &side, out))
            return true;
    }

    // The round ends, the nearer one first.
    f32 delta_sq = fn_7100125a28((char*)sweep);
    if (delta_sq < 1.1920929e-07f)
        return false;
    px = sweep->start.x;
    py = sweep->start.y;
    bool b_nearer = (bx - px) * (bx - px) + (by - py) * (by - py) < (ax - px) * (ax - px) + (ay - py) * (ay - py);
    f32 t;
    f32 off_x;
    f32 off_y;
    bool hit = false;
    u32 which = b_nearer;
    for (s32 i = 0; i < 2; ++i, which = !b_nearer) {
        off_x = sweep->start.x - ends[which].x;
        off_y = sweep->start.y - ends[which].y;
        // The start must be outside the circle.
        f32 c = off_x * off_x + off_y * off_y - radius_sq;
        if (c < 0.0f)
            return false;
        f32 half_b = off_x * sweep->delta.x + off_y * sweep->delta.y;
        f32 disc = half_b * half_b - delta_sq * c;
        if (disc < 0.0f)
            continue;
        f32 s = half_b + sqrtf(disc);
        t = -s;
        if (s <= 0.0f && delta_sq >= t) {
            hit = true;
            break;
        }
    }
    if (!hit)
        return false;

    f32 param = t / delta_sq;
    out->SetParam(param);
    out->SetPoint(param * sweep->delta.x + sweep->start.x, param * sweep->delta.y + sweep->start.y);
    f32 nx = off_x + param * sweep->delta.x;
    f32 ny = off_y + param * sweep->delta.y;
    f32 len = sqrtf(nx * nx + ny * ny);
    if (len != 0.0f) {
        f32 inv = 1.0f / len;
        nx = nx * inv;
        ny = inv * ny;
    }
    base::math::CVector2D normal;
    normal.x = nx;
    normal.y = ny;
    out->SetNormalB(normal);
    out->SetNormalA(fn_7100125a64(sweep));
    return true;
}
