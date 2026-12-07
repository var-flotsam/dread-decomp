// CAbilitySpeedBooster's unit (tools/tu_map.py): the ability's constructor. After CAbility's it clears the
// boost fields, builds the boost state machine (+0x3a8) with its three states (ids 1 to 3, callbacks bound to
// the ability) and the slot at +0x5a8, then enters state 1 unless the machine is busy. Names and layouts are placeholders.
#include "game/CAbility.h"
#include "game/CAbilitySpeedBooster.h"
#include "game/UnkStateMachineFind.h"
#include "game/UnkTU39.h"
#include "types.h"

struct UnkGhostAuraBase_b0040;
struct UnkMoveSlot_0xb0;
struct UnkSpeedBooster_A2_b69;

void CAbilitySpeedBooster_TryActivate(UnkSpeedBooster_A2_b69* self);
void fn_710033f6f8();
void fn_710033f790();
void fn_710033f794();
void fn_710033f798();
void fn_710033f79c();
void fn_710033f7a0();
void fn_710033f7a4();
void fn_710033f81c();
void fn_710033f820();
void fn_710033f824();
void fn_710033f828();

extern char g_unk_7101a23970[];  // the states' vtable

struct UnkBoostMachine_l33b2e8;
struct UnkBoostState_l33b2e8;

struct UnkBoostDelegate_l33b2e8 {
    void* object;
    void (*function)();
};

struct UnkBoostStateVtable_l33b2e8 {
    void (*vf_0x0)();
    void (*vf_0x8)();
    void (*entered)(UnkBoostState_l33b2e8* self, u32 previous);
    void (*left)(UnkBoostState_l33b2e8* self, u32 next);
};

struct UnkBoostState_l33b2e8 {
    const UnkBoostStateVtable_l33b2e8* vtable;
    UnkBoostMachine_l33b2e8* machine;
    u32 id;
    u64 field_0x18;
    u64 field_0x20;
    u32 field_0x28;
    u32 field_0x2c;
    UnkBoostDelegate_l33b2e8 field_0x30;
    UnkBoostDelegate_l33b2e8 field_0x40;
    UnkBoostDelegate_l33b2e8 field_0x50;
    UnkBoostDelegate_l33b2e8 field_0x60;
};
static_assert(sizeof(UnkBoostState_l33b2e8) == 0x70, "layout");

static inline void InitState(UnkBoostState_l33b2e8* state, u32 id) {
    state->machine = nullptr;
    state->id = id;
    state->field_0x18 = 0;
    state->field_0x20 = 0;
    state->field_0x28 = 2;
    state->field_0x2c = 1;
    state->vtable = reinterpret_cast<const UnkBoostStateVtable_l33b2e8*>(g_unk_7101a23970 + 0x10);
    state->field_0x30 = {nullptr, nullptr};
    state->field_0x40 = {nullptr, nullptr};
    state->field_0x50 = {nullptr, nullptr};
    state->field_0x60 = {nullptr, nullptr};
}

struct UnkBoostMachineVtable_l33b2e8 {
    void (*vf_0x0)();
    void (*vf_0x8)();
    void (*vf_0x10)();
    void (*vf_0x18)();
    void (*entered)(UnkBoostMachine_l33b2e8* self, UnkBoostState_l33b2e8* previous, UnkBoostState_l33b2e8* next);
    void (*leaving)(UnkBoostMachine_l33b2e8* self, UnkBoostState_l33b2e8* current, UnkBoostState_l33b2e8* next);
};

struct UnkBoostMachine_l33b2e8 {
    const UnkBoostMachineVtable_l33b2e8* vtable;
    void* owner;
    UnkBoostState_l33b2e8* current;
    UnkBoostState_l33b2e8* previous;
    u32 count;
    u32 states[0x20];  // UnkBoostState_l33b2e8* entries, 4-byte aligned
    u32 pending;
    bool busy;
    bool field_0xa9;

    UnkBoostState_l33b2e8** States() { return reinterpret_cast<UnkBoostState_l33b2e8**>(states); }

