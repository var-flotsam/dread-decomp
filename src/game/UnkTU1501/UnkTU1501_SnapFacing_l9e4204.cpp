// UnkTU1501 (CSamusMovement's unit): snaps a facing angle that is off +-90 degrees to the side the actor
// faces or, while hanging, to the side the current hang or grab state faces.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkCountedArray.h"
#include "base/math/IsNear.h"
#include "base/reflection/UnkClassGetters.h"
#include "game/CAnimationComponent.h"
#include "game/CInputComponent.h"
#include "game/CSamusMagnetGloveMovementState/CParams.h"
#include "game/UnkActor.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkTU1501.h"
#include "game/UnkXformNode.h"
#include "reflected/CCharClassNonSnappedRotationIsValidTrack.h"
#include "types.h"

struct UnkAnimMaskHolder_b47a3;
struct UnkGrappleMoveState_B71a6;

struct UnkSettings_l9e4204 {
    u8 pad_0x0[0x7a];
    bool field_0x7a;
};

struct UnkMoveStateBase_l9e4204 {
    u8 pad_0x0[0x10];
    u32 id;
    u8 pad_0x14[0x20 - 0x14];
};

struct UnkMoveState_l9e4204 : UnkMoveStateBase_l9e4204 {
    u8 pad_0x20[0x1a8 - 0x20];
    f32 field_0x1a8;
    u8 pad_0x1ac[0x1c4 - 0x1ac];
    f32 field_0x1c4;
};

struct UnkMoveMachine_l9e4204 {
    void* vtable;
    void* owner;
    UnkMoveStateBase_l9e4204* current;
    UnkMoveStateBase_l9e4204* previous;
    base::UnkCountedArray<UnkMoveState_l9e4204*, 15> states;

    UnkMoveState_l9e4204* FindCurrent(u32 id) {
        UnkMoveState_l9e4204* state = id < 15 ? base::FindState(states, id) : nullptr;
        return state && current == state ? state : nullptr;
    }
    UnkMoveState_l9e4204* Find(u32 id) { return id < 15 ? base::FindState(states, id) : nullptr; }
    // A bool result: a pointer result would let the compiler read the state through `current`.
    bool IsCurrent(const UnkMoveStateBase_l9e4204* state) const { return state && current == state; }
};

struct UnkSamusMovement_l9e4204 {
    u8 pad_0x0[0x30];
    UnkActor* owner;
    u8 pad_0x38[0x338 - 0x38];
    Transform xform;
    u8 pad_0x394[0x2cf8 - 0x394];
    UnkMoveMachine_l9e4204 machine;
};
static_assert(__builtin_offsetof(UnkSamusMovement_l9e4204, machine) == 0x2cf8, "layout");

static inline s32 Sign(f32 v) {
    return (v > 0.0f) - (v < 0.0f);
}

static const f32 kHalfPi = 1.5707964f;

void fn_71009e4204(UnkSamusMovement_l9e4204* self) {
    if (!reinterpret_cast<const UnkSettings_l9e4204&>(g_tunable_samus_movement).field_0x7a)
        return;
    if (UnkInputComponent* input = static_cast<UnkInputComponent*>(self->owner->field_0x1d8)) {
        if (fn_710087238c(input))
            return;
    }
    if (fn_7101179870(static_cast<UnkStateSet_1441*>(self->owner->field_0x220)))
        return;
    UnkAnimMaskHolder_b47a3* masks = static_cast<UnkAnimMaskHolder_b47a3*>(self->owner->field_0x220);
    alignas(8) u32 bits = 4;
    if (fn_7101179cbc(masks, &bits))
        return;

    base::math::Vector3 angle = self->xform.GetAngle();
    if (IsNear(angle.y, -kHalfPi) || IsNear(angle.y, kHalfPi))
        return;
    if (fn_710117b348(static_cast<UnkAnimationComponent*>(self->owner->field_0x220),
                      CCharClassNonSnappedRotationIsValidTrack::refl_GetClass()))
        return;

    angle.y = Sign(angle.y) * kHalfPi;
    UnkAnimationComponent* animation = static_cast<UnkAnimationComponent*>(self->owner->field_0x220);
    if (animation && fn_710117b348(animation, fn_7100d029c8())) {
        UnkMoveStateBase_l9e4204* current = self->machine.current;
        if (current && current->id == 13) {
            UnkMoveState_l9e4204* state = self->machine.FindCurrent(fn_71009a60fc());
            if (state && fn_71009ad430(reinterpret_cast<UnkGrappleMoveState_B71a6*>(state)))
                angle.y = Sign(-state->field_0x1c4) * kHalfPi;
        } else {
            UnkMoveState_l9e4204* state = self->machine.Find(6);
            if (self->machine.IsCurrent(state))
                angle.y = Sign(state->field_0x1a8) * kHalfPi;
        }
    }
    self->xform.SetAngle(angle);
}
