// CFrozenComponent's unit: when the state machine is in one of the frozen states (2 to 4) and the owner is not
// in an ignoring track, asks the machine for state 1. Names and layouts are placeholders.
#include "base/reflection/UnkClassGetters.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkStateMachineFind.h"
#include "types.h"

struct UnkFrozenState_l7faec0 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10(s32 previous);  // entered
    virtual void vf_0x18(s32 next);      // left
    u64 field_0x8;
    s32 id;
};

typedef UnkFrozenState_l7faec0* __attribute__((aligned(4))) UnkFrozenStatePtr_l7faec0;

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
    u32 count;
    UnkFrozenStatePtr_l7faec0 states[16];
    s32 pending;
    bool busy;

    static const s32 kNoState = 5;

    void RequestState(s32 id) {
        pending = id;
        if (busy)
            return;
        UnkFrozenState_l7faec0* cur = current;
        if (!cur || cur->id != id) {
            if (UnkFrozenState_l7faec0* next = FindStateById(states, count, id)) {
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

bool fn_71007faec0(UnkFrozenComponent_l7faec0* self) {
    UnkFrozenMachine_l7faec0* machine = &self->machine;
    s32 id = UnkFrozenMachine_l7faec0::kNoState;
    if (machine->current)
        id = machine->current->id;
    UnkFrozenOwner_l7faec0* owner = self->owner;
    bool frozen = id == 4;
    bool ignored = false;
    if (owner && frozen && owner->animation)
        ignored = fn_710117b348(owner->animation, fn_7100c33128());
    if (!ignored && ((id & ~1) == 2 || frozen))
        machine->RequestState(1);
    return false;
}
