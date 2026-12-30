// CAbilityGhostAura unit: appends a position to the trail when it lies more than 0.1 from the last one,
// adding the step to the distance walked.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "game/UnkGhostAuraPoint_l308a90.h"
#include "game/UnkVec3fOps.h"
#include "game/UnkXformNode.h"
#include "types.h"

// CRntVector's append, growing to the next multiple of the step when full.
static void Append(UnkGhostAuraPoints_l308a90* trail, const UnkGhostAuraPoint_l308a90& value) {
    u32 n = trail->count;
    u32 cap = trail->capacity;
    u32 new_capacity = cap;
    if (cap <= n && trail->step != 0)
        new_capacity = (n / trail->step + 1) * trail->step;
    if ((s32)n >= (s32)new_capacity)
        for (;;) {
        }
    UnkGhostAuraPoint_l308a90* p;
    if (cap < new_capacity) {
        p = static_cast<UnkGhostAuraPoint_l308a90*>(
            trail->allocator->Allocate((u64)new_capacity * sizeof(UnkGhostAuraPoint_l308a90), 8, trail->flags));
        if (trail->data) {
            UnkGhostAuraPoint_l308a90* src = trail->data;
            UnkGhostAuraPoint_l308a90* dst = p;
            for (u32 i = 0; i < trail->count; ++i, ++dst, ++src)
                new (dst) UnkGhostAuraPoint_l308a90(*src);
            trail->allocator->Free(trail->data);
        }
        n = trail->count;
        trail->data = p;
        trail->capacity = new_capacity;
    } else {
        p = trail->data;
    }
    new (&p[n]) UnkGhostAuraPoint_l308a90(value);
    ++trail->count;
}

bool fn_7100308a90(const base::math::Vector3* pos, bool flag, f32* walked, UnkGhostAuraPoints_l308a90* trail) {
    if (trail->count == 0)
        return false;
    f32 step = Distance(trail->data[trail->count - 1].pos, *pos);
    if (!(step > 0.1f))
        return false;
    *walked += step;
    UnkGhostAuraPoint_l308a90 point(*pos, *walked, flag);
    Append(trail, point);
    return true;
}
