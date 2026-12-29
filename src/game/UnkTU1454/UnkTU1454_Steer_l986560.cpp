// Unit 1454: grapple swing steering: applies a requested state, resets the swing when the input is idle, else
// moves to state 2 (swinging) or plays an action when the input flips direction.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkAnimationComponent.h"
#include "game/UnkGameManagerIdTable.h"
#include "game/UnkGrappleSwing_TU1454.h"
#include "game/UnkTU1450.h"
#include "game/UnkTU1454.h"
#include "game/UnkTU1730.h"
#include "../../game_s2/UnkSpitSend.h"
#include "types.h"

struct UnkNpc_b0248;
struct UnkTarget_b0248;
bool IsCircleAtTargetPositionFreeOfCollision(UnkNpc_b0248* self, UnkTarget_b0248* target);

struct UnkIdHolder_l986560 {
    u8 pad_0x0[0x30];
    u64 hash;
};

struct UnkIds_l986560 {
    u8 pad_0x0[0x12b0];
    UnkIdHolder_l986560* field_0x12b0;
};

struct UnkOwner_l986560 {
    u8 pad_0x0[0x220];
    UnkAnimationComponent* animation;
};

struct Unk_l986560 {
    u8 pad_0x0[0xe0];
    UnkSwingMachine_TU1454 machine;  // 0xe0
    u8 pad_0x190[0x3c0 - 0x190];
    bool reset_pending;
    u8 pad_0x3c1[3];
    f32 field_0x3c4;
    s32 field_0x3c8;
    f32 field_0x3cc;
    f32 field_0x3d0;
    u8 pad_0x3d4[4];
    s32 state;
    u8 pad_0x3dc[8];
    f32 direction;
};
static_assert(__builtin_offsetof(Unk_l986560, direction) == 0x3e4, "layout");
static_assert(__builtin_offsetof(Unk_l986560, state) == 0x3d8, "layout");

struct UnkInput_l986560 {
    u8 pad_0x0[4];
    f32 axis;
    s32 forced_state;
    u8 rope[0x3c];  // 0xc
    f32 field_0x48;
    u8 pad_0x4c[0x14];
    const f32* dt;  // 0x60
};
static_assert(__builtin_offsetof(UnkInput_l986560, dt) == 0x60, "layout");

void fn_7100986560(Unk_l986560* self, UnkInput_l986560* input) {
    if (input->forced_state) {
        self->state = input->forced_state;
        return;
    }
    f32 axis = input->axis;
    if (!(axis + 1e-5f >= 0) || !(axis + -1e-5f <= 0)) {
        UnkTarget_b0248* target =
            reinterpret_cast<UnkTarget_b0248*>(fn_710097f1e0(reinterpret_cast<UnkUnit1452_b56*>(self)));
        if (self->state == 2 &&
            IsCircleAtTargetPositionFreeOfCollision(reinterpret_cast<UnkNpc_b0248*>(self), target)) {
            const UnkGrappleRope_TU1454* rope = reinterpret_cast<const UnkGrappleRope_TU1454*>(input->rope);
            const f32* dt = input->dt;
            if (!fn_7100985390(reinterpret_cast<UnkGrappleSwing_TU1454*>(self),
                               reinterpret_cast<const UnkGrappleInput_TU1454*>(input), rope, dt))
                return;
            if (self->field_0x3c8 == 1 && self->field_0x3d0 <= 0)
                fn_710098558c(reinterpret_cast<UnkGrappleSwing_TU1454*>(self), rope, dt);
            self->direction = (input->axis > 0) - (input->axis < 0);
            self->machine.Request(2);
            return;
        }
        if (input->field_0x48 * input->axis < 0 && __builtin_fabsf(input->axis) > 0.5f) {
            UnkAnimationComponent* animation =
                reinterpret_cast<UnkOwner_l986560*>(fn_710097f1b8(reinterpret_cast<UnkUnit1452_b56*>(self)))
                    ->animation;
            u64 hash = reinterpret_cast<UnkIds_l986560&>(GameManagerIdTable()).field_0x12b0->hash;
            base::reflection::UnkReflTypeIdArg mode;
            mode.id = 0;
            base::reflection::UnkReflTypeIdArg mask;
            mask.id = base::global::timeline::AllLayers().bits;
            CAnimationComponent_SendActionToTrack(animation, hash, 0xf4061ff25a2163d6, &mode,
                                                  &g_action_blend_time_default, &g_anim_time_ref_start, &mask);
        }
        return;
    }
    if (!(axis + 0.1f >= 0) ||!(axis + -0.1f <= 0)) {
        if (!(axis * self->field_0x3c4 < 0))
            return;
    }
    self->reset_pending = true;
    self->field_0x3c4 = 0;
    self->field_0x3c8 = 0;
    self->field_0x3cc = 0;
}
