// CVulkranAIComponent unit: counts the spit timer down, takes the next aim entry, spawns a magma ball and
// picks the next delay. Names and layouts are placeholders.
#include <stdlib.h>

#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "base/math/CVector.h"
#include "game/CAnimationComponent.h"
#include "game/UnkAnimationComponent.h"
#include "reflected/CCharClassIgnoreAttackTrack.h"
#include "types.h"

using base::global::CStrId;
using base::math::CVector3D;

struct UnkAimEntry_l6dc528 {
    f32 field_0x0;
    f32 field_0x4;
    f32 field_0x8;
    f32 delay;  // 0xc: negative for a random delay in the pattern's range
};

// The aim entries (fn_71002cbc20 copies the array, fn_71002cbddc assigns it).
struct UnkAimList_l6dc528 {
    base::global::CRntVector<UnkAimEntry_l6dc528> list;
    UnkAimList_l6dc528(const UnkAimList_l6dc528& other) asm("fn_71002cbc20");
    UnkAimList_l6dc528& operator=(const UnkAimList_l6dc528& other) asm("fn_71002cbddc");
    ~UnkAimList_l6dc528() { list.Free(); }
};

struct alignas(8) UnkBounds_l6dc528 {
    f32 min;
    f32 max;
};

struct UnkDelayRange_l6dc528 {
    UnkBounds_l6dc528 delay;
    u64 field_0x8;
    u64 field_0x10;
    UnkDelayRange_l6dc528(const UnkDelayRange_l6dc528& o) : delay(o.delay), field_0x8(o.field_0x8), field_0x10(o.field_0x10) {}
};

struct UnkPattern_l6dc528 {
    UnkAimList_l6dc528 entries;
    CStrId name;                  // 0x28
    UnkDelayRange_l6dc528 range;  // 0x30
};
static_assert(sizeof(UnkPattern_l6dc528) == 0x48, "layout");

struct UnkOwner_l6dc528 {
    u8 pad_0x0[0x220];
    UnkAnimationComponent* animation;  // 0x220
};

// The aim and spit state (the object fn_71006dd8a4 reads its aim table from).
struct UnkSpit_l6dc528 {
    u8 pad_0x0[0x14];
    f32 timer;                   // 0x14
    u32 index;                   // 0x18
    bool spitting;               // 0x1c
    UnkPattern_l6dc528 pattern;  // 0x20
    bool mirrored;               // 0x68
    bool enabled;                // 0x69
};
static_assert(__builtin_offsetof(UnkSpit_l6dc528, pattern) == 0x20, "layout");

struct UnkVulkranAI_l6dc528 {
    u8 pad_0x0[0x30];
    UnkOwner_l6dc528* owner;  // 0x30
    u8 pad_0x38[0x146c8 - 0x38];
    UnkSpit_l6dc528 spit;  // 0x146c8
};
static_assert(__builtin_offsetof(UnkVulkranAI_l6dc528, spit) == 0x146c8, "layout");

struct UnkVulkranAI_l6dd8a4;
struct UnkVulkranAI_l6ddafc;
struct UnkMagmaBallMovement_l6ddafc;

bool fn_71006dd3f8(UnkVulkranAI_l6dc528* self, UnkPattern_l6dc528* pattern, bool* flag);
bool fn_71006dd8a4(UnkVulkranAI_l6dd8a4* self, u32* index, f32* value, f32* angle, f32* scale,
                   CVector3D* forward, CVector3D* up);
bool fn_71006ddafc(UnkVulkranAI_l6ddafc* self, f32 speed, f32 angle, f32 field_0x108,
                   UnkMagmaBallMovement_l6ddafc** out_ball);

static inline void Fire(UnkVulkranAI_l6dc528* self, UnkSpit_l6dc528& spit, f32 delta_time) {
    if (!spit.enabled)
        return;
    UnkAnimationComponent* animation = self->owner->animation;
    if (!animation || !spit.spitting ||
        fn_710117b348(animation, CCharClassIgnoreAttackTrack::refl_GetClass()))
        return;
    if (!(spit.timer > -0.001f))
        return;
    spit.timer = spit.timer - delta_time;
    if (!(spit.timer < 0.001f))
        return;

    f32 value = -1.0f;
    f32 scale = -1.0f;
    f32 angle = -1.0f;
    CVector3D forward{0.0f, 0.0f, 0.0f};
    CVector3D up{0.0f, 0.0f, 0.0f};
    UnkMagmaBallMovement_l6ddafc* ball;
    if (fn_71006dd8a4(reinterpret_cast<UnkVulkranAI_l6dd8a4*>(self), &spit.index, &value, &angle, &scale,
                      &forward, &up)) {
        ball = nullptr;
        if (fn_71006ddafc(reinterpret_cast<UnkVulkranAI_l6ddafc*>(self), value, angle, scale, &ball)) {
            f32 min = -1.0f;
            f32 max = -1.0f;
            UnkAnimationComponent* current = self->owner->animation;
            if (current && spit.spitting &&
                fn_7101178e6c(reinterpret_cast<UnkTakumakuComponent*>(current), 0xb)) {
                u32 last = spit.pattern.entries.list.count - 1;
                u32 i = spit.index < last ? spit.index : last;
                const f32 range_min = spit.pattern.range.delay.min;
                const f32 range_max = spit.pattern.range.delay.max;
                const f32 delay = spit.pattern.entries.list.data[i].delay;
                max = delay < 0.0f ? range_max : delay;
                min = delay < 0.0f ? range_min : delay;
            }
            const f32 random = (rand() & 0x7fff) * (1.0 / 0x7fff);
            spit.timer = min + (max - min) * random;
            return;
        }
    }
    spit.timer = spit.timer + delta_time;
}

void fn_71006dc528(UnkVulkranAI_l6dc528* self, f32 delta_time) {
    UnkSpit_l6dc528& spit = self->spit;
    UnkPattern_l6dc528 saved = spit.pattern;
    bool saved_flag = spit.mirrored;
    if (fn_71006dd3f8(self, &spit.pattern, &spit.mirrored)) {
        spit.spitting = true;
    } else {
        spit.pattern = saved;
        spit.mirrored = saved_flag;
    }

    Fire(self, spit, delta_time);
}
