// CSamusGrappleMovementState's unit (tools/tu_map.py, unit 1461): switches the state machine at +0x188 to state 1
// at once, whether or not it is busy, and drops the reference held at +0xb18.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkCountedArray.h"
#include "types.h"

struct UnkGrappleState_l99a51c {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10(s32 previous);  // entered
    virtual void vf_0x18(s32 next);      // left
    u64 field_0x8;
    u32 id;
};

struct UnkGrappleMachine_l99a51c {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void vf_0x20(UnkGrappleState_l99a51c* previous, UnkGrappleState_l99a51c* next);  // after entering
    virtual void vf_0x28(UnkGrappleState_l99a51c* current, UnkGrappleState_l99a51c* next);   // after leaving

    u64 field_0x8;
    UnkGrappleState_l99a51c* current;
    UnkGrappleState_l99a51c* previous;
    base::UnkCountedArray<UnkGrappleState_l99a51c*, 16> states;
    u32 pending;
    bool busy;

    static const u32 kNoState = 5;

    void SwitchState(u32 id) {
        UnkGrappleState_l99a51c* old = current;
        if (old && old->id == id)
            return;
        UnkGrappleState_l99a51c* next = base::FindState(states, id);
        if (!next)
            return;
        if (old) {
            old->vf_0x18(id);
            vf_0x28(current, next);
        }
        previous = current;
        current = next;
        next->vf_0x10(previous ? previous->id : kNoState);
        vf_0x20(previous, next);
    }

    // Switches to the state asked for, if any.
    void ApplyPending() {
        if (pending == kNoState)
            return;
        SwitchState(pending);
        pending = kNoState;
    }

    // Asks for state `id`; a busy machine switches later.
    void RequestState(u32 id) {
        pending = id;
        if (!busy)
            ApplyPending();
    }
};
static_assert(__builtin_offsetof(UnkGrappleMachine_l99a51c, pending) == 0xa4, "layout");

struct UnkGrappleRef_l99a51c {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();  // destroys it
    s32 refcount;
};

struct UnkGrappleMovement_l99a51c {
    u8 pad_0x0[0x188];
    UnkGrappleMachine_l99a51c machine;  // 0x188
    u8 pad_0x238[0xb18 - 0x238];
    UnkGrappleRef_l99a51c* field_0xb18;
};
static_assert(__builtin_offsetof(UnkGrappleMovement_l99a51c, field_0xb18) == 0xb18, "layout");

void fn_710099a51c(UnkGrappleMovement_l99a51c* self) {
    self->machine.RequestState(1);
    self->machine.ApplyPending();
    if (UnkGrappleRef_l99a51c* ref = self->field_0xb18) {
        if (--ref->refcount == 0)
            ref->vf_0x10();
        self->field_0xb18 = nullptr;
    }
}
