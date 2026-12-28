// CCentralUnitCannonAIComponent's unit: if the state machine is in one of states 2 to 5, requests state 6; returns
// whether it is on its way there or was in state 1 or 6 already.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkCountedArray.h"
#include "types.h"

struct UnkCannonState_l3fc1e4 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10(s32 previous);  // entered
    virtual void vf_0x18(s32 next);      // left
    u64 field_0x8;
    s32 id;
};

struct UnkCannonMachine_l3fc1e4 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void vf_0x20(UnkCannonState_l3fc1e4* previous, UnkCannonState_l3fc1e4* next);  // after entering
    virtual void vf_0x28(UnkCannonState_l3fc1e4* current, UnkCannonState_l3fc1e4* next);   // after leaving

    u64 field_0x8;
    UnkCannonState_l3fc1e4* current;
    UnkCannonState_l3fc1e4* previous;
    base::UnkCountedArray<UnkCannonState_l3fc1e4*, 16> states;
    s32 pending;
    bool busy;

    static const s32 kNoState = 0x7fffffff;

    // The state with the id, or null.
    // CLEANUP(steering): empty barrier: the states' address added to the component, not the machine
    UnkCannonState_l3fc1e4* FindState(s32 id) {
        u8* storage = states.storage;
        // Keeps the states' address from being derived from the machine's: the original adds it to the component.
        asm("" : "+r"(storage));
        UnkCannonState_l3fc1e4** slot;
        return base::FindStateSlot(storage, states.count, id, slot) ? *slot : nullptr;
    }

    // CLEANUP(steering): empty barrier: FindState's, the states' address added to the component, not the machine
    void RequestState(s32 id) {
        pending = id;
        if (busy)
            return;
        UnkCannonState_l3fc1e4* cur = current;
        if (!cur || cur->id != id) {
            if (UnkCannonState_l3fc1e4* next = FindState(id)) {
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

struct UnkCannonAI_l3fc1e4 {
    u8 pad_0x0[0x14978];
    UnkCannonMachine_l3fc1e4 machine;
};
static_assert(__builtin_offsetof(UnkCannonAI_l3fc1e4, machine) == 0x14978, "layout");
static_assert(__builtin_offsetof(UnkCannonMachine_l3fc1e4, pending) == 0xa4, "layout");

// CLEANUP(steering): empty barrier: FindState's, the states' address added to the component, not the machine
bool fn_71003fc1e4(void* component) {
    UnkCannonAI_l3fc1e4* self = static_cast<UnkCannonAI_l3fc1e4*>(component);
    UnkCannonState_l3fc1e4* cur = self->machine.current;
    if (!cur)
        return false;
    switch (cur->id) {
    default:
        return false;
    case 1:
    case 6:
        return true;
    case 2:
    case 3:
    case 4:
    case 5:
        self->machine.RequestState(6);
        return true;
    }
}
