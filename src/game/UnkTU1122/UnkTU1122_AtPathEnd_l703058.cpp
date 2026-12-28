// Unit 1122 of tools/tu_map.py: whether the owner's movement is within two units of the end of the path it goes
// to, the first point or, going backwards, the last leg's end; true when the path has no legs.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/UnkSegment2D.h"
#include "game/CEnemyMovement.h"
#include "game/UnkTU1122.h"
#include "types.h"

using base::math::CVector2D;

// The squared distance in the plane.
static inline f32 DistSq(const base::math::Vector3& a, CVector2D b) {
    f32 dx = a.x - b.x;
    f32 dy = a.y - b.y;
    return dx * dx + dy * dy;
}

// NON_MATCHING(minor): the same instructions in another order or with other registers; proved equivalent by tools/equiv_test.py.
bool fn_7100703058(UnkHandler_l702ec4* self) {
    s32 backwards = self->backwards.has ? self->backwards.value : 0;
    UnkMovement_l702ec4* movement = self->owner->movement;
    u32 mode = fn_71010cc3a4(movement);
    const UnkPath_l702ec4* path = &self->owner->follower->path;
    u32 count = path->count;
    u32 open = path->Open();
    u32 legs = count - open;
    if (legs == 0)
        return true;

    const UnkMoveState_l702ec4* state = mode == 1 ? &movement->state : nullptr;
    base::math::Vector3 position = state->position;
    if (backwards) {
        u32 last = legs - 1;
        const UnkPathPoint_l702ec4* points = path->points;
        UnkSegment2D leg(points[last].pos, (open ? &points[legs] : &points[0])->pos);
        if (DistSq(position, leg.end) <= 4.0f)
            return true;
    } else {
        const UnkPathPoint_l702ec4* points = path->points;
        UnkSegment2D leg(points->pos, (count == 1 ? points : points + 1)->pos);
        if (DistSq(position, leg.start) <= 4.0f)
            return true;
    }
    return false;
}
