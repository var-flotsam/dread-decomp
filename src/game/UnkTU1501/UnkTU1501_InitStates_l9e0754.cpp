// CSamusMovement's unit: sets up the movement's state machine: gives each of its fourteen states what it works on and
// adds it once, by id, then enters state 2 unless the machine is busy.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkCountedArray.h"
#include "types.h"

struct UnkSamusMovementTuning;

struct UnkMoveMachine_l9e0754;
struct UnkMoveOwner_l9e0754;

struct UnkMoveContext_l9e0754 {
    void* field_0x0;
    UnkMoveOwner_l9e0754* movement;
    UnkSamusMovementTuning* tuning;
};

struct UnkMoveState_l9e0754 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void Enter(s32 previous_id);
    virtual void Exit(s32 next_id);

    UnkMoveMachine_l9e0754* machine;
    s32 id;
    u8 pad_0x14[0x30 - 0x14];
    UnkMoveContext_l9e0754 context;  // 0x30
};
static_assert(sizeof(UnkMoveState_l9e0754) == 0x48, "layout");

// The states a machine holds: their number, with their pointers right behind it.
struct UnkMoveStateCount_l9e0754 {
    u32 count;

    UnkMoveState_l9e0754** begin() { return reinterpret_cast<UnkMoveState_l9e0754**>(this + 1); }
    UnkMoveState_l9e0754** end() { return begin() + count; }
};

struct UnkMoveStates_l9e0754 : UnkMoveStateCount_l9e0754 {
    u8 storage[16 * sizeof(UnkMoveState_l9e0754*)];
};

struct UnkMoveMachine_l9e0754 {
    static const s32 kNone = 0xf;

    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void OnEnter(UnkMoveState_l9e0754* previous, UnkMoveState_l9e0754* next);
    virtual void OnExit(UnkMoveState_l9e0754* current, UnkMoveState_l9e0754* next);

    void* owner;
    UnkMoveState_l9e0754* current;
    UnkMoveState_l9e0754* previous;
    UnkMoveStates_l9e0754 states;
    s32 pending;
    bool busy;

    void Add(UnkMoveState_l9e0754* state) {
        UnkMoveState_l9e0754** end = states.end();
        for (UnkMoveState_l9e0754** p = states.begin(); p != end; ++p)
            if ((*p)->id == state->id)
                return;
        state->machine = this;
        *end = state;
        ++states.count;
    }

    UnkMoveState_l9e0754* Find(s32 id) {
        UnkMoveState_l9e0754** slot;
        return base::FindStateSlot(reinterpret_cast<u8*>(states.begin()), states.count, id, slot) ? *slot : nullptr;
    }

    void Change(s32 id) {
        UnkMoveState_l9e0754* cur = current;
        if (cur && cur->id == id)
            return;
        UnkMoveState_l9e0754* next = Find(id);
        if (!next)
            return;
        if (cur) {
            cur->Exit(id);
            OnExit(current, next);
        }
        previous = current;
        current = next;
        next->Enter(previous ? previous->id : kNone);
        OnEnter(previous, next);
    }

    void Request(s32 id) {
        pending = id;
        if (busy)
            return;
        Change(id);
        pending = kNone;
    }
};
static_assert(sizeof(UnkMoveMachine_l9e0754) == 0xb0, "layout");

struct UnkMoveOwner_l9e0754 {
    u8 pad_0x0[0x30];
    void* field_0x30;
    u8 pad_0x38[0x2cf8 - 0x38];
    UnkMoveMachine_l9e0754 machine;      // 0x2cf8
    UnkMoveState_l9e0754 state_0x2da8;
    u8 pad_0x2df0[0x2fc8 - 0x2df0];
    UnkMoveState_l9e0754 state_0x2fc8;
    u8 pad_0x3010[0x3170 - 0x3010];
    UnkMoveState_l9e0754 state_0x3170;
    u8 pad_0x31b8[0x3420 - 0x31b8];
    UnkMoveState_l9e0754 state_0x3420;
    u8 pad_0x3468[0x35d0 - 0x3468];
    UnkMoveState_l9e0754 state_0x35d0;
    u8 pad_0x3618[0x4188 - 0x3618];
    UnkMoveState_l9e0754 state_0x4188;
    u8 pad_0x41d0[0x4370 - 0x41d0];
    UnkMoveState_l9e0754 state_0x4370;
    u8 pad_0x43b8[0x44f8 - 0x43b8];
    UnkMoveState_l9e0754 state_0x44f8;
    u8 pad_0x4540[0x4688 - 0x4540];
    UnkMoveState_l9e0754 state_0x4688;
    u8 pad_0x46d0[0x4810 - 0x46d0];
    UnkMoveState_l9e0754 state_0x4810;
    u8 pad_0x4858[0x4998 - 0x4858];
    UnkMoveState_l9e0754 state_0x4998;
    u8 pad_0x49e0[0x4b20 - 0x49e0];
    UnkMoveState_l9e0754 state_0x4b20;
    u8 pad_0x4b68[0x4ca8 - 0x4b68];
    UnkMoveState_l9e0754 state_0x4ca8;
    u8 pad_0x4cf0[0x4ff0 - 0x4cf0];
    UnkMoveState_l9e0754 state_0x4ff0;
    u8 pad_0x5038[0x5458 - 0x5038];
    UnkSamusMovementTuning* tuning;  // 0x5458

    void AddState(UnkMoveState_l9e0754& state) {
        state.context = {field_0x30, this, tuning};
        machine.Add(&state);
    }
};
static_assert(__builtin_offsetof(UnkMoveOwner_l9e0754, state_0x2da8) == 0x2da8, "layout");
static_assert(__builtin_offsetof(UnkMoveOwner_l9e0754, tuning) == 0x5458, "layout");

void fn_71009e0754(UnkMoveOwner_l9e0754* self) {
    self->machine.owner = self;
    self->AddState(self->state_0x2da8);
    self->AddState(self->state_0x2fc8);
    self->AddState(self->state_0x3170);
    self->AddState(self->state_0x3420);
    self->AddState(self->state_0x35d0);
    self->AddState(self->state_0x4188);
    self->AddState(self->state_0x4370);
    self->AddState(self->state_0x44f8);
    self->AddState(self->state_0x4688);
    self->AddState(self->state_0x4810);
    self->AddState(self->state_0x4998);
    self->AddState(self->state_0x4b20);
    self->AddState(self->state_0x4ca8);
    self->AddState(self->state_0x4ff0);
    self->machine.Request(2);
}
