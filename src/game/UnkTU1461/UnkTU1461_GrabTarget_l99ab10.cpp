// CSamusGrappleMovementState's unit (unit 1461): entering the grapple state with a kind, taking a weak
// reference to the grapple beam gun's target and requesting its state.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "../UnkSmRequest_A5_b73.h"
#include "base/math/CVector.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CGunComponent.h"
#include "game/UnkTimelineComponent.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

struct CSamusMovementState2;
struct UnkGrappleState_B71a6;
void fn_71009b0c74(CSamusMovementState2* self);
void CSamusGrappleMovementState_ResetDirectionAndFlagsForKind(UnkGrappleState_B71a6* self, s32 kind);
extern const u64 g_unk_710164b368;

struct UnkGrappleTarget_l99ab10 : UnkWeakTarget {
    s32 vf_0x178() {
        return reinterpret_cast<s32 (*)(UnkGrappleTarget_l99ab10*)>((*reinterpret_cast<void***>(this))[0x178 / 8])(
            this);
    }
};

struct UnkGrappleBeam_l99ab10 {
    u8 pad_0x0[0x548];
    WeakHandle* target;
};
struct UnkGrappleBeamOwner_l99ab10 {
    u8 pad_0x0[0x10];
    UnkGrappleBeam_l99ab10* beam;
};
struct UnkGrappleBeamGun_l99ab10 {
    virtual const base::reflection::CType* vf_0x0();
    u8 pad_0x8[0x1888 - 0x8];
    UnkGrappleBeamOwner_l99ab10* field_0x1888;
};

struct UnkGrappleActor_l99ab10 {
    u8 pad_0x0[0x2a8];
    UnkComponent_710035131c* field_0x2a8;
};
struct UnkGrappleOwner_l99ab10 {
    u8 pad_0x0[0x30];
    UnkGrappleActor_l99ab10* actor;
};
struct UnkGrappleMovement_l99ab10 {
    u8 pad_0x0[0x8];
    UnkGrappleOwner_l99ab10* owner;
};

struct UnkGrappleState_l99ab10 {
    u8 pad_0x0[0x8];
    UnkGrappleMovement_l99ab10* movement;
    u8 pad_0x10[0x188 - 0x10];
    UnkSmMachine_A5_b73 machine;
    u8 pad_0x238[0xb18 - 0x238];
    WeakHandle* target;
    u8 pad_0xb20[0xb90 - 0xb20];
    bool field_0xb90;
    base::math::CVector2D field_0xb94;
    base::math::CVector2D field_0xb9c;
};
static_assert(__builtin_offsetof(UnkGrappleState_l99ab10, field_0xb94) == 0xb94, "layout");

// The owner's grapple beam gun, or null.
static inline UnkGrappleBeamGun_l99ab10* GrappleGun(UnkGrappleState_l99ab10* self) {
    UnkComponent_710035131c* component = self->movement->owner->actor->field_0x2a8;
    if (component == nullptr)
        return nullptr;
    auto* gun = static_cast<UnkGrappleBeamGun_l99ab10*>(fn_710083cd30(component));
    if (gun == nullptr)
        return nullptr;
    return fn_710009d50c(gun->vf_0x0(), fn_7100832034()) ? gun : nullptr;
}

// CLEANUP(steering): barrier: RequestState_A5_b73's, which keeps its two exits apart
void fn_710099ab10(UnkGrappleState_l99ab10* self, s32 kind) {
    fn_71009b0c74(reinterpret_cast<CSamusMovementState2*>(self));
    UnkGrappleActor_l99ab10* actor = self->movement->owner->actor;
    CSamusGrappleMovementState_ResetDirectionAndFlagsForKind(reinterpret_cast<UnkGrappleState_B71a6*>(self), kind);
    self->field_0xb90 = false;
    self->field_0xb9c = self->field_0xb94 = base::math::CVector2D{0.0f, 0.0f};
    if (UnkGrappleBeamGun_l99ab10* gun = GrappleGun(self)) {
        if (WeakHandle* grabbed = gun->field_0x1888->beam->target) {
            if (UnkWeakTarget* target = grabbed->target) {
                WeakHandle* handle = GetWeakHandle(target);
                AssignRef(&self->target, handle);
                s32 state = static_cast<UnkGrappleTarget_l99ab10*>(handle->target)->vf_0x178();
                if (state != 5)
                    RequestState_A5_b73<4, 5>(&self->machine, state);
            }
        }
    }
    fn_7100d7c828(reinterpret_cast<UnkActor*>(actor), &g_unk_710164b368, false);
}
