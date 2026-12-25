// CAbilityGhostAura unit: drops the trail points that lie on a straight line between their neighbours, from
// distance `walked` on, and probes the points that remain, moving those that the probe corrects.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>
#include <new>

#include "base/global/CRntVector.h"
#include "base/math/Vector3.h"
#include "game/CAbilityGhostAura.h"
#include "game/UnkVec3fOps.h"
#include "types.h"

// One recorded position, with the distance walked when it was recorded.
struct UnkGhostAuraTrailPoint_l310164 {
    base::math::Vector3 pos;
    f32 walked;
    bool field_0x10;
    bool field_0x11;
};

using UnkGhostAuraTrail_l310164 = base::global::CRntVector<UnkGhostAuraTrailPoint_l310164>;

struct UnkGhostAuraEntry_b0040;
void fn_7100314c88(base::global::CRntVector<UnkGhostAuraEntry_b0040>* self, u32 n);

// The trail's element at `index`, growing the trail to hold it when it grows on access.
static inline UnkGhostAuraTrailPoint_l310164& At(UnkGhostAuraTrail_l310164& trail, u32 index) {
    if (trail.grow_on_access && index >= trail.count) {
        u32 cap = trail.capacity;
        if (cap <= index && trail.step != 0) {
            u32 new_capacity = trail.GrownCapacity(index);
            if (cap < new_capacity) {
                auto* p = static_cast<UnkGhostAuraTrailPoint_l310164*>(trail.allocator->Allocate(
                    (u64)new_capacity * sizeof(UnkGhostAuraTrailPoint_l310164), 8, trail.flags));
                if (trail.data) {
                    UnkGhostAuraTrailPoint_l310164* src = trail.data;
                    UnkGhostAuraTrailPoint_l310164* dst = p;
                    for (u32 i = 0; i < trail.count; ++i, ++dst, ++src)
                        new (dst) UnkGhostAuraTrailPoint_l310164(*src);
                    trail.allocator->Free(trail.data);
                }
                trail.data = p;
                trail.capacity = new_capacity;
            }
        }
        fn_7100314c88(reinterpret_cast<base::global::CRntVector<UnkGhostAuraEntry_b0040>*>(&trail), index + 1);
    }
    return trail.data[index];
}

// Removes the element at `index`, moving the later ones down.
static inline void RemoveAt(UnkGhostAuraTrail_l310164& trail, u32 index) {
    if (index < trail.count) {
        for (u32 i = index; i < trail.count - 1; ++i) {
            UnkGhostAuraTrailPoint_l310164* point = &trail.data[i];
            point[0] = point[1];
        }
        trail.count = trail.count - 1;
    }
}

void fn_71003121b0(UnkSelf_710030c0c0* self, UnkGhostAuraTrail_l310164& trail, f32 walked) {
    base::global::CRntVector<u32> marked(0xf);

    UnkGhostAuraTrailPoint_l310164* prev = &At(trail, 0);
    UnkGhostAuraTrailPoint_l310164* cur = &At(trail, 1);
    base::math::Vector3 dir = Normalized(cur->pos - prev->pos);
    for (u32 i = 2; i < trail.count; ++i) {
        UnkGhostAuraTrailPoint_l310164* next = &trail.data[i];
        base::math::Vector3 next_dir = Normalized(next->pos - cur->pos);
        if (!next->field_0x11 && cur->field_0x10 == next->field_0x10 && prev->field_0x10 == cur->field_0x10 &&
            Dot(dir, next_dir) > 0.999) {
            marked.PushBack(i - 1);
            cur->field_0x11 = true;
        }
        prev = cur;
        cur = next;
        dir = next_dir;
    }

    for (s32 i = static_cast<s32>(trail.count) - 1; i >= 0; --i) {
        if (At(trail, i).field_0x11 && At(trail, i).walked >= walked)
            RemoveAt(trail, i);
    }

    for (u32 i = 0; i < trail.count; ++i) {
        base::math::Vector3 corrected(0.0f, 0.0f, 0.0f);
        At(trail, i).field_0x10 = fn_710030b8b4(self, &trail.data[i].pos, &corrected);
        if (At(trail, i).field_0x10)
            At(trail, i).pos = corrected;
    }
    marked.Free();
}