    // Registers `state` unless one with its id is registered already.
    void Add(UnkBoostState_l33b2e8* state) {
        UnkBoostState_l33b2e8** begin = States();
        UnkBoostState_l33b2e8** end = begin + count;
        for (UnkBoostState_l33b2e8** p = begin; p != end; ++p)
            if ((*p)->id == state->id)
                return;
        state->machine = this;
        *end = state;
        ++count;
    }

    void ChangeState(u32 state_id) {
        if (current && current->id == state_id)
            return;
        UnkBoostState_l33b2e8* next = FindStateById(States(), count, state_id);
        if (!next)
            return;
        if (current) {
            current->vtable->left(current, state_id);
            vtable->leaving(this, current, next);
        }
        previous = current;
        current = next;
        u32 previous_id = previous ? previous->id : 4;
        next->vtable->entered(next, previous_id);
        vtable->entered(this, previous, next);
    }
};
static_assert(sizeof(UnkBoostMachine_l33b2e8) == 0xb0, "layout");

struct UnkSpeedBooster_l33b2e8 {
    char* vtable;
    u8 pad_0x8[0x390 - 0x8];
    f32 phase;     // 0x390
    bool active;   // 0x394
    f32 charge;    // 0x398
    u32 field_0x39c;
    bool facing;    // 0x3a0
    bool starting;  // 0x3a1
    bool field_0x3a2;
    bool field_0x3a3;
    u32 field_0x3a4;
    UnkBoostMachine_l33b2e8 machine;  // 0x3a8
    UnkBoostState_l33b2e8 states[3];  // 0x458
    u8 slot[0xb0];                    // 0x5a8
};
static_assert(__builtin_offsetof(UnkSpeedBooster_l33b2e8, machine) == 0x3a8, "layout");
static_assert(__builtin_offsetof(UnkSpeedBooster_l33b2e8, states) == 0x458, "layout");
static_assert(__builtin_offsetof(UnkSpeedBooster_l33b2e8, slot) == 0x5a8, "layout");

// Registers `state` and binds its four callbacks to the ability.
static inline void Bind(UnkSpeedBooster_l33b2e8* self, UnkBoostState_l33b2e8* state, void (*a)(), void (*b)(),
                        void (*c)(), void (*d)()) {
    self->machine.Add(state);
    state->field_0x30 = {self, a};
    state->field_0x50 = {self, b};
    state->field_0x60 = {self, c};
    state->field_0x40 = {self, d};
}

void fn_710033b2e8(UnkSpeedBooster_l33b2e8* self) {
    fn_71002f8414(reinterpret_cast<UnkGhostAuraBase_b0040*>(self));
    self->vtable = g_unk_7101a23798 + 0x10;
    self->phase = 0.0f;
    self->active = false;
    self->charge = 0.0f;
    self->field_0x39c = 0;
    self->facing = false;
    self->starting = false;
    self->field_0x3a2 = false;
    self->field_0x3a3 = false;
    self->field_0x3a4 = 0;

    UnkBoostMachine_l33b2e8* machine = &self->machine;
    machine->vtable = reinterpret_cast<const UnkBoostMachineVtable_l33b2e8*>(g_unk_7101a23a20 + 0x10);
    machine->owner = nullptr;
    machine->current = nullptr;
    machine->previous = nullptr;
    machine->count = 0;
    machine->pending = 4;
    machine->busy = false;
    machine->field_0xa9 = false;

    InitState(&self->states[0], 1);
    InitState(&self->states[1], 2);
    InitState(&self->states[2], 3);
    fn_71000309ac(reinterpret_cast<UnkMoveSlot_0xb0*>(self->slot));

    machine->owner = self;
    Bind(self, &self->states[0], fn_710033f6f8, reinterpret_cast<void (*)()>(CAbilitySpeedBooster_TryActivate),
         fn_710033f790, fn_710033f794);
    Bind(self, &self->states[1], fn_710033f798, fn_710033f79c, fn_710033f7a0, fn_710033f7a4);
    Bind(self, &self->states[2], fn_710033f81c, fn_710033f820, fn_710033f824, fn_710033f828);

    machine->pending = 1;
    if (!machine->busy) {
        machine->ChangeState(1);
        machine->pending = 4;
    }
}
