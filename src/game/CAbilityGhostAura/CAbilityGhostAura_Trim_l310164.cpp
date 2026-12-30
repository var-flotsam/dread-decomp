// CAbilityGhostAura unit: finds the first trail point recorded past distance `walked`, moves it back along
// the trail to exactly that distance and drops the points after it.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>
#include <new>

#include "base/global/CRntVector.h"
#include "game/CAbilityGhostAura.h"
#include "game/UnkGhostAuraPoint_l308a90.h"
#include "game/UnkVec3fOps.h"
#include "types.h"

struct UnkGhostAuraEntry_b0040;
void fn_7100314c88(base::global::CRntVector<UnkGhostAuraEntry_b0040>* self, u32 n);

// The trail's element at `index`, growing the trail to hold it when it grows on access.
static inline UnkGhostAuraPoint_l308a90& At(UnkGhostAuraPoints_l308a90* trail, u32 index) {
    if (trail->grow_on_access && index >= trail->count) {
        u32 cap = trail->capacity;
        if (cap <= index && trail->step != 0) {
            u32 new_capacity = trail->GrownCapacity(index);
            if (cap < new_capacity) {
                auto* p = static_cast<UnkGhostAuraPoint_l308a90*>(trail->allocator->Allocate(
                    (u64)new_capacity * sizeof(UnkGhostAuraPoint_l308a90), 8, trail->flags));
                if (trail->data) {
                    UnkGhostAuraPoint_l308a90* src = trail->data;
                    UnkGhostAuraPoint_l308a90* dst = p;
                    for (u32 i = 0; i < trail->count; ++i, ++dst, ++src)
                        new (dst) UnkGhostAuraPoint_l308a90(*src);
                    trail->allocator->Free(trail->data);
                }
                trail->data = p;
                trail->capacity = new_capacity;
            }
        }
        fn_7100314c88(reinterpret_cast<base::global::CRntVector<UnkGhostAuraEntry_b0040>*>(trail), index + 1);
    }
    return trail->data[index];
}

static inline void Trim(UnkSelf_710030c0c0* self, UnkGhostAuraPoints_l308a90* trail, f32 walked) {
    for (u32 i = 1; i < trail->count; ++i) {
        UnkGhostAuraPoint_l308a90& prev = At(trail, i - 1);
        UnkGhostAuraPoint_l308a90& next = At(trail, i);
        if (next.distance > walked) {
            UnkGhostAuraPoint_l308a90& cur = trail->data[i];
            cur.pos = prev.pos + Normalized(cur.pos - prev.pos) * (walked - prev.distance);
            next.distance = walked;
            cur.field_0x11 = false;
            cur.field_0x10 = fn_710030b8b4(self, &cur.pos, nullptr);
            if (i < trail->count - 1)
                trail->count = i + 1;
            return;
        }
    }
}

void fn_7100310164(UnkSelf_710030c0c0* self, void* points, f32 walked) {
    Trim(self, static_cast<UnkGhostAuraPoints_l308a90*>(points), walked);
}
