// CCentralUnitCannonAIComponent's unit: if the state machine is in one of states 2 to 5, requests state 6 and
// returns true; states 1 and 6 also return true, anything else false. Names and layouts are placeholders.
#include "game/UnkStateMachineFind.h"
#include "types.h"

struct UnkCannonState_l3fc1e4 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10(s32 previous);  // entered
    virtual void vf_0x18(s32 next);      // left
    u64 field_0x8;
    s32 id;
};

typedef UnkCannonState_l3fc1e4* __attribute__((aligned(4))) UnkCannonStatePtr_l3fc1e4;

struct UnkCannonMachine_l3fc1e4 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void vf_0x20(UnkCannonState_l3fc1e4* previous, UnkCannonState_l3fc1e4* next);
    virtual void vf_0x28(UnkCannonState_l3fc1e4* current, UnkCannonState_l3fc1e4* next);

    u64 field_0x8;
    UnkCannonState_l3fc1e4* current;
    UnkCannonState_l3fc1e4* previous;
    u32 count;
    UnkCannonStatePtr_l3fc1e4 states[16];
    s32 pending;
    bool busy;

    static const s32 kNoState = 0x7fffffff;

    void RequestState(s32 id) {
        pending = id;
        if (busy)
            return;
        UnkCannonState_l3fc1e4* cur = current;
        if (!cur || cur->id != id) {
            if (UnkCannonState_l3fc1e4* next = FindStateById(states, count, id)) {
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

bool fn_71003fc1e4(UnkCannonAI_l3fc1e4* self) {
    UnkCannonState_l3fc1e4* cur = self->machine.current;
    if (!cur)
        return false;
    switch (cur->id) {
    case 2:
    case 3:
    case 4:
    case 5:
        self->machine.RequestState(6);
        return true;
    case 1:
    case 6:
        return true;
    default:
        return false;
    }
}
