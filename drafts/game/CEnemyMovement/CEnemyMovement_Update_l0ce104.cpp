// CEnemyMovement unit: updates a small state machine (states 0-6): applies the pending state, then updates
// the current state and applies what it asked for, at most ten times, while marked busy.
// Names and layouts are placeholders.
#include "game/UnkStateMachineFind.h"
#include "types.h"

struct UnkSmState_l0ce104 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10(s32 previous);  // entered
    virtual void vf_0x18(s32 next);      // left
    virtual void vf_0x20(f32 dt);        // updated
    u64 field_0x8;
    u32 id;
};

typedef UnkSmState_l0ce104* __attribute__((aligned(4))) UnkSmStatePtr_l0ce104;

struct UnkSmMachine_l0ce104 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void vf_0x20(UnkSmState_l0ce104* previous, UnkSmState_l0ce104* next);
    virtual void vf_0x28(UnkSmState_l0ce104* current, UnkSmState_l0ce104* next);

    u64 field_0x8;
    UnkSmState_l0ce104* current;
    UnkSmState_l0ce104* previous;
    u32 count;
    UnkSmStatePtr_l0ce104 states[16];
    u32 pending;
    bool busy;
};
static_assert(__builtin_offsetof(UnkSmMachine_l0ce104, pending) == 0xa4, "layout");

static const u32 kNoState_l0ce104 = 0x7fffffff;

static inline bool FindState_l0ce104(UnkSmMachine_l0ce104* self, u32 id, UnkSmState_l0ce104*& out) {
    out = FindStateById(self->states, self->count, id);
    return out != nullptr;
}

// Switches to state `id` (state 0 may be "no state") and clears the pending id.
static inline void SwitchState_l0ce104(UnkSmMachine_l0ce104* self, u32 id, UnkSmState_l0ce104* current) {
    if (!current || current->id != id) {
        UnkSmState_l0ce104* found;
        UnkSmState_l0ce104* next;
        u32 enter;
        if (FindState_l0ce104(self, id, found)) {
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
            typedef void (*EnteredFn)(UnkSmState_l0ce104*, s32);
            s32 previous_id = self->previous ? self->previous->id : kNoState_l0ce104;
            EnteredFn entered = (*reinterpret_cast<EnteredFn**>(found))[2];
            entered(next, previous_id);
            self->vf_0x20(self->previous, next);
        }
    }
done:
    self->pending = kNoState_l0ce104;
}

static inline void Apply_l0ce104(UnkSmMachine_l0ce104* self) {
    u32 id = self->pending;
    if (id > 6)
        return;
    SwitchState_l0ce104(self, id, self->current);
}

// Applies the pending state, then updates the current state and applies what it asked for, at most ten
// times, while marked busy.
static inline void Update_l0ce104(UnkSmMachine_l0ce104* self, f32 dt) {
    self->busy = true;
    if (self->pending != kNoState_l0ce104)
        Apply_l0ce104(self);
    for (u32 i = 0; i < 10; i++) {
        UnkSmState_l0ce104* current = self->current;
        if (!current)
            break;
        current->vf_0x20(dt);
        if (self->pending == kNoState_l0ce104)
            break;
        Apply_l0ce104(self);
    }
    self->busy = false;
}

void fn_71010ce104(UnkSmMachine_l0ce104* self, f32 dt) {
    Update_l0ce104(self, dt);
}
