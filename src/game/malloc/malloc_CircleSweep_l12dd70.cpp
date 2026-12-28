// Unit 110 (malloc): the circle `a` moving by `step` against the circle `b`: a point swept against b
// grown by a's radius; on a hit the contact point is moved toward b's centre by a's radius.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>

#include "base/math/CVector.h"
#include "game/UnkCircle2D.h"
#include "game/UnkContact2D.h"
#include "game/UnkSweep2D.h"
#include "game/malloc.h"
#include "types.h"

using base::math::CVector2D;
using base::math::CVector3D;


// NON_MATCHING(minor): the same instructions in another order or with other registers; proved equivalent by tools/equiv_test.py.
bool fn_710012dd70(const UnkCircle2D* a, void* x5, const UnkCircle2D& b, UnkContactPoint* out) {
    const CVector2D* step = static_cast<const CVector2D*>(x5);
    UnkContact2D* contact = reinterpret_cast<UnkContact2D*>(out);
    UnkSweep2D sweep;
    const CVector2D start = {a->x, a->y};
    const CVector2D end = {start.x + step->x, start.y + step->y};
    sweep.start = start;
    sweep.end = end;
    sweep.delta.x = end.x - start.x;
    sweep.delta.y = end.y - start.y;

    const f32 radius = a->radius + b.radius;
    UnkCircle2D grown;
    grown.x = b.x;
    grown.y = b.y;
    grown.radius = radius;
    const CVector2D center = {grown.x, grown.y};

    const bool hit = fn_710012c840(&sweep, &grown, contact, 2);
    if (hit) {
        CVector2D at;
        fn_710007b430(&at, &contact->point);
        f32 dx = center.x - at.x;
        f32 dy = center.y - at.y;
        const f32 len = sqrtf(dx * dx + dy * dy);
        if (len != 0.0f) {
            const f32 inv = 1.0f / len;
            dx *= inv;
            dy *= inv;
        }
        const CVector3D offset = {dx * a->radius, dy * a->radius, 0.0f};
        CVector3D point;
        point.x = contact->point.x + offset.x;
        point.y = offset.y + contact->point.y;
        point.z = contact->point.z + offset.z;
        contact->SetPoint(point);
    }
    return hit;
}
