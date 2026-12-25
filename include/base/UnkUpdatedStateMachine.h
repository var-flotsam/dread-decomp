#pragma once

// The engine's small state machine as its out-of-line update shows it: up to 16 states found by id, a pending
// id (None when nothing is asked for) and a busy flag set while it updates. Each unit instantiates it with its
// own state type, last valid id and "none" id.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkCountedArray.h"
#include "types.h"

namespace base {

// A state updated through slot 0x20.
struct UnkUpdatedState {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10(s32 previous);  // entered
    virtual void vf_0x18(s32 next);      // left
    virtual void vf_0x20(f32 dt);        // updated
    u64 field_0x8;
    u32 id;

    void Update(f32 dt) { vf_0x20(dt); }
};

// A state updated through slot 0x48.
struct UnkUpdatedMovementState {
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

    void Update(f32 dt) { vf_0x48(dt); }
};

template <class State, u32 Last, u32 None>
struct UnkUpdatedStateMachine {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void vf_0x20(State* previous, State* next);  // after entering
    virtual void vf_0x28(State* current, State* next);   // after leaving

    u64 field_0x8;
    State* current;
    State* previous;
    UnkCountedArray<State*, 16> states;
    u32 pending;
    bool busy;

    static const u32 kLastRepeat = 8;  // repeats count from 0: at most ten updates with the first

    bool Find(u32 id, State*& out) {
        out = FindState(states, id);
        return out != nullptr;
    }

    // Leaves the current state for state `id`; only state 0 may be missing, which leaves it for none.
    void SwitchState(u32 id) {
        State* old = current;
        if (old && old->id == id)
            return;
        State* found;
        State* next;
        bool enter;
        if (Find(id, found)) {
            next = found;
            enter = true;
        } else {
            if (id != 0)
                return;
            next = nullptr;
            enter = false;
        }
        if (old) {
            old->vf_0x18(id);
            vf_0x28(current, next);
        }
        previous = current;
        current = found;
        if (enter) {
            typedef void (*EnteredFn)(State*, s32);
            s32 previous_id = previous ? previous->id : None;
            EnteredFn entered = (*reinterpret_cast<EnteredFn**>(found))[2];
            entered(next, previous_id);
            vf_0x20(previous, next);
        }
    }

    void ApplyPending() {
        u32 id = pending;
        if (id > Last)
            return;
        SwitchState(id);
        pending = None;
    }

    // Updates the current state and applies the state its update asks for; whether it asked for one.
    bool UpdateCurrent(f32 dt) {
        current->Update(dt);
        if (pending == None)
            return false;
        ApplyPending();
        return true;
    }
};

}  // namespace base
