// Unit 1277 (CGrappleBeamComponent): per-frame update of the grapple: advances its timer, re-aims the beam at
// the grapple point and, while attached, lets go when the point asks for it (state 3 to state 4).
// Names and layouts are placeholders.
#include <math.h>

#include "base/math/Vector3.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CCharacterMovement.h"
#include "game/UnkActor.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkStateMachineFind.h"
#include "game/UnkXformNode.h"
#include "types.h"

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

// A component: its actor at +0x10.
struct UnkGrappleOwnerComponent {
    u8 unk_0x0[0x10];
    UnkActor* actor;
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

// The grapple point: a reflected object whose virtual 0x188 gives where to aim.
struct UnkGrapplePoint_l81aad8 {
    virtual const base::reflection::CClass* refl_GetDynamicClass() const;
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void vf_0x20();
    virtual void vf_0x28();
    virtual void vf_0x30();
    virtual void vf_0x38();
    virtual void vf_0x40();
    virtual void vf_0x48();
    virtual void vf_0x50();
    virtual void vf_0x58();
    virtual void vf_0x60();
    virtual void vf_0x68();
    virtual void vf_0x70();
    virtual void vf_0x78();
    virtual void vf_0x80();
    virtual void vf_0x88();
    virtual void vf_0x90();
    virtual void vf_0x98();
    virtual void vf_0xa0();
    virtual void vf_0xa8();
    virtual void vf_0xb0();
    virtual void vf_0xb8();
    virtual void vf_0xc0();
    virtual void vf_0xc8();
    virtual void vf_0xd0();
    virtual void vf_0xd8();
    virtual void vf_0xe0();
    virtual void vf_0xe8();
    virtual void vf_0xf0();
    virtual void vf_0xf8();
    virtual void vf_0x100();
    virtual void vf_0x108();
    virtual void vf_0x110();
    virtual void vf_0x118();
    virtual void vf_0x120();
    virtual void vf_0x128();
    virtual void vf_0x130();
    virtual void vf_0x138();
    virtual void vf_0x140();
    virtual void vf_0x148();
    virtual void vf_0x150();
    virtual void vf_0x158();
    virtual void vf_0x160();
    virtual void vf_0x168();
    virtual void vf_0x170();
    virtual void vf_0x178();
    virtual void vf_0x180();
    virtual base::math::Vector3 GetAimPosition();
};

struct UnkGrapplePointRef_l81aad8 {
    u8 pad_0x0[0x10];
    UnkGrapplePoint_l81aad8* point;
};

// The actor's movement: a speed at +0x1dc.
struct UnkGrappleMovement_l81aad8 {
    u8 pad_0x0[0x1dc];
    f32 field_0x1dc;
};

struct UnkGrappleBeam_l81aad8 {
    u8 pad_0x0[0x30];
    UnkActor* actor;
    u8 pad_0x38[0x40 - 0x38];
    f32 dirX;
    f32 dirY;
    f32 dirZ;
    u8 pad_0x4c[0x230 - 0x4c];
    UnkGrappleOwnerComponent* owner;
    u8 pad_0x238[0x480 - 0x238];
    UnkGrappleStateMachine_l81ade8 machine;  // 0xb0 bytes
    UnkGrappleLink* link;
    f32 distance;
    u8 pad_0x53c[0x540 - 0x53c];
    f32 startDistance;
    u8 pad_0x544[0x548 - 0x544];
    UnkGrapplePointRef_l81aad8* pointRef;
    u8 pad_0x550[0x710 - 0x550];
    f32 time;
    u8 pad_0x714;
    bool field_0x715;
};
static_assert(__builtin_offsetof(UnkGrappleBeam_l81aad8, machine) == 0x480, "layout");
static_assert(__builtin_offsetof(UnkGrappleBeam_l81aad8, pointRef) == 0x548, "layout");
static_assert(__builtin_offsetof(UnkGrappleBeam_l81aad8, field_0x715) == 0x715, "layout");

struct UnkGrappleBeam_l81ade8;
void fn_710081ade8(UnkGrappleBeam_l81ade8* self);
struct UnkTarget1449;
bool fn_710081b0d0(UnkTarget1449* self, bool flag);

static inline bool IsNearZero(f32 v) {
    return v - 0.001f <= 0.0f && v + 0.001f >= 0.0f;
}

// NON_MATCHING(minor): the same instructions in another order or with other registers; proved equivalent by tools/equiv_test.py.
void fn_710081aad8(UnkGrappleBeam_l81aad8* self, f32 dt) {
    self->time += dt;
    fn_710081ade8(reinterpret_cast<UnkGrappleBeam_l81ade8*>(self));

    if (UnkGrapplePointRef_l81aad8* ref = self->pointRef) {
        if (UnkGrapplePoint_l81aad8* point = ref->point) {
            base::math::Vector3 aim = point->GetAimPosition();
            base::math::Vector3 from =
                reinterpret_cast<const Transform*>(self->actor->field_0x38)->GetTranslation();
            base::math::Vector3 delta(aim.x - from.x, aim.y - from.y, aim.z - from.z);
            f32 lenSq = delta.x * delta.x + delta.y * delta.y + delta.z * delta.z;
            if (lenSq > 1e-5f) {
                f32 len = sqrtf(lenSq);
                f32 inv = 1.0f / len;
                self->distance = len;
                self->startDistance = len;
                self->dirX = delta.x * inv;
                self->dirY = delta.y * inv;
                self->dirZ = delta.z * inv;
            }
        }
    }

    if (!(self->distance > 0.0f))
        return;

    if (!fn_710081b0d0(reinterpret_cast<UnkTarget1449*>(self), false)) {
        UnkGrapplePoint_l81aad8* point = self->pointRef->point;
        if (!fn_710009d50c(point->refl_GetDynamicClass(), fn_710082d5b8()))
            return;
        f32 speed = static_cast<UnkGrappleMovement_l81aad8*>(self->owner->actor->field_0x1f0)->field_0x1dc;
        if (!(!IsNearZero(speed) && speed < 0.0f))
            return;
    }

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

    UnkGrappleState_l81ade8* cur = self->machine.current;
    self->field_0x715 = false;
    if (cur && cur->id == 3)
        self->machine.RequestState(4);
}
