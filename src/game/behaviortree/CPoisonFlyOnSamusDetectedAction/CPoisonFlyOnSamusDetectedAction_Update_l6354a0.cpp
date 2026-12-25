// behaviortree::CPoisonFlyOnSamusDetectedAction unit: the update. Waits out the delay and the sent animation, or
// sends one of two animations by whether the target is on the side the owner faces.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "../../../game_s2/UnkSpitSend.h"
#include "base/global/CStrId.h"
#include "base/math/Matrix44.h"
#include "game/CAnimationComponent.h"
#include "game/UnkActor.h"
#include "types.h"

struct UnkPoisonFlyDetected_l6354a0 {
    u8 pad_0x0[0x18];
    UnkActor* owner;  // 0x18
    u8 pad_0x20[0xc];
    f32 delay;  // 0x2c
    u64 anim;   // 0x30: the animation sent, or ~0 for none
};
static_assert(__builtin_offsetof(UnkPoisonFlyDetected_l6354a0, anim) == 0x30, "layout");

static inline f32 Sign(f32 v) { return (v > 0.0f) - (v < 0.0f); }

static inline bool IsAnim(const base::global::CStrId& id, u64 anim) { return id.data->Key() == anim; }

static inline void SendAction(UnkAnimationComponent* animation, u64 hash, u64 kind,
                              base::reflection::UnkReflTypeIdArg* mode, base::reflection::UnkReflTypeIdArg* mask) {
    mode->id = 0;
    mask->id = base::global::timeline::AllLayers().bits;
    CAnimationComponent_SendActionToTrack(animation, hash, kind, mode, &g_action_blend_time_default,
                                          &g_anim_time_ref_start, mask);
}

u32 fn_71006354a0(UnkPoisonFlyDetected_l6354a0* self, f32 dt) {
    const u64 kind = 0xf4061ff25a2163d6;
    UnkAnimationComponent* animation = static_cast<UnkAnimationComponent*>(self->owner->field_0x220);
    if (self->anim != ~0ull && self->delay < 0.0f) {
        if (!IsAnim(*fn_7101177ae8(animation, kind), self->anim) || fn_71011782ec(animation, kind))
            return 5;
    }
    self->delay -= dt;
    if (self->anim != ~0ull)
        return 2;

    UnkActor* target = fn_7100d7c990(self->owner);
    f32 facing = Sign(fn_710002614c(reinterpret_cast<const base::math::Matrix44*>(self->owner->field_0x38)).m[2]);
    f32 side = Sign(target->field_0x44 - self->owner->field_0x44);
    switch (static_cast<int>(facing == side)) {
    case 1:
        base::reflection::UnkReflTypeIdArg same_mode;
        base::reflection::UnkReflTypeIdArg same_mask;
        self->anim = 0x1720955b012a5867;
        SendAction(animation, self->anim, kind, &same_mode, &same_mask);
        break;
    default:
        base::reflection::UnkReflTypeIdArg other_mode;
        base::reflection::UnkReflTypeIdArg other_mask;
        self->anim = 0x1e4b917f54b4f6f2;
        SendAction(animation, self->anim, kind, &other_mode, &other_mask);
        break;
    }
    return 5;
}
