// CScorpiusAIComponent unit: updates the second phased blend (+0x14d00 to +0x14d10): its timer runs down outside
// cutscenes, the blend moves to its phase's own value, and when the phase may change, the next one is picked and
// the timer drawn again; the animation then gets the blend.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <stdlib.h>

#include "game/CScorpiusAIComponentLayout.h"
#include "game/PropertyBag.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkTU0.h"
#include "game/UnkTU2730.h"
#include "types.h"

s32 fn_71006966d0(CScorpiusAIComponent* self, u8* history_bytes);
void fn_71006920f8(CScorpiusAIComponent* component, s32 phase, s32* current, u8* history_bytes, bool notify);
bool fn_7100697680(CScorpiusAIComponent* self);

using base::global::CStrId;

__attribute__((visibility("hidden"))) extern CStrId g_unk_7172704220;  // the blend's name

struct UnkScorpiusClass_l695d78 {
    u8 pad_0x0[0x588];
    f32 min_time;  // 0x588
    f32 max_time;  // 0x58c
    u8 pad_0x590[0x1c];
    f32 blend_speed;  // 0x5ac
};

struct UnkScorpiusBlend_l695d78 {
    u8 pad_0x0[0x30];
    UnkActor* entity;  // 0x30
    u8 pad_0x38[0x14968];
    UnkScorpiusClass_l695d78* char_class;  // 0x149a0
    u8 pad_0x149a8[0x358];
    f32 timer;  // 0x14d00
    f32 blend;  // 0x14d04
    s32 phase;  // 0x14d08
    u8 pad_0x14d0c[4];
    u8 history[0x70];  // 0x14d10
};
static_assert(__builtin_offsetof(UnkScorpiusBlend_l695d78, char_class) == 0x149a0, "layout");
static_assert(__builtin_offsetof(UnkScorpiusBlend_l695d78, history) == 0x14d10, "layout");

inline bool IsNear(f32 value, f32 target) {
    return value - 0.001f <= target && value + 0.001f >= target;
}

inline f32 Sign(f32 value) {
    return (value > 0.0f) - (value < 0.0f);
}

inline f32 RandomBetween(f32 low, f32 high) {
    f32 t = static_cast<f32>((rand() & 0x7fff) * (1.0 / 32767.0));
    return low + (high - low) * t;
}

void fn_7100695d78(CScorpiusAIComponent* component, f32 dt) {
    UnkScorpiusBlend_l695d78* self = reinterpret_cast<UnkScorpiusBlend_l695d78*>(component);
    if (self->timer > 0.0f && !fn_7101196fd8(g_unk_7101d47330))
        self->timer -= dt;

    f32 target = 0.0f;
    if (self->phase == 2)
        target = 0.5f;
    if (self->phase == 3)
        target = 1.0f;
    if (!IsNear(self->blend, target)) {
        f32 direction = Sign(target - self->blend);
        self->blend += direction * dt * self->char_class->blend_speed;
        // Past the target, it stops there.
        if (!IsNear(direction, Sign(target - self->blend)))
            self->blend = target;
    }

    if (fn_7100697680(component)) {
        fn_71006920f8(component, fn_71006966d0(component, self->history), &self->phase, self->history, false);
        self->timer = RandomBetween(self->char_class->min_time, self->char_class->max_time);
    }

    if (UnkAnimationComponent* animation = static_cast<UnkAnimationComponent*>(self->entity->field_0x220))
        fn_710033187c(reinterpret_cast<PropertyBag*>(animation->field_0x80), g_unk_7172704220, self->blend);
}
