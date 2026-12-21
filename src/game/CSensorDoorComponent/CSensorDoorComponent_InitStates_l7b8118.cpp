// CSensorDoorComponent's unit: sets up the door's state machine at +0x58, registering its two states once by id
// and binding their callbacks to the component, then asks for state 2 and enters it unless the machine is locked.
// Names and layouts are placeholders.
#include "game/UnkStateMachineFind.h"
#include "types.h"

void fn_71007b9524();
void fn_71007b9528();
void fn_71007b952c();
void fn_71007b9530();
void fn_71007b9534();
void fn_71007b9538();

struct UnkDoorMachine_l7b8118;

struct UnkDoorDelegate_l7b8118 {
    void* object;
    void (*function)();
};

struct UnkDoorState_l7b8118 {
    void** vtable;
    UnkDoorMachine_l7b8118* machine;
    u32 id;
    u8 pad_0x14[0x30 - 0x14];
    UnkDoorDelegate_l7b8118 field_0x30;
    UnkDoorDelegate_l7b8118 field_0x40;
    UnkDoorDelegate_l7b8118 field_0x50;
    u8 pad_0x60[0x70 - 0x60];

    void Enter(u32 previous_id) {
        reinterpret_cast<void (*)(UnkDoorState_l7b8118*, u32)>(vtable[0x10 / 8])(this, previous_id);
    }
    void Leave(u32 next_id) {
        reinterpret_cast<void (*)(UnkDoorState_l7b8118*, u32)>(vtable[0x18 / 8])(this, next_id);
    }
};
static_assert(sizeof(UnkDoorState_l7b8118) == 0x70, "layout");

static const u32 kNoState_l7b8118 = 0x7fffffff;

struct UnkDoorMachine_l7b8118 {
    void** vtable;
    void* owner;
    UnkDoorState_l7b8118* current;
    UnkDoorState_l7b8118* previous;
    u32 count;
    u32 states[0x20];  // UnkDoorState_l7b8118* entries, 4-byte aligned
    UnkDoorState_l7b8118** States() { return reinterpret_cast<UnkDoorState_l7b8118**>(states); }
    u32 requested;  // 0xa4
    bool locked;    // 0xa8
    u8 pad_0xa9[0xb0 - 0xa9];

    void OnEntered(UnkDoorState_l7b8118* from, UnkDoorState_l7b8118* to) {
        reinterpret_cast<void (*)(UnkDoorMachine_l7b8118*, UnkDoorState_l7b8118*, UnkDoorState_l7b8118*)>(
            vtable[0x20 / 8])(this, from, to);
    }
    void OnLeaving(UnkDoorState_l7b8118* from, UnkDoorState_l7b8118* to) {
        reinterpret_cast<void (*)(UnkDoorMachine_l7b8118*, UnkDoorState_l7b8118*, UnkDoorState_l7b8118*)>(
            vtable[0x28 / 8])(this, from, to);
    }

    // Registers `state` unless one with its id is registered already.
    void Add(UnkDoorState_l7b8118* state) {
        UnkDoorState_l7b8118** begin = States();
        UnkDoorState_l7b8118** end = begin + count;
        for (UnkDoorState_l7b8118** p = begin; p != end; ++p)
            if ((*p)->id == state->id)
                return;
        state->machine = this;
        *end = state;
        ++count;
    }

    UnkDoorState_l7b8118* Find(u32 id) {
        return FindStateById(States(), count, id);
    }

    // Leaves the current state for the one with `id`, unless it is current already.
    void ChangeTo(u32 id) {
        if (current && current->id == id)
            return;
        UnkDoorState_l7b8118* next = Find(id);
        if (!next)
            return;
        if (current) {
            current->Leave(id);
            OnLeaving(current, next);
        }
        previous = current;
        current = next;
        next->Enter(previous ? previous->id : kNoState_l7b8118);
        OnEntered(previous, next);
    }

    // Asks for the state with `id` and, unless the machine is locked, enters it now.
    void Request(u32 id) {
        requested = id;
        if (locked)
            return;
        ChangeTo(id);
        requested = kNoState_l7b8118;
    }
};
static_assert(sizeof(UnkDoorMachine_l7b8118) == 0xb0, "layout");

struct UnkSensorDoor_l7b8118 {
    u8 pad_0x0[0x58];
    UnkDoorMachine_l7b8118 machine;  // 0x58
    UnkDoorState_l7b8118 states[2];  // 0x108
};
static_assert(__builtin_offsetof(UnkSensorDoor_l7b8118, states) == 0x108, "layout");

void fn_71007b8118(UnkSensorDoor_l7b8118* self) {
    self->machine.owner = self;

    UnkDoorState_l7b8118* state = &self->states[0];
    self->machine.Add(state);
    state->field_0x30 = {self, fn_71007b9524};
    state->field_0x50 = {self, fn_71007b9528};
    state->field_0x40 = {self, fn_71007b952c};

    state = &self->states[1];
    self->machine.Add(state);
    state->field_0x30 = {self, fn_71007b9530};
    state->field_0x50 = {self, fn_71007b9534};
    state->field_0x40 = {self, fn_71007b9538};

    self->machine.Request(2);
}
