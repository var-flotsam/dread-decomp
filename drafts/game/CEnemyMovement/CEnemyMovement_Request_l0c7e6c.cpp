// CEnemyMovement unit: handles a movement request. Requests for state 0 or "none" (5) go to the current state;
// others notify the change callback, go to the requested state and switch the state machine at +0x838 to it.
// Names and layouts are placeholders.
#include "game/CEnemyMovement.h"
#include "game/UnkStateMachineFind.h"
#include "types.h"

struct UnkMoveRequest_l0c7e6c {
    u8 pad_0x0[0x38];
    u32 state;  // 0x38
};

struct UnkMoveState_l0c7e6c {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10(u32 previous);  // entered
    virtual void vf_0x18(u32 next);      // left
    virtual void vf_0x20();
    virtual void vf_0x28();
    virtual void vf_0x30();
    virtual void vf_0x38();
    virtual void vf_0x40();
    virtual void vf_0x48();
    virtual void vf_0x50();
    virtual void vf_0x58();
    virtual void vf_0x60(UnkMoveRequest_l0c7e6c* request, bool flag);
    u64 field_0x8;
    u32 id;
};
typedef UnkMoveState_l0c7e6c* __attribute__((aligned(4))) UnkMoveStatePtr_l0c7e6c;

struct UnkMoveMachine_l0c7e6c {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void vf_0x20(UnkMoveState_l0c7e6c* previous, UnkMoveState_l0c7e6c* next);
    virtual void vf_0x28(UnkMoveState_l0c7e6c* current, UnkMoveState_l0c7e6c* next);
    u64 field_0x8;
    UnkMoveState_l0c7e6c* current;
    UnkMoveState_l0c7e6c* previous;
    u32 count;
    UnkMoveStatePtr_l0c7e6c states[16];
    u32 pending;
    bool busy;
};

struct UnkStateChangeCallback_l0c7e6c {
    void* context;
    void (*fn)(void* context, u32 from, u32 to);
};

struct UnkEnemyMovement_l0c7e6c {
    u8 pad_0x0[0x838];
    UnkMoveMachine_l0c7e6c machine;  // 0x838
    u8 pad_0x8e8[0x19d0 - 0x8e8];
    UnkStateChangeCallback_l0c7e6c on_state_change;  // 0x19d0
};
static_assert(__builtin_offsetof(UnkEnemyMovement_l0c7e6c, machine.pending) == 0x8dc, "layout");
static_assert(__builtin_offsetof(UnkEnemyMovement_l0c7e6c, on_state_change) == 0x19d0, "layout");

// States 0 and 5 are not states of the machine.
static inline bool IsStateless_l0c7e6c(u32 state) {
    return state == 0 || state == 5;
}

// The current state's id, or 5 when there is none.
static inline u32 CurrentStateId_l0c7e6c(const UnkMoveMachine_l0c7e6c* self) {
    return self->current ? self->current->id : 5;
}

// Switches to state `id` (0 may have no state object) and clears the pending id.
static inline void SwitchState_l0c7e6c(UnkMoveMachine_l0c7e6c* self, u32 id) {
    UnkMoveState_l0c7e6c* current = self->current;
    if (!current || current->id != id) {
        UnkMoveState_l0c7e6c* next = FindStateById(self->states, self->count, id);
        if (next || id == 0) {
            if (current) {
                current->vf_0x18(id);
                self->vf_0x28(self->current, next);
            }
            self->previous = self->current;
            self->current = next;
            if (next) {
                next->vf_0x10(self->previous ? self->previous->id : 5);
                self->vf_0x20(self->previous, next);
            }
        }
    }
    self->pending = 5;
}

// CLEANUP(steering): barrier: FindStateById's (game/UnkStateMachineFind.h) keeps the test of the byte count
void fn_71010c7e6c(UnkEffectSink* sink, void* params, u32 flags) {
    auto* self = reinterpret_cast<UnkEnemyMovement_l0c7e6c*>(sink);
    auto* request = static_cast<UnkMoveRequest_l0c7e6c*>(params);
    u32 state = request->state;
    if (IsStateless_l0c7e6c(state)) {
        // No state of its own: the current state handles it.
        if (UnkMoveState_l0c7e6c* current = self->machine.current)
            current->vf_0x60(request, flags & 1);
        return;
    }
    if (self->on_state_change.fn && CurrentStateId_l0c7e6c(&self->machine) != state) {
        self->on_state_change.fn(self->on_state_change.context, CurrentStateId_l0c7e6c(&self->machine),
                                 state);
    }
    if (state <= 4) {
        if (UnkMoveState_l0c7e6c* target =
                FindStateById(self->machine.states, self->machine.count, state))
            target->vf_0x60(request, flags & 1);
    }

    self->machine.pending = state;
    if (!self->machine.busy && state <= 4)
        SwitchState_l0c7e6c(&self->machine, state);
}
