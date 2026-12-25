// CCooldownXBossLavaDropsAttack's unit (tools/tu_map.py unit 748): the attack's constructor. After the base's it
// builds the state machine at +0x68 with its four states (ids 1 to 4, callbacks bound to the attack) and the
// listener at +0x328, then enters state 1 unless the machine is busy.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/UnkCountedArray.h"
#include "game/CAbilityGhostAura.h"
#include "game/CCooldownXBossAttack.h"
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
struct UnkDropsState_l4c6168;

// A callback with the object it is called on; empty until one is bound.
struct UnkDropsDelegate_l4c6168 {
    void* object;
    void (*function)();

    UnkDropsDelegate_l4c6168() : object(nullptr), function(nullptr) {}
    UnkDropsDelegate_l4c6168(void* object_, void (*function_)()) : object(object_), function(function_) {}
};

struct UnkDropsStateVtable_l4c6168 {
    void (*vf_0x0)();
    void (*vf_0x8)();
    void (*entered)(UnkDropsState_l4c6168* self, u32 previous);
    void (*left)(UnkDropsState_l4c6168* self, u32 next);
};

struct UnkDropsState_l4c6168 {
    const UnkDropsStateVtable_l4c6168* vtable;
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

    // A state with nothing bound to it.
    explicit UnkDropsState_l4c6168(u32 id_)
        : machine(nullptr), id(id_), field_0x18(0), field_0x20(0), field_0x28(2), field_0x2c(1) {
        vtable = reinterpret_cast<const UnkDropsStateVtable_l4c6168*>(&g_unk_7101a3e7c8[2]);
        Unbind();
    }

    void Unbind() {
        field_0x30 = UnkDropsDelegate_l4c6168();
        field_0x40 = UnkDropsDelegate_l4c6168();
        field_0x50 = UnkDropsDelegate_l4c6168();
        field_0x60 = UnkDropsDelegate_l4c6168();
    }
};
static_assert(sizeof(UnkDropsState_l4c6168) == 0x70, "layout");

struct UnkDropsMachineVtable_l4c6168 {
    void (*vf_0x0)();
    void (*vf_0x8)();
    void (*vf_0x10)();
    void (*vf_0x18)();
    void (*entered)(UnkDropsMachine_l4c6168* self, UnkDropsState_l4c6168* previous, UnkDropsState_l4c6168* next);
    void (*leaving)(UnkDropsMachine_l4c6168* self, UnkDropsState_l4c6168* current, UnkDropsState_l4c6168* next);
};

struct UnkDropsMachine_l4c6168 {
    const UnkDropsMachineVtable_l4c6168* vtable;
    void* owner;
    UnkDropsState_l4c6168* current;
    UnkDropsState_l4c6168* previous;
    base::UnkCountedArray<UnkDropsState_l4c6168*, 16> states;
    u32 pending;  // 5: none
    bool busy;
    bool field_0xa9;

    UnkDropsMachine_l4c6168() {
        vtable = reinterpret_cast<const UnkDropsMachineVtable_l4c6168*>(&g_unk_7101a3e878[2]);
        owner = nullptr;
        current = nullptr;
        previous = nullptr;
        states.count = 0;
        pending = 5;
        busy = false;
        field_0xa9 = false;
    }

    // Registers `state` unless one with its id is registered already.
    void Add(UnkDropsState_l4c6168* state) {
        UnkDropsState_l4c6168** end = states.end();
        for (UnkDropsState_l4c6168** p = states.begin(); p != end; ++p)
            if ((*p)->id == state->id)
                return;
        state->machine = this;
        *end = state;
        ++states.count;
    }

    void ChangeState(u32 state_id) {
        if (current && current->id == state_id)
            return;
        UnkDropsState_l4c6168* next = base::FindState(states, state_id);
        if (!next)
            return;
        if (current) {
            current->vtable->left(current, state_id);
            vtable->leaving(this, current, next);
        }
        previous = current;
        current = next;
        u32 previous_id = previous ? previous->id : 5;
        next->vtable->entered(next, previous_id);
        vtable->entered(this, previous, next);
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

// Registers `state` and binds its three callbacks to the attack.
static inline void Bind(UnkDropsAttack_l4c6168* self, UnkDropsState_l4c6168* state, void (*a)(), void (*b)(),
                        void (*c)()) {
    self->machine.Add(state);
    state->field_0x30 = {self, a};
    state->field_0x50 = {self, b};
    state->field_0x40 = {self, c};
}

void fn_71004c6168(UnkDropsAttack_l4c6168* self) {
    fn_71004c1894(reinterpret_cast<UnkNode_71004c3590*>(self));
    self->vtable = g_unk_7101a3e6c0 + 2;

    UnkDropsMachine_l4c6168* machine = new (&self->machine) UnkDropsMachine_l4c6168();
    self->field_0x118 = 0;
    new (&self->states[0]) UnkDropsState_l4c6168(1);
    new (&self->states[1]) UnkDropsState_l4c6168(2);
    new (&self->states[2]) UnkDropsState_l4c6168(3);
    new (&self->states[3]) UnkDropsState_l4c6168(4);
    self->field_0x2e0 = 0;
    self->field_0x2e8 = 0;
    self->field_0x2f0 = 0;
    self->field_0x2f8 = 0;
    self->field_0x320 = 0;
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

    machine->pending = 1;
    if (!machine->busy) {
        machine->ChangeState(1);
        machine->pending = 5;
    }
}
