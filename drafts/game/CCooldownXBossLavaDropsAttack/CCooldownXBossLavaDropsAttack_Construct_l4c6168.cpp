// CCooldownXBossLavaDropsAttack unit: the attack's constructor. It builds the state machine at +0x68 with
// four states and a listener, registers the states with their callbacks and requests state 1.
// Names and layouts are placeholders.
#include "game/CAbilityGhostAura.h"
#include "game/CCooldownXBossAttack.h"
#include "game/UnkStateMachineFind.h"
#include "types.h"

extern void* g_unk_7101a3e6c0[];  // the attack's vtable
extern void* g_unk_7101a3e878[];  // the machine's vtable
extern void* g_unk_7101a3e7c8[];  // the states' vtable

void fn_71004c92f4();
void fn_71004c92fc();
void fn_71004c9300();
void fn_71004c9304();
void fn_71004c9308();
void fn_71004c930c();
void fn_71004c933c();
void fn_71004c9340();
void fn_71004c9350();
void fn_71004c9354();
void fn_71004c9358();
void fn_71004c935c();

struct UnkDropsMachine_l4c6168;

struct UnkDropsDelegate_l4c6168 {
    void* object;
    void (*function)();
};

struct UnkDropsState_l4c6168;
struct UnkDropsStateVtable_l4c6168 {
    void* unk_0x0[2];
    void (*enter)(UnkDropsState_l4c6168* self, u32 previous_id);  // 0x10
    void (*exit)(UnkDropsState_l4c6168* self, u32 next_id);       // 0x18
};

struct UnkDropsState_l4c6168 {
    void** vtable;
    UnkDropsMachine_l4c6168* machine;
    u32 id;
    u64 field_0x18;
    u64 field_0x20;
    u32 field_0x28;
    u32 field_0x2c;
    UnkDropsDelegate_l4c6168 field_0x30;
    UnkDropsDelegate_l4c6168 field_0x40;
    UnkDropsDelegate_l4c6168 field_0x50;
    UnkDropsDelegate_l4c6168 field_0x60;

    const UnkDropsStateVtable_l4c6168* Vtable() const {
        return reinterpret_cast<const UnkDropsStateVtable_l4c6168*>(vtable);
    }
};
static_assert(sizeof(UnkDropsState_l4c6168) == 0x70, "layout");

struct UnkDropsMachineVtable_l4c6168 {
    void* unk_0x0[4];
    void (*entered)(UnkDropsMachine_l4c6168* self, UnkDropsState_l4c6168* previous,
                    UnkDropsState_l4c6168* next);  // 0x20
    void (*leaving)(UnkDropsMachine_l4c6168* self, UnkDropsState_l4c6168* current,
                    UnkDropsState_l4c6168* next);  // 0x28
};

struct UnkDropsMachine_l4c6168 {
    void** vtable;
    void* owner;
    UnkDropsState_l4c6168* current;
    UnkDropsState_l4c6168* previous;
    u32 count;
    u32 states[0x20];  // UnkDropsState_l4c6168* entries, 4-byte aligned
    u32 pending;
    bool busy;
    bool field_0xa9;

    UnkDropsState_l4c6168** States() { return reinterpret_cast<UnkDropsState_l4c6168**>(states); }
    const UnkDropsMachineVtable_l4c6168* Vtable() const {
        return reinterpret_cast<const UnkDropsMachineVtable_l4c6168*>(vtable);
    }

    // Registers `state` unless one with its id is registered already.
    void Add(UnkDropsState_l4c6168* state) {
        UnkDropsState_l4c6168** begin = States();
        UnkDropsState_l4c6168** end = begin + count;
        for (UnkDropsState_l4c6168** p = begin; p != end; ++p)
            if ((*p)->id == state->id)
                return;
        state->machine = this;
        *end = state;
        ++count;
    }

    UnkDropsState_l4c6168* Find(u32 state_id) { return FindStateById(States(), count, state_id); }

