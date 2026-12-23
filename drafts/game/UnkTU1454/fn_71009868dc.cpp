// Unit 1454: the grapple swing's step. Takes a newly requested value (fn_7100985774), then picks the swing
// animation to send to the owner's animation component from the swing's mode, the rope's state and the
// swing animation now playing (CCharClassGrappleTrack), advances the swing (fn_7100985390) and, while the
// first swing mode runs with no delay left, pulls the rope (fn_710098558c). Names and layouts are
// placeholders.
#include "../../../src/game_s2/UnkSpitSend.h"
#include "base/global/CStrId.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflStatics.h"
#include "game/CSamusGrappleMovementState.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkGameManagerIdTable.h"
#include "game/UnkGrappleSwing_TU1454.h"
#include "game/UnkTU1450.h"
#include "game/UnkTU1454.h"
#include "game/UnkTU1730.h"
#include "types.h"

// CSamusGrappleMovementState::CTunableSamusGrappleMovementState, the tunable g_tunable_samus_grapple_movement_state is.
struct UnkGrappleTunable_l9868dc {
    u8 pad_0x0[0x58];
    f32 max_time;  // 0x58
    u8 pad_0x5c[0x80 - 0x5c];
    bool bSwingPlayAnimations;
};

static inline const UnkGrappleTunable_l9868dc& GrappleTunable() {
    return reinterpret_cast<const UnkGrappleTunable_l9868dc&>(g_tunable_samus_grapple_movement_state);
}

struct UnkGrappleOwner_l9868dc {
    u8 pad_0x0[0x220];
    UnkAnimationComponent* animation;
};

// A CCharClassGrappleTrack as the swing reads it: the name of the swing action it plays.
struct UnkGrappleTrack_l9868dc : base::global::timeline::CTrack {
    u8 pad_0x18[0x28 - 0x18];
    base::global::CStrId action;  // 0x28
};

// The blend a timed swing action is sent with.
struct UnkSwingBlend_l9868dc {
    s64 field_0x0;
    f32 time;
    u32 field_0xc;
};

static inline UnkAnimationComponent* Animation(UnkGrappleSwing_TU1454* self) {
    return reinterpret_cast<UnkGrappleOwner_l9868dc*>(fn_710097f1b8(reinterpret_cast<UnkUnit1452_b56*>(self)))
        ->animation;
}

static inline u64 Key(const base::global::CStrId& id) {
    return id.data->Key();
}

// Sends the swing action `hash` to the animation component.
// Sends the swing action `hash` to the animation component in `mode`, with the given blend.
static inline void SendSwing(UnkAnimationComponent* animation, u64 hash, base::reflection::UnkReflTypeIdArg mode,
                             const void* blend = &g_action_blend_time_default) {
    base::reflection::UnkReflTypeIdArg mask;
    mask.id = base::global::timeline::AllLayers().bits;
    CAnimationComponent_SendActionToTrack(animation, hash, 0xf4061ff25a2163d6, &mode, blend, &g_anim_time_ref_start,
                                          &mask);
}

static inline bool IsPlaying(UnkAnimationComponent* animation, const base::global::CStrId& id) {
    return fn_710117ae38(animation, Key(id), false);
}

static inline bool IsRunning(const UnkGrappleSwing_TU1454* self) {
    return self->mode != 0 && self->active && self->timer <= GrappleTunable().max_time;
}

static inline bool InMode(const UnkGrappleSwing_TU1454* self, s32 mode) {
    return self->active && self->mode == mode && self->timer <= GrappleTunable().max_time;
}

// Whether the rope's two swing values are on the same side (false when either is not a number).
static inline bool SameSide(const UnkGrappleRope_TU1454& rope) {
    return rope.field_0x0 * rope.field_0x3c >= 0.0f;
}

static void PickSwingAnimation(UnkGrappleSwing_TU1454* self, const UnkGrappleInput_TU1454* input) {
    const UnkGrappleRope_TU1454& rope = input->rope;
    if (!IsRunning(self) && rope.field_0x49 && rope.field_0x48) {
        self->machine.Request(1);
        if (!GrappleTunable().bSwingPlayAnimations)
            return;
        UnkAnimationComponent* animation = Animation(self);
        UnkTrackQuery query = {fn_7100d001f8(), nullptr, -1.0f};
        fn_710117b08c(animation, &query);
        auto* track = static_cast<UnkGrappleTrack_l9868dc*>(query.result);
        if (!track || track->action.data == &g_string_pool->empty)
            SendSwing(animation, Key(GameManagerIdTable().field_0x1290), {1});
        else
            SendSwing(animation, Key(track->action), {1});
        return;
    }

    if (InMode(self, 2) || (input->kind == 2 && self->current_value != 2)) {
        UnkAnimationComponent* animation = Animation(self);
        SendSwing(animation, Key(GameManagerIdTable().field_0x1248), {1});
        return;
    }

    UnkAnimationComponent* animation = Animation(self);
    if (IsPlaying(animation, GameManagerIdTable().field_0x12a8)) {
        if (!rope.field_0x48 && SameSide(rope))
            SendSwing(animation, Key(GameManagerIdTable().field_0x1238), {0});
    } else if (IsPlaying(animation, GameManagerIdTable().field_0x1230) ||
               IsPlaying(animation, GameManagerIdTable().field_0x1270)) {
        if (!SameSide(rope))
            return;
        f32 time = -1.0f;
        if (IsPlaying(animation, GameManagerIdTable().field_0x1270))
            time = fn_7101177ea0(animation, 0xf4061ff25a2163d6) > 15.0f ? -1.0f : 0.24f;
        UnkSwingBlend_l9868dc blend = {-1, time, 1};
        SendSwing(animation, Key(GameManagerIdTable().field_0x1238), {1}, &blend);
    } else if (IsPlaying(animation, GameManagerIdTable().field_0x1268) ||
               IsPlaying(animation, GameManagerIdTable().field_0x1238)) {
        if (SameSide(rope))
            return;
        SendSwing(animation, Key(GameManagerIdTable().field_0x1270), {0});
    } else if (IsPlaying(animation, GameManagerIdTable().field_0x1248)) {
        if (rope.field_0x48)
            SendSwing(animation, Key(GameManagerIdTable().field_0x1290), {0});
        else if (SameSide(rope))
            SendSwing(animation, Key(GameManagerIdTable().field_0x1238), {0});
        else
            SendSwing(animation, Key(GameManagerIdTable().field_0x1270), {0});
    }
}

void fn_71009868dc(UnkGrappleSwing_TU1454* self, const UnkGrappleInput_TU1454* input) {
    s32 requested = input->requested;
    if (requested != 0) {
        self->field_0x3e9 = true;
        self->requested_value = requested;
    }
    if (!self->field_0x3e9 || !fn_7100985774(reinterpret_cast<Unk_l985774*>(self)))
        PickSwingAnimation(self, input);

    const f32* dt = input->dt;
    if (fn_7100985390(self, input, &input->rope, dt) && self->mode == 1 && self->delay <= 0.0f)
        fn_710098558c(self, &input->rope, dt);
}
