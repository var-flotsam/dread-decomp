// Unit 1277 (CGrappleBeamComponent): while the grapple is held (+0x715), checks whether it should let go
// and moves the component's state machine (+0x480) to state 1 or, from state 3, to state 4.
// Names and layouts are placeholders.
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CCharacterMovement.h"
#include "game/UnkActor.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkBeamVec_ovb0138.h"
#include "game/UnkStateMachineFind.h"
#include "game/UnkTU437.h"
#include "game/UnkXformNode.h"
#include "types.h"

// A component: its actor at +0x10.
struct UnkGrappleOwnerComponent {
    u8 unk_0x0[0x10];
    UnkActor* actor;
};

// What the grapple is attached to: a value at +0x118 and a word passed on at +0x3c8.
struct UnkGrappleTarget {
    u8 unk_0x0[0x118];
    f32 field_0x118;
    u8 unk_0x11c[0x2ac];
    u32 field_0x3c8;
};

struct UnkGrappleTargetHolder {
    u8 unk_0x0[0x208];
    UnkGrappleTarget* target;
};

struct UnkGrappleLink {
    u8 unk_0x0[0x18];
    UnkGrappleTargetHolder* holder;
};

// The Samus animation component: a word at +0x530.
struct UnkSamusAnimation_l81ade8 : base::reflection::ReflectedObject {
    u8 pad_0x8[0x530 - 0x8];
    u32 field_0x530;
};

struct UnkGrappleState_l81ade8 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10(s32 previous);  // entered
    virtual void vf_0x18(s32 next);      // left
    u64 field_0x8;
    s32 id;
};

// The states are only 4-aligned after the count.
typedef UnkGrappleState_l81ade8* __attribute__((aligned(4))) UnkGrappleStatePtr_l81ade8;

struct UnkGrappleStateMachine_l81ade8 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void vf_0x20(UnkGrappleState_l81ade8* previous, UnkGrappleState_l81ade8* next);  // after entering
    virtual void vf_0x28(UnkGrappleState_l81ade8* current, UnkGrappleState_l81ade8* next);   // after leaving

    u64 field_0x8;
    UnkGrappleState_l81ade8* current;
    UnkGrappleState_l81ade8* previous;
    u32 count;
    UnkGrappleStatePtr_l81ade8 states[16];
    s32 pending;
    bool busy;

    static const s32 kNoState = 5;

    UnkGrappleState_l81ade8* FindState(s32 id) { return FindStateById(states, count, id); }

    void RequestState(s32 id) {
        pending = id;
        if (busy)
            return;
        UnkGrappleState_l81ade8* cur = current;
        if (!cur || cur->id != id) {
            if (UnkGrappleState_l81ade8* next = FindState(id)) {
                if (cur) {
                    cur->vf_0x18(id);
                    vf_0x28(current, next);
                }
                previous = current;
                current = next;
                next->vf_0x10(previous ? previous->id : kNoState);
                vf_0x20(previous, next);
            }
        }
        pending = kNoState;
    }
};

struct UnkGrappleBeam_l81ade8 {
    u8 pad_0x0[0x44];
    f32 field_0x44;
    u8 pad_0x48[0x230 - 0x48];
    UnkGrappleOwnerComponent* owner;
    u8 pad_0x238[0x480 - 0x238];
    UnkGrappleStateMachine_l81ade8 machine;  // 0xb0 bytes
    UnkGrappleLink* link;
    u8 pad_0x538[0x715 - 0x538];
    bool field_0x715;
};
static_assert(__builtin_offsetof(UnkGrappleBeam_l81ade8, machine) == 0x480, "layout");
static_assert(__builtin_offsetof(UnkGrappleBeam_l81ade8, field_0x715) == 0x715, "layout");
static_assert(__builtin_offsetof(UnkGrappleStateMachine_l81ade8, pending) == 0xa4, "layout");

void fn_710081ade8(UnkGrappleBeam_l81ade8* self) {
    if (!self->field_0x715)
        return;
    if (void* anim = self->owner->actor->field_0x220) {
        if (fn_710117b348(static_cast<UnkAnimationComponent*>(anim), fn_7100d0bd88()))
            return;
    }
    UnkGrappleTarget* target = self->link->holder->target;
    f32 value = target->field_0x118;
    if (!(value + 0.001f >= 0.0f && value - 0.001f <= 0.0f)) {
        base::math::Vector3 pos = reinterpret_cast<const Transform*>(self->owner->actor->field_0x38)->GetTranslation();
        if (fn_7100976c94(target, &pos, target->field_0x3c8, nullptr, true, -0.1f))
            return;
    }

    UnkBeamVec_ovb0138 dir;
    dir.x = 1.0f;
    dir.y = 0.0f;
    dir.z = 0.0f;
    UnkActor* actor = self->owner->actor;
    void* aim = actor->field_0x2b0;
    auto* anim = static_cast<UnkSamusAnimation_l81ade8*>(actor->field_0x220);
    u32 id = 0;
    if (anim && fn_710009d50c(anim->refl_GetDynamicClass(), fn_7100713bb0()))
        id = anim->field_0x530;
    fn_710034f54c(aim, id, &dir);

    if (dir.y < 0.3f && self->field_0x44 > 0.3f) {
        self->machine.RequestState(1);
        return;
    }
    UnkGrappleState_l81ade8* cur = self->machine.current;
    self->field_0x715 = false;
    if (cur && cur->id == 3)
        self->machine.RequestState(4);
}
