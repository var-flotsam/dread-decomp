// Unit 2594 (tools/tu_map.py): starts the eight-state machine of a context. Stamps the start time, hands every
// state its inputs, registers the states with the machine (on its first start), lets each state initialise,
// then requests state 5 (last state 8, "none" 9).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkCountedArray.h"
#include "base/UnkNoArg.h"
#include "game/UnkTU0.h"
#include "types.h"

struct UnkFrameClock_lf12504 {
    u8 pad_0x0[0x2c];
    f32 time;  // 0x2c
};

struct UnkSmMachine_lf12504;

struct UnkSmState_lf12504 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10(s32 previous);  // entered
    virtual void vf_0x18(s32 next);      // left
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
    virtual void vf_0x78(void* input);
    virtual void vf_0x80();
    virtual void vf_0x88();
    virtual void vf_0x90();  // initialise

    UnkSmMachine_lf12504* machine;  // 0x8
    u32 id;                         // 0x10
    u8 pad_0x14[0x68 - 0x14];
    void* field_0x68;
};
static_assert(__builtin_offsetof(UnkSmState_lf12504, field_0x68) == 0x68, "layout");

struct UnkSmMachine_lf12504 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void vf_0x20(UnkSmState_lf12504* previous, UnkSmState_lf12504* next);
    virtual void vf_0x28(UnkSmState_lf12504* current, UnkSmState_lf12504* next);

    void* user;  // 0x8
    UnkSmState_lf12504* current;
    UnkSmState_lf12504* previous;
    base::UnkCountedArray<UnkSmState_lf12504*, 16> states;  // 0x20
    u32 pending;                                            // 0xa4
    bool busy;

    // Adds the state unless one with its id is there.
    void Add(UnkSmState_lf12504* state) {
        for (UnkSmState_lf12504 **it = states.begin(), **end = states.end(); it != end; ++it) {
            if ((*it)->id == state->id)
                return;
        }
        state->machine = this;
        const u32 count = states.count;
        states.begin()[count] = state;
        states.count = count + 1;
    }

    void Switch(u32 id) {
        if (!current || current->id != id) {
            if (UnkSmState_lf12504* next = base::FindState(states, id)) {
                if (current) {
                    current->vf_0x18(id);
                    vf_0x28(current, next);
                }
                previous = current;
                current = next;
                next->vf_0x10(previous ? previous->id : 9);
                vf_0x20(previous, next);
            }
        }
        pending = 9;
    }

    void Request(u32 id) {
        pending = id;
        if (!busy)
            Switch(id);
    }
};
static_assert(__builtin_offsetof(UnkSmMachine_lf12504, pending) == 0xa4, "layout");

struct UnkSmContext_lf12504 {
    UnkSmMachine_lf12504* machine;
    UnkSmState_lf12504* states[8];
    f32 start_time;  // 0x48
    bool field_0x4c;

    void SetInputs(u32 index, void* input, void* data) {
        states[index]->vf_0x78(input);
        states[index]->field_0x68 = data;
    }
};

struct UnkPoolEntry_lf11e48;

void fn_7100f12504(UnkNoArg, UnkPoolEntry_lf11e48* entry, void* user, void* input, void* data) {
    UnkSmContext_lf12504* context = reinterpret_cast<UnkSmContext_lf12504*>(entry);
    context->start_time = reinterpret_cast<const UnkFrameClock_lf12504*>(g_unk_7101d47328)->time;
    context->field_0x4c = false;

    context->SetInputs(0, input, data);
    context->SetInputs(1, input, data);
    context->SetInputs(2, input, data);
    context->SetInputs(3, input, data);
    context->SetInputs(4, input, data);
    context->SetInputs(5, input, data);
    context->SetInputs(6, input, data);
    context->SetInputs(7, input, data);

    if (context->machine->states.count == 0) {
        context->machine->Add(context->states[0]);
        context->machine->Add(context->states[1]);
        context->machine->Add(context->states[2]);
        context->machine->Add(context->states[3]);
        context->machine->Add(context->states[4]);
        context->machine->Add(context->states[5]);
        context->machine->Add(context->states[6]);
        context->machine->Add(context->states[7]);
    }

    context->states[0]->vf_0x90();
    context->states[1]->vf_0x90();
    context->states[2]->vf_0x90();
    context->states[3]->vf_0x90();
    context->states[4]->vf_0x90();
    context->states[5]->vf_0x90();
    context->states[6]->vf_0x90();
    context->states[7]->vf_0x90();

    context->machine->user = user;
    context->machine->Request(5);
}
