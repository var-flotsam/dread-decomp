// CEnemyMovement unit: updates the movement's state machine (states 0-4, none 5): applies the pending state,
// then updates the current state and applies what it asked for, at most ten times, while marked busy.
// Names and layouts are placeholders.
#include "game/UnkStateMachineFind.h"
#include "types.h"

struct UnkMovementStateMachine_i;

struct UnkSmState_l0c9c34 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10(s32 previous);  // entered
    virtual void vf_0x18(s32 next);      // left
    virtual void vf_0x20();
    virtual void vf_0x28();
    virtual void vf_0x30();
    virtual void vf_0x38();
    virtual void vf_0x40();
    virtual void vf_0x48(f32 dt);  // updated
    u64 field_0x8;
    u32 id;
};

typedef UnkSmState_l0c9c34* __attribute__((aligned(4))) UnkSmStatePtr_l0c9c34;

struct UnkSmMachine_l0c9c34 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void vf_0x20(UnkSmState_l0c9c34* previous, UnkSmState_l0c9c34* next);
    virtual void vf_0x28(UnkSmState_l0c9c34* current, UnkSmState_l0c9c34* next);

    u64 field_0x8;
    UnkSmState_l0c9c34* current;
    UnkSmState_l0c9c34* previous;
    u32 count;
    UnkSmStatePtr_l0c9c34 states[16];
    u32 pending;
    bool busy;
};
static_assert(__builtin_offsetof(UnkSmMachine_l0c9c34, pending) == 0xa4, "layout");

static const u32 kNoState_l0c9c34 = 5;

static inline bool FindState_l0c9c34(UnkSmMachine_l0c9c34* self, u32 id, UnkSmState_l0c9c34*& out) {
    out = FindStateById(self->states, self->count, id);
    return out != nullptr;
}

// Switches to state `id` (state 0 may be "no state") and clears the pending id.
static inline void SwitchState_l0c9c34(UnkSmMachine_l0c9c34* self, u32 id, UnkSmState_l0c9c34* current) {
    if (!current || current->id != id) {
        UnkSmState_l0c9c34* found;
        UnkSmState_l0c9c34* next;
        u32 enter;
        if (FindState_l0c9c34(self, id, found)) {
            next = found;
            enter = true;
        } else {
            if (id != 0)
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
            typedef void (*EnteredFn)(UnkSmState_l0c9c34*, s32);
            s32 previous_id = self->previous ? self->previous->id : kNoState_l0c9c34;
            EnteredFn entered = (*reinterpret_cast<EnteredFn**>(found))[2];
            entered(next, previous_id);
            self->vf_0x20(self->previous, next);
        }
    }
done:
    self->pending = kNoState_l0c9c34;
}

static inline void Apply_l0c9c34(UnkSmMachine_l0c9c34* self) {
    u32 id = self->pending;
    if (id > 4)
        return;
    SwitchState_l0c9c34(self, id, self->current);
}

void fn_71010c9c34(UnkMovementStateMachine_i* machine, f32 dt) {
    UnkSmMachine_l0c9c34* self = reinterpret_cast<UnkSmMachine_l0c9c34*>(machine);
    self->busy = true;
    if (self->pending != kNoState_l0c9c34)
        Apply_l0c9c34(self);
    u32 i = 0;
    while (UnkSmState_l0c9c34* current = self->current) {
        current->vf_0x48(dt);
        if (self->pending == kNoState_l0c9c34)
            break;
        Apply_l0c9c34(self);
        if (i > 8)
            break;
        i++;
    }
    self->busy = false;
}
