// Unit 437 (CAimComponent): asks for the next aim state and, when it differs from the current one, moves the
// state machine there; a move to state 3 is followed by a forced second pick that also resets the gun.
// Names and layouts are placeholders.
#include "base/RefCounted.h"
#include "game/CGunComponent.h"
#include "game/UnkStateMachineFind.h"
#include "types.h"

struct UnkAimState_l347540 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10(s32 previous);  // entered
    virtual void vf_0x18(s32 next);      // left
    u64 field_0x8;
    s32 id;
};

// The states are only 4-aligned after the count.
typedef UnkAimState_l347540* __attribute__((aligned(4))) UnkAimStatePtr_l347540;

struct UnkAimMachine_l347540 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void vf_0x20(UnkAimState_l347540* previous, UnkAimState_l347540* next);  // after entering
    virtual void vf_0x28(UnkAimState_l347540* current, UnkAimState_l347540* next);   // after leaving

    u64 field_0x8;
    UnkAimState_l347540* current;
    UnkAimState_l347540* previous;
    u32 count;
    UnkAimStatePtr_l347540 states[16];
    s32 pending;
    bool busy;

    static const s32 kNoState = 5;

    s32 CurrentId() const { return current ? current->id : kNoState; }

    UnkAimState_l347540* FindState(s32 id) { return FindStateById(states, count, id); }

};
static_assert(__builtin_offsetof(UnkAimMachine_l347540, pending) == 0xa4, "layout");

static void RequestState(UnkAimMachine_l347540* machine, s32 id) {
    const s32 kNoState = UnkAimMachine_l347540::kNoState;
    machine->pending = id;
    if (machine->busy || static_cast<u32>(id) >= static_cast<u32>(kNoState))
        return;
    UnkAimState_l347540* cur = machine->current;
    if (!cur || cur->id != id) {
        UnkAimState_l347540* next = machine->FindState(id);
        if (!next && id != 0) {
            machine->pending = kNoState;
            return;
        }
        if (cur) {
            cur->vf_0x18(id);
            machine->vf_0x28(machine->current, next);
        }
        machine->previous = machine->current;
        machine->current = next;
        if (next) {
            UnkAimState_l347540* previous = machine->previous;
            next->vf_0x10(previous ? previous->id : kNoState);
            machine->vf_0x20(previous, next);
        }
    }
    machine->pending = kNoState;
}

struct UnkGun_l347540 {
    u8 pad_0x0[0x130];
    bool field_0x130;
};

struct UnkAimOwner_l347540 {
    u8 pad_0x0[0x2a8];
    UnkGun_l347540* gun;
};

struct UnkAim_l347540 {
    u8 pad_0x0[0x30];
    UnkAimOwner_l347540* owner;
    u8 pad_0x38[0x40 - 0x38];
    UnkAimMachine_l347540 machine;
    u8 pad_0xf0[0x680 - 0xf0];
    base::RefCounted* field_0x680;
};
static_assert(__builtin_offsetof(UnkAim_l347540, field_0x680) == 0x680, "layout");

s32 fn_7100345820(UnkAim_l347540* self, s32 current, bool forced);

bool fn_7100347540(UnkAim_l347540* self) {
    bool changed = false;
    bool forced = false;
    s32 from = self->machine.CurrentId();
    for (;;) {
        s32 next = fn_7100345820(self, from, forced);
        if (next == 0 || next == UnkAimMachine_l347540::kNoState)
            return changed;
        if (next == self->machine.CurrentId())
            return changed;
        if (forced) {
            if (self->owner->gun) {
                fn_710083ec2c(self->owner->gun);
                self->owner->gun->field_0x130 = false;
            }
            if (base::RefCounted* ref = self->field_0x680) {
                if (--ref->ref_count == 0)
                    ref->Delete();
                self->field_0x680 = nullptr;
            }
        }
        RequestState(&self->machine, next);
        changed = true;
        // Entering state 3 picks once more, forced.
        if (forced || next != 3)
            return true;
        forced = true;
        from = next;
    }
}
