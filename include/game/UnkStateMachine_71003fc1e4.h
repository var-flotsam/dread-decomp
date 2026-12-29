#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/StateMachine.h"
#include "base/UnkCountedArray.h"
#include "types.h"

// The state machine at +0x14978 of the component fn_71003fc1e4 takes: up to 16 states found by id, 0x7fffffff for
// none.
struct UnkStateMachine_71003fc1e4 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void vf_0x20(base::State* previous, base::State* next);  // after entering
    virtual void vf_0x28(base::State* current, base::State* next);   // after leaving

    u64 field_0x8;
    base::State* current;
    base::State* previous;
    base::UnkCountedArray<base::State*, 16> states;
    s32 pending;
    bool busy;

    static const s32 kNoState = 0x7fffffff;

    // The state with the id, or null.
    // CLEANUP(steering): empty barrier: the states' address added to the component, not the machine
    base::State* FindState(s32 id) {
        u8* storage = states.storage;
        // Keeps the states' address from being derived from the machine's: the original adds it to the component.
        asm("" : "+r"(storage));
        base::State** slot;
        return base::FindStateSlot(storage, states.count, id, slot) ? *slot : nullptr;
    }

    // CLEANUP(steering): empty barrier: FindState's, the states' address added to the component, not the machine
    void RequestState(s32 id) {
        pending = id;
        if (busy)
            return;
        base::State* cur = current;
        if (!cur || cur->id != id) {
            if (base::State* next = FindState(id)) {
                if (cur) {
                    cur->OnLeave(id);
                    vf_0x28(current, next);
                }
                previous = current;
                current = next;
                next->OnEnter(previous ? previous->id : kNoState);
                vf_0x20(previous, next);
            }
        }
        pending = kNoState;
    }
};
static_assert(__builtin_offsetof(UnkStateMachine_71003fc1e4, pending) == 0xa4, "layout");