    // Switches to the state `id` now.
    void ChangeState(u32 state_id) {
        if (current && current->id == state_id)
            return;
        UnkDropsState_l4c6168* next = Find(state_id);
        if (!next)
            return;
        if (current) {
            current->Vtable()->exit(current, state_id);
            Vtable()->leaving(this, current, next);
        }
        previous = current;
        current = next;
        next->Vtable()->enter(next, previous ? previous->id : 5);
        Vtable()->entered(this, previous, next);
    }

    void Request(u32 state_id) {
        pending = state_id;
        if (!busy) {
            ChangeState(state_id);
            pending = 5;
        }
    }
};
static_assert(sizeof(UnkDropsMachine_l4c6168) == 0xb0, "layout");

struct UnkDropsListener_l4c6168 {
    void** vtable;
    u64 field_0x8;
    u64 field_0x10;
    u64 field_0x18;
    u64 field_0x20;
};

struct UnkDropsAttack_l4c6168 {
    void** vtable;
    u8 pad_0x8[0x60];
    UnkDropsMachine_l4c6168 machine;  // 0x68
    u64 field_0x118;
    UnkDropsState_l4c6168 states[4];  // 0x120
    u64 field_0x2e0;
    u64 field_0x2e8;
    u64 field_0x2f0;
    u32 field_0x2f8;
    u8 pad_0x2fc[0x24];
    u64 field_0x320;
    UnkDropsListener_l4c6168 listener;  // 0x328
};
static_assert(__builtin_offsetof(UnkDropsAttack_l4c6168, listener) == 0x328, "layout");

static inline void InitState(UnkDropsState_l4c6168* state, u32 id) {
    state->machine = nullptr;
    state->id = id;
    state->field_0x18 = 0;
    state->field_0x20 = 0;
    state->field_0x28 = 2;
    state->field_0x2c = 1;
    state->vtable = g_unk_7101a3e7c8 + 2;
    state->field_0x30 = {nullptr, nullptr};
    state->field_0x40 = {nullptr, nullptr};
    state->field_0x50 = {nullptr, nullptr};
    state->field_0x60 = {nullptr, nullptr};
}

static inline void Bind(UnkDropsAttack_l4c6168* self, UnkDropsState_l4c6168* state, void (*a)(), void (*b)(),
                        void (*c)()) {
    self->machine.Add(state);
    state->field_0x30 = {self, a};
    state->field_0x50 = {self, b};
    state->field_0x40 = {self, c};
}

// CLEANUP(steering): barrier: keeps the read of the machine's count for the first registration
void fn_71004c6168(UnkDropsAttack_l4c6168* self) {
    fn_71004c1894(reinterpret_cast<UnkNode_71004c3590*>(self));
    self->vtable = g_unk_7101a3e6c0 + 2;

    UnkDropsMachine_l4c6168* machine = &self->machine;
    machine->vtable = g_unk_7101a3e878 + 2;
    machine->owner = nullptr;
    machine->current = nullptr;
    machine->previous = nullptr;
    machine->count = 0;
    machine->pending = 5;
    machine->busy = false;
    machine->field_0xa9 = false;

    self->field_0x118 = 0;
    InitState(&self->states[0], 1);
    InitState(&self->states[1], 2);
    InitState(&self->states[2], 3);
    InitState(&self->states[3], 4);
    self->field_0x2e0 = 0;
    self->field_0x2e8 = 0;
    self->field_0x2f0 = 0;
    self->field_0x2f8 = 0;
    self->field_0x320 = 0;
    // The original reads the machine's count back for the first registration.
    asm volatile("" ::: "memory");
    self->listener.vtable = g_unk_7101a22d48 + 2;
    self->listener.field_0x8 = 0;
    self->listener.field_0x10 = 0;
    self->listener.field_0x18 = 0;
    self->listener.field_0x20 = 0;

    machine->owner = self;
    Bind(self, &self->states[0], fn_71004c92f4, fn_71004c92fc, fn_71004c9300);
    Bind(self, &self->states[1], fn_71004c9304, fn_71004c9308, fn_71004c930c);
    Bind(self, &self->states[2], fn_71004c933c, fn_71004c9340, fn_71004c9350);
    Bind(self, &self->states[3], fn_71004c9354, fn_71004c9358, fn_71004c935c);
    machine->Request(1);
}
