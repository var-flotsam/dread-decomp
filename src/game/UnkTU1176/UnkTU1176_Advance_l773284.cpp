// Unit 1176 (near CCentralUnitComponent): when the event's key is the unit's (+0x538) and the unit's state
// machine (+0x30) is in state 3, asks it for state 2 (none is 8). Names and layouts are placeholders.
#include "game/UnkStateMachineFind.h"
#include "types.h"

struct UnkCentralUnit;

struct UnkUnitState_l773284 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10(s32 previous);  // entered
    virtual void vf_0x18(s32 next);      // left
    u64 field_0x8;
    s32 id;
};
typedef UnkUnitState_l773284* __attribute__((aligned(4))) UnkUnitStatePtr_l773284;

struct UnkUnitMachine_l773284 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void vf_0x20(UnkUnitState_l773284* previous, UnkUnitState_l773284* next);
    virtual void vf_0x28(UnkUnitState_l773284* current, UnkUnitState_l773284* next);
    u64 field_0x8;
    UnkUnitState_l773284* current;
    UnkUnitState_l773284* previous;
    u32 count;
    UnkUnitStatePtr_l773284 states[16];
    s32 pending;
    bool busy;
};

struct UnkUnit_l773284 {
    u8 pad_0x0[0x30];
    UnkUnitMachine_l773284 machine;
    u8 pad_0xe0[0x538 - 0xe0];
    void* key;  // the object whose events this unit answers
};
static_assert(__builtin_offsetof(UnkUnitMachine_l773284, pending) == 0xa4, "layout");
static_assert(__builtin_offsetof(UnkUnit_l773284, key) == 0x538, "layout");

// Switches from `current` to state `id` and clears the pending id.
static inline void SwitchState_l773284(UnkUnitMachine_l773284* self, s32 id, UnkUnitState_l773284* current) {
    if (!current || current->id != id) {
        if (UnkUnitState_l773284* next = FindStateById(self->states, self->count, id)) {
            if (current) {
                current->vf_0x18(id);
                self->vf_0x28(self->current, next);
            }
            self->previous = self->current;
            self->current = next;
            next->vf_0x10(self->previous ? self->previous->id : 8);
            self->vf_0x20(self->previous, next);
        }
    }
    self->pending = 8;
}

// Asks for state `id` unless the machine is in it already; switches now unless the machine is busy.
static inline void RequestState_l773284(UnkUnitMachine_l773284* self, s32 id) {
    UnkUnitState_l773284* current = self->current;
    if (current && current->id == id)
        return;
    self->pending = id;
    if (self->busy)
        return;
    SwitchState_l773284(self, id, current);
}

// The current state's id, or 8 when there is none.
static inline s32 CurrentStateId_l773284(const UnkUnitMachine_l773284* self) {
    return self->current ? self->current->id : 8;
}

void fn_7100773284(UnkCentralUnit* unit, void* a, void* b, void* c, void* d, bool e) {
    auto* self = reinterpret_cast<UnkUnit_l773284*>(unit);
    if (*static_cast<void**>(a) != self->key)
        return;
    if (CurrentStateId_l773284(&self->machine) == 3)
        RequestState_l773284(&self->machine, 2);
}
