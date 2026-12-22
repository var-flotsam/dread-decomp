// CAbility's unit (tools/tu_map.py unit 427): moves the ability's state machine to state 3 or 4 by whether
// virtual slot 0x190 holds, then calls slot 0xa0 with true. Names and layouts are placeholders.
#include "game/UnkStateMachineFind.h"
#include "types.h"

struct UnkAbilityState_l2f9824 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10(s32 previous);  // entered
    virtual void vf_0x18(s32 next);      // left
    u64 field_0x8;
    u32 id;
};

// The states are only 4-aligned after the count.
typedef UnkAbilityState_l2f9824* __attribute__((aligned(4))) UnkAbilityStatePtr_l2f9824;

struct UnkAbilityMachine_l2f9824 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void vf_0x20(UnkAbilityState_l2f9824* previous, UnkAbilityState_l2f9824* next);  // after entering
    virtual void vf_0x28(UnkAbilityState_l2f9824* current, UnkAbilityState_l2f9824* next);   // after leaving

    u64 field_0x8;
    UnkAbilityState_l2f9824* current;
    UnkAbilityState_l2f9824* previous;
    u32 count;
    UnkAbilityStatePtr_l2f9824 states[16];
    u32 pending;
    bool busy;

    static const u32 kNoState = 7;

    // The pending state, or the current one's when none is pending.
    u32 State() const {
        u32 state = pending;
        if (state == kNoState && current)
            state = current->id;
        return state;
    }

    bool IsIn(u32 id) const {
        if (pending != kNoState)
            return pending == id;
        return current && current->id == id;
    }

    // Asks for state `id` and, unless busy, switches to it now.
    void RequestState(u32 id) {
        pending = id;
        if (busy)
            return;
        UnkAbilityState_l2f9824* cur = current;
        if (!cur || cur->id != id) {
            if (UnkAbilityState_l2f9824* next = FindStateById(states, count, id)) {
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
static_assert(__builtin_offsetof(UnkAbilityMachine_l2f9824, pending) == 0xa4, "layout");

struct UnkAbility_l2f9824 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void vf_0x20();
    virtual void vf_0x28();
    virtual void vf_0x30();
    virtual void vf_0x38();
    virtual void vf_0x40();
    virtual void vf_0x48();
    virtual void vf_0x50();
    virtual void vf_0x58();
    virtual void vf_0x60();
    virtual void vf_0x68();
    virtual void vf_0x70();
    virtual void vf_0x78();
    virtual void vf_0x80();
    virtual void vf_0x88();
    virtual void vf_0x90();
    virtual void vf_0x98();
    virtual void vf_0xa0(bool value);
    virtual void vf_0xa8();
    virtual bool vf_0xb0();
    virtual void vf_0xb8();
    virtual void vf_0xc0();
    virtual void vf_0xc8();
    virtual void vf_0xd0();
    virtual void vf_0xd8();
    virtual void vf_0xe0();
    virtual void vf_0xe8();
    virtual void vf_0xf0();
    virtual void vf_0xf8();
    virtual void vf_0x100();
    virtual void vf_0x108();
    virtual void vf_0x110();
    virtual void vf_0x118();
    virtual void vf_0x120();
    virtual void vf_0x128();
    virtual void vf_0x130();
    virtual void vf_0x138();
    virtual void vf_0x140();
    virtual void vf_0x148();
    virtual void vf_0x150();
    virtual void vf_0x158();
    virtual void vf_0x160();
    virtual void vf_0x168();
    virtual void vf_0x170();
    virtual void vf_0x178();
    virtual void vf_0x180();
    virtual void vf_0x188();
    virtual bool vf_0x190();

    u64 field_0x8;
    UnkAbilityMachine_l2f9824 machine;  // 0x10
};

void fn_71002f9824(UnkAbility_l2f9824* self) {
    if (self->vf_0x190()) {
        if (self->machine.IsIn(3))
            self->machine.RequestState(4);
    } else if (self->machine.State() >= 4) {
        if (self->machine.State() == 6) {
            if (!self->vf_0xb0())
                return;
        } else {
            self->machine.RequestState(3);
        }
        self->vf_0xa0(true);
    }
}
