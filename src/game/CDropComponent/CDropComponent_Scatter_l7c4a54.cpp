// The CDropComponent unit: picks a random distance and direction for one drop. The direction goes into the least
// used of eight sectors (counts in `slots`, -1 for a closed one), with a random spread and height, and is
// normalized.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>
#include <stdlib.h>

#include "base/math/CVector.h"
#include "game/CCoreXAIComponent.h"
#include "game/CDropComponent.h"
#include "types.h"

using base::math::CVector3D;

struct UnkDropComp3_ovb0096;

struct UnkDropScatterParams_l7c4a54 {
    u8 pad_0x0[0x50];
    f32 min_distance;
    f32 max_distance;
    f32 max_height;
};

struct UnkDropOwnerData_l7c4a54 {
    u8 pad_0x0[0x160];
    f32 owner_radius;
};

// The angle between two sectors.

static constexpr u32 kClosed = 0xffffffff;

static inline f32 RandomUnit() { return (f32)((rand() & 0x7fff) * (1.0 / 32767.0)); }

// A random value between lo and hi.
static inline f32 RandomRange(f32 lo, f32 hi) {
    f32 t = RandomUnit();
    return lo + (hi - lo) * t;
}

// The sector after `slot`, back to the first after the last.
static inline u32 NextSlot(u32 slot) {
    ++slot;
    return slot > 7 ? 0 : slot;
}

void fn_71007c4a54(UnkDropComp3_ovb0096* self, void* params, CVector3D* dir, f32* distance, u32* slots) {
    auto* p = static_cast<UnkDropScatterParams_l7c4a54*>(params);
    auto* owner = reinterpret_cast<UnkDropOwnerData_l7c4a54*>(fn_71004dad10(reinterpret_cast<UnkActor*>(self)));
    f32 extra = owner ? owner->owner_radius : 0.0f;
    *distance = extra + RandomRange(p->min_distance, p->max_distance);

    // Start at a random sector and skip the closed ones.
    u32 slot = rand() & 7;
    if (slots[slot] == kClosed) {
        u32 i = slot;
        do {
            i = NextSlot(i);
        } while (slots[i] == kClosed && i != slot);
        slot = i;
    }
    // Then take the first open sector further on that has been used less.
    if (slots[slot] != 0) {
        u32 i = slot;
        do {
            i = NextSlot(i);
        } while ((slots[i] == kClosed || slots[i] >= slots[slot]) && i != slot);
        slot = i;
    }
    ++slots[slot];

    f32 angle = RandomRange(-0.3926991f, 0.3926991f) + slot * g_unk_7101a715b8;
    f32 z = RandomRange(-p->max_height, p->max_height);
    f32 x = *distance * cosf(angle);
    f32 y = *distance * sinf(angle);
    dir->x = x;
    dir->y = y;
    dir->z = z;

    f32 inv = 1.0f / (sqrtf(dir->x * dir->x + dir->y * dir->y + dir->z * dir->z) + 0.0001f);
    dir->x *= inv;
    dir->y *= inv;
    dir->z *= inv;
}
