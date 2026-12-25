// CEnemyMovement unit: handles a movement request. Requests for state 0 or "none" (5) go to the current state;
// others notify the change callback, go to the requested state and switch the state machine at +0x838 to it.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkUpdatedStateMachine.h"
#include "game/CEnemyMovement.h"
#include "types.h"

struct UnkMoveRequest_l0c7e6c {
    u8 pad_0x0[0x38];
    u32 state;  // 0x38
};

struct UnkMoveState_l0c7e6c {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10(s32 previous);  // entered
    virtual void vf_0x18(s32 next);      // left
    virtual void vf_0x20();
    virtual void vf_0x28();
    virtual void vf_0x30();
    virtual void vf_0x38();
    virtual void vf_0x40();
    virtual void vf_0x48();
    virtual void vf_0x50();
    virtual void vf_0x58();
    virtual void vf_0x60(UnkMoveRequest_l0c7e6c* request, bool flag);  // handles a request
    u64 field_0x8;
    u32 id;
};

struct UnkMoveMachine_l0c7e6c : base::UnkUpdatedStateMachine<UnkMoveState_l0c7e6c, 4, 5> {
    // The current state's id, or 5 when there is none.
    inline u32 CurrentId() const { return current ? current->id : 5; }
};

// Hands the request to the state it names and changes to that state unless the machine is busy.
static inline void RequestState(UnkMoveMachine_l0c7e6c* machine, u32 id, UnkMoveRequest_l0c7e6c* request, bool flag) {
    if (id <= 4) {
        if (UnkMoveState_l0c7e6c* state = base::FindState(machine->states, id))
            state->vf_0x60(request, flag);
    }
    machine->pending = id;
    if (!machine->busy && machine->pending <= 4) {
        machine->SwitchState(machine->pending);
        machine->pending = 5;
    }
}

struct UnkStateChangeCallback_l0c7e6c {
    void* context;
    void (*fn)(void* context, u32 from, u32 to);

    inline void Call(u32 from, u32 to) const { fn(context, from, to); }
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
static inline bool IsStateless(u32 state) {
    switch (state) {
    case 0:
    case 5:
        return true;
    default:
        return false;
    }
}

void fn_71010c7e6c(UnkEffectSink* sink, void* params, u32 flags) {
    auto* self = reinterpret_cast<UnkEnemyMovement_l0c7e6c*>(sink);
    auto* request = static_cast<UnkMoveRequest_l0c7e6c*>(params);
    u32 state = request->state;
    if (!IsStateless(state)) {
        if (self->on_state_change.fn && self->machine.CurrentId() != state)
            self->on_state_change.Call(self->machine.CurrentId(), state);
        RequestState(&self->machine, state, request, flags & 1);
    } else if (UnkMoveState_l0c7e6c* current = self->machine.current) {
        // No state of its own: the current state handles it.
        current->vf_0x60(request, flags & 1);
    }
}
