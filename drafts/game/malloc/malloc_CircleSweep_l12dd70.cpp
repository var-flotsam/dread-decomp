// Unit 110 (malloc): the circle `a` moving by `step` against the circle `b`: a point swept against b
// grown by a's radius; on a hit the contact point is moved back toward b by a's radius.
// Names and layouts are placeholders.
#include <math.h>

#include "base/math/CVector.h"
#include "game/UnkCircle2D.h"
#include "game/UnkContact2D.h"
#include "game/UnkSweep2D.h"
#include "game/malloc.h"
#include "types.h"

using base::math::CVector2D;

bool fn_710012c840(const UnkSweep2D* sweep, const UnkCircle2D* circle, UnkContact2D* out, s32 mode);

bool fn_710012dd70(const UnkCircle2D* a, void* x5, const UnkCircle2D& b, UnkContactPoint* out) {
    const CVector2D* step = static_cast<const CVector2D*>(x5);
    f32 x = a->x;
    f32 y = a->y;
    UnkSweep2D sweep;
    sweep.start.x = x;
    sweep.start.y = y;
    f32 end_x = step->x + x;
    f32 end_y = step->y + y;
    sweep.end.x = end_x;
    sweep.end.y = end_y;
    sweep.delta.x = end_x - x;
    sweep.delta.y = end_y - y;

    f32 radius = a->radius + b.radius;
    f32 bx = b.x;
    f32 by = b.y;
    UnkCircle2D grown = b;
    grown.radius = radius;

    UnkContact2D* contact = reinterpret_cast<UnkContact2D*>(out);
    bool hit = fn_710012c840(&sweep, &grown, contact, 2);
    if (hit) {
        CVector2D at;
        fn_710007b430(&at, &contact->point);
        f32 dx = bx - at.x;
        f32 dy = by - at.y;
        f32 len = sqrtf(dx * dx + dy * dy);
        if (len != 0.0f) {
            f32 inv = 1.0f / len;
            dx *= inv;
            dy *= inv;
        }
        f32 r = a->radius;
        contact->flags |= 8;
        contact->point.x = contact->point.x + dx * r;
        contact->point.y = dy * r + contact->point.y;
        contact->point.z = contact->point.z + 0.0f;
    }
    return hit;
}
