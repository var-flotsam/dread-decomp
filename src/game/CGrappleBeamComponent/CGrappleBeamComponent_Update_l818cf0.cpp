// CGrappleBeamComponent unit (tools/tu_map.py unit 1277): the beam's update. Aims along the owner's bone, runs
// the state machine at +0x480 and, in state 4, asks for state 1 when the aim turned by more than a quarter of pi.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>

#include "base/UnkCountedArray.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CGrappleBeamComponent.h"
#include "game/UnkMovementComponent.h"
#include "game/UnkTU437.h"
#include "game/UnkBeamVec_ovb0138.h"
#include "game/UnkVec3fOps.h"
#include "types.h"

using base::reflection::ReflectedObject;

struct UnkGrappleBeamPos_ovb0047;
struct UnkGrappleBeam_l8194e8;
void fn_71008194e8(UnkGrappleBeam_l8194e8* self);

struct UnkGrappleState_l818cf0 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10(s32 previous);  // entered
    virtual void vf_0x18(s32 next);      // left
    virtual void vf_0x20(f32 dt);        // updated
    u64 field_0x8;
    u32 id;  // 0x10
};

// The beam's state machine: states 0 to 4, 5 for none.
struct UnkGrappleMachine_l818cf0 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void vf_0x20(UnkGrappleState_l818cf0* previous, UnkGrappleState_l818cf0* next);
    virtual void vf_0x28(UnkGrappleState_l818cf0* current, UnkGrappleState_l818cf0* next);

    u64 field_0x8;
    UnkGrappleState_l818cf0* current;   // 0x10
    UnkGrappleState_l818cf0* previous;  // 0x18
    base::UnkCountedArray<UnkGrappleState_l818cf0*, 16> states;  // 0x20
    u32 pending;  // 0xa4
    bool busy;    // 0xa8
};
static_assert(__builtin_offsetof(UnkGrappleMachine_l818cf0, pending) == 0xa4, "layout");

static inline bool FindState_l818cf0(UnkGrappleMachine_l818cf0* self, u32 id, UnkGrappleState_l818cf0*& out) {
    out = base::FindState(self->states, id);
    return out != nullptr;
}

// Moves to state `id` (none for id 0), then clears the request.
// CLEANUP(steering): goto: one exit for the unknown id and the transition, as the original branches
static inline void SwitchState_l818cf0(UnkGrappleMachine_l818cf0* self, u32 id) {
    UnkGrappleState_l818cf0* current = self->current;
    if (!current || current->id != id) {
        UnkGrappleState_l818cf0* found;
        UnkGrappleState_l818cf0* next;
        u32 enter;
        if (FindState_l818cf0(self, id, found)) {
            next = found;
            enter = true;
        } else {
            if (id != 0)
                // An id that no state has changes nothing: leave through the common exit.
                goto done;
            enter = false;
            next = nullptr;
        }
        if (current) {
            current->vf_0x18(id);
            self->vf_0x28(self->current, next);
        }
        self->previous = self->current;
        self->current = found;
        if (enter) {
            // The entered slot is read from the stored pointer and called on `next` (the same object).
            typedef void (*EnteredFn)(UnkGrappleState_l818cf0*, s32);
            s32 previous_id = self->previous ? self->previous->id : 5;
            EnteredFn entered = (*reinterpret_cast<EnteredFn**>(found))[2];
            entered(next, previous_id);
            self->vf_0x20(self->previous, next);
        }
    }
done:
    self->pending = 5;
}

static inline void ApplyPending_l818cf0(UnkGrappleMachine_l818cf0* self) {
    u32 id = self->pending;
    if (id > 4)
        return;
    SwitchState_l818cf0(self, id);
}

static inline void Request_l818cf0(UnkGrappleMachine_l818cf0* self, u32 id) {
    self->pending = id;
    if (id > 4 || self->busy)
        return;
    SwitchState_l818cf0(self, id);
}

static inline void Update_l818cf0(UnkGrappleMachine_l818cf0* self, f32 dt) {
    self->busy = true;
    ApplyPending_l818cf0(self);
    u32 i = 0;
    while (UnkGrappleState_l818cf0* state = self->current) {
        state->vf_0x20(dt);
        if (self->pending == 5)
            break;
        ApplyPending_l818cf0(self);
        if (++i == 10)
            break;
    }
    self->busy = false;
}

struct UnkGrappleSamusAnimation_l818cf0 : ReflectedObject {
    u8 pad_0x8[0x530 - 0x8];
    u32 bone;  // 0x530
};

struct UnkGrappleOwner_l818cf0 {
    u8 pad_0x0[0x220];
    ReflectedObject* animation;  // 0x220
    u8 pad_0x228[0x2b0 - 0x228];
    void* skeleton;  // 0x2b0
};

struct UnkGrappleLink_l818cf0 {
    u8 pad_0x0[0x10];
    UnkGrappleOwner_l818cf0* owner;  // 0x10
};

struct UnkGrappleBeam_l818cf0 {
    u8 pad_0x0[0x40];
    base::math::Vector3 aim;  // 0x40
    u8 pad_0x4c[0x230 - 0x4c];
    UnkGrappleLink_l818cf0* link;  // 0x230
    u8 pad_0x238[0x480 - 0x238];
    UnkGrappleMachine_l818cf0 machine;  // 0x480
};
static_assert(__builtin_offsetof(UnkGrappleBeam_l818cf0, machine) == 0x480, "layout");

void fn_7100818cf0(UnkGrappleBeam_l818cf0* self, f32 dt) {
    fn_71010d1a90(reinterpret_cast<UnkMovementComponent*>(self), dt);
    fn_71008191e4(reinterpret_cast<UnkGrappleBeamPos_ovb0047*>(self));
    base::math::Vector3 old_aim(self->aim.x, self->aim.y, self->aim.z);

    base::math::Vector3 dir(1.0f, 0.0f, 0.0f);
    UnkGrappleOwner_l818cf0* owner = self->link->owner;
    void* skeleton = owner->skeleton;
    ReflectedObject* animation = owner->animation;
    u32 bone = 0;
    if (animation && fn_710009d50c(animation->refl_GetDynamicClass(), fn_7100713bb0()))
        bone = static_cast<UnkGrappleSamusAnimation_l818cf0*>(animation)->bone;
    fn_710034f54c(skeleton, bone, reinterpret_cast<UnkBeamVec_ovb0138*>(&dir));
    self->aim = dir;

    Update_l818cf0(&self->machine, dt);
    if (self->machine.pending == 5 && self->machine.current && self->machine.current->id == 1)
        return;
    fn_71008194e8(reinterpret_cast<UnkGrappleBeam_l8194e8*>(self));
    if (!self->machine.current || self->machine.current->id != 4)
        return;
    f32 turn = Dot(Normalized(old_aim), Normalized(self->aim));
    turn = !(turn >= 1.0f) ? turn : 1.0f;
    turn = !(turn < -1.0f) ? turn : -1.0f;
    if (acosf(turn) > 0.785398185f)
        Request_l818cf0(&self->machine, 1);
}
