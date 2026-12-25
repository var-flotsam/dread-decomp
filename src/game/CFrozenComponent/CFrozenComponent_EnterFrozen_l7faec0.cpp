// CFrozenComponent's unit: when the component counts as frozen (machine state 2 to 4, not 4 while the owner is in
// an ignore-recovery track), asks its state machine for state 1.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/reflection/UnkClassGetters.h"
#include "game/UnkAnimationComponent.h"
#include "base/UnkCountedArray.h"
#include "types.h"

struct UnkFrozenState_l7faec0 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10(s32 previous);  // entered
    virtual void vf_0x18(s32 next);      // left
    u64 field_0x8;
    s32 id;
};
struct UnkFrozenMachine_l7faec0 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void vf_0x20(UnkFrozenState_l7faec0* previous, UnkFrozenState_l7faec0* next);
    virtual void vf_0x28(UnkFrozenState_l7faec0* current, UnkFrozenState_l7faec0* next);
    u64 field_0x8;
    UnkFrozenState_l7faec0* current;
    UnkFrozenState_l7faec0* previous;
    base::UnkCountedArray<UnkFrozenState_l7faec0*, 16> states;
    s32 pending;
    bool busy;
};

struct UnkFrozenOwner_l7faec0 {
    u8 pad_0x0[0x220];
    UnkAnimationComponent* animation;
};

struct UnkFrozenComponent_l7faec0 {
    u8 pad_0x0[0x30];
    UnkFrozenOwner_l7faec0* owner;
    u8 pad_0x38[0x1f0];
    UnkFrozenMachine_l7faec0 machine;
};
static_assert(__builtin_offsetof(UnkFrozenComponent_l7faec0, machine) == 0x228, "layout");
static_assert(__builtin_offsetof(UnkFrozenMachine_l7faec0, pending) == 0xa4, "layout");

// Switches from `current` to state `id` and clears the pending id.
static inline void SwitchState_l7faec0(UnkFrozenMachine_l7faec0* self, s32 id, UnkFrozenState_l7faec0* current) {
    if (!current || current->id != id) {
        if (UnkFrozenState_l7faec0* next = base::FindState(self->states, id)) {
            if (current) {
                current->vf_0x18(id);
                self->vf_0x28(self->current, next);
            }
            self->previous = self->current;
            self->current = next;
            next->vf_0x10(self->previous ? self->previous->id : 5);
            self->vf_0x20(self->previous, next);
        }
    }
    self->pending = 5;
}

// Asks for state `id` ; switches now unless the machine is busy.
static inline void RequestState_l7faec0(UnkFrozenMachine_l7faec0* self, s32 id) {
    self->pending = id;
    if (self->busy)
        return;
    SwitchState_l7faec0(self, id, self->current);
}

// The current state's id, or 5 when there is none.
static inline s32 CurrentStateId_l7faec0(const UnkFrozenMachine_l7faec0* self) {
    return self->current ? self->current->id : 5;
}

// The owner's animation component, or null without an owner.
static inline UnkAnimationComponent* AnimationOf_l7faec0(const UnkFrozenOwner_l7faec0* owner) {
    return owner ? owner->animation : nullptr;
}

// States 2 and 3 count as frozen, and state 4 does unless the owner's animation is ignoring the recovery.
static inline bool IsFrozen_l7faec0(const UnkFrozenComponent_l7faec0* self) {
    s32 state = CurrentStateId_l7faec0(&self->machine);
    UnkAnimationComponent* animation = AnimationOf_l7faec0(self->owner);
    bool recovering = state == 4;
    if (recovering && animation && fn_710117b348(animation, fn_7100c33128()))
        return false;
    return (state >= 2 && state <= 3) || recovering;
}

bool fn_71007faec0(UnkFrozenComponent_l7faec0* self) {
    if (IsFrozen_l7faec0(self))
        RequestState_l7faec0(&self->machine, 1);
    return false;
}
