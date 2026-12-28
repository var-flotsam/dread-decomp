// CEmmyProtoAIComponent's unit: ends the near-chase scratch loop, playing the turn variant when the owner does not
// face the target's side, from what is left of the current track's first 12 frames.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "../../game_s2/UnkSpitSend.h"
#include "base/global/CName.h"
#include "base/math/Matrix44.h"
#include "game/AnimTime.h"
#include "game/UnkActor.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkFlags_7101176ea8.h"
#include "types.h"

struct UnkEmmyProtoAI_l4fc9c4 {
    u8 pad_0x0[0x30];
    UnkActor* owner;  // 0x30
};

static inline AnimTimeRef AtFrame(f32 frame) {
    return {kAnimTimeAbsolute, kAnimTimeFrames, frame};
}

// Sends the action `hash` to the main track, from `start`.
static inline void Send(void* animation, u64 hash, UnkFlags_7101176ea8 flags, const AnimTimeRef& start,
                        UnkFlags_7101176ea8 layers) {
    CAnimationComponent_SendActionToTrack(animation, hash, 0xf4061ff25a2163d6ull,
                                          reinterpret_cast<base::reflection::UnkReflTypeIdArg*>(&flags),
                                          &g_action_blend_time_default, &start,
                                          reinterpret_cast<base::reflection::UnkReflTypeIdArg*>(&layers));
}

bool fn_71004fc9c4(UnkEmmyProtoAI_l4fc9c4* self) {
    if (!self->owner->field_0x220)
        return false;
    UnkActor* target = fn_7100d7c990(self->owner);
    if (!target)
        return false;

    AnimTimeRef start = AtFrame(0.0f);
    if (fn_710117ae38(static_cast<UnkAnimationComponent*>(self->owner->field_0x220), 0xe48330c64dc6bb08ull, false)) {
        f32 time = fn_7101177ea0(static_cast<UnkAnimationComponent*>(self->owner->field_0x220), 0xf4061ff25a2163d6ull);
        f32 left = 12.0f - time;
        bool past = !(time <= 12.0f);
        start = AtFrame(past ? 0.0f : left);
    }

    const base::math::Matrix44& matrix =
        fn_710002614c(reinterpret_cast<const base::math::Matrix44*>(self->owner->field_0x38));
    f32 facing = matrix.m[2];
    f32 dx = target->field_0x44 - self->owner->field_0x44;
    s32 sign = (dx > 0.0f) - (dx < 0.0f);
    f32 side = static_cast<f32>(sign);
    bool faces_target = facing - 0.001f <= side && facing + 0.001f >= side;
    void* animation = self->owner->field_0x220;
    switch (static_cast<int>(faces_target)) {
    case 1:
        Send(animation, base::global::CName("ncu_chasenear-scratchloop_end").hash, 0, AnimTimeRef(start),
             base::global::timeline::AllLayers().bits);
        break;
    default:
        Send(animation, base::global::CName("ncu_chasenear-scratchloop_end_turn").hash, 0, AnimTimeRef(start),
             base::global::timeline::AllLayers().bits);
        break;
    }
    return true;
}
