// CGroundShockerAttack unit: fn_71005a0f00 plays the attack's animation on the owner's
// CGroundShockerAIComponent (fn_7101110964), starting at the timeline's last frame (at most 14) when asked,
// and moves the attack to state 6.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CAnimationComponent.h"
#include "game/CGroundShockerAIComponent.h"
#include "game/UnkTU2702.h"
#include "types.h"

using base::global::CStrId;
using base::reflection::ReflectedObject;

extern __attribute__((visibility("hidden"))) CStrId g_unk_71726e8050;  // the animation's name
extern const UnkAnimKey_l38ce9c g_unk_7101649fc8;

struct UnkGroundShockerTimeline_l5a0f00 {
    u8 pad_0x0[0x24];
    s32 frames;
};

struct UnkGroundShockerState_l5a0f00 {
    u8 pad_0x0[0x70];
    s32 field_0x70;
};

struct UnkGroundShockerActor_l5a0f00 {
    u8 pad_0x0[0x1b8];
    UnkGroundShockerState_l5a0f00* state;  // +0x1b8
    u8 pad_0x1c0[0x60];
    UnkStruct_7101176ea8* animation;  // +0x220
    u8 pad_0x228[0x18];
    ReflectedObject* ai;  // +0x240
};

struct UnkGroundShockerAttack_l5a0f00 {
    u8 pad_0x0[0x8];
    UnkGroundShockerActor_l5a0f00* owner;
    u8 pad_0x10[0x20];
    s32 phase;  // +0x30
    s32 next_phase;  // +0x34
};

void fn_71005a0f00(UnkGroundShockerAttack_l5a0f00* self, bool from_end) {
    if (!self->owner)
        return;
    ReflectedObject* c = self->owner->ai;
    ReflectedObject* ai = c && fn_710009d50c(c->refl_GetDynamicClass(), fn_71005a4004()) ? c : nullptr;
    UnkStruct_7101176ea8* animation = self->owner ? self->owner->animation : nullptr;
    UnkGroundShockerState_l5a0f00* state = self->owner ? self->owner->state : nullptr;
    if (!ai || !animation || !state)
        return;
    fn_71005a50ec(ai);
    if (state->field_0x70 == 2 || self->phase == 0 || self->phase == 6)
        return;
    f32 start;
    if (from_end) {
        auto* timeline = static_cast<UnkGroundShockerTimeline_l5a0f00*>(
            fn_7101176d34(animation, reinterpret_cast<void*>(g_unk_71726e8050.data->Key())));
        f32 last = timeline->frames - 1;
        start = last < 14.0f ? last : 14.0f;
    } else {
        start = 0.0f;
    }
    alignas(8) u32 flags = 2;
    fn_7101110964(reinterpret_cast<UnkInPathPatrolAI_l38ce9c*>(ai), &g_unk_71726e8050, &g_unk_7101649fc8,
                  reinterpret_cast<const UnkAnimFlags_l38ce9c*>(&flags), -1.0f, start);
    self->next_phase = 6;
}
