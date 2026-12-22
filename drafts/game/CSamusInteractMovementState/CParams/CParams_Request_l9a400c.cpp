// CSamusInteractMovementState (unit 1465): when the movement's value at +0x7c is away from zero, asks the
// state machine for the next movement state, with an action that depends on the sign of the value at +0x58.
// Names and layouts are placeholders.
#include "base/UnkCountedArray.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/ActionInsertRequest.h"
#include "game/CAbilityGhostAura.h"
#include "../../../../src/game_s2/UnkSpitSend.h"
#include "types.h"

using base::reflection::CClass;

// A 64-bit word at a 4-byte aligned offset.
typedef u64 UnkU64Align4_l9a400c __attribute__((aligned(4)));

// CSamusMovementState::CParams (vtable g_unk_7101a22cb8), given the vtable of the state it asks for.
struct UnkParams_l9a400c {
    void* vtable;
    ActionInsertRequest request;  // 0x8
    u32 field_0x38;
    UnkU64Align4_l9a400c field_0x3c;
    u32 field_0x44;

    explicit UnkParams_l9a400c(void* state_vtable)
        : vtable(reinterpret_cast<char*>(g_unk_7101a22cb8) + 0x10),
          request(ActionInsertRequest::DefaultTime(), ActionInsertRequest::DefaultStart(),
                  base::global::timeline::AllLayers().bits) {
        field_0x38 = 3;
        field_0x3c = 0;
        field_0x44 = 0;
        vtable = state_vtable;
    }
};
static_assert(sizeof(UnkParams_l9a400c) == 0x48, "layout");

// The params seen through their vtable.
struct UnkEvent_l9a400c {
    virtual const CClass* GetClass();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual u32 GetStateId();
};

struct UnkState_l9a400c {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void OnEnter(u32 previous);
    virtual void OnExit(u32 next);
    virtual void vf_0x20();
    virtual void vf_0x28();
    virtual void SetParams(UnkEvent_l9a400c* params);

    void* machine;
    u32 id;
};

// The state class the machine's array holds.
struct UnkMoveState_l9a400c : UnkState_l9a400c {};

struct UnkMachine_l9a400c {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void OnEntered(UnkState_l9a400c* previous, UnkState_l9a400c* next);
    virtual void OnExited(UnkState_l9a400c* current, UnkState_l9a400c* next);

    void* owner;
    UnkState_l9a400c* current;
    UnkState_l9a400c* previous;
    base::UnkCountedArray<UnkMoveState_l9a400c*, 16> states;  // 0x20
    u32 pending;
    bool busy;

    bool Find(u32 id, UnkMoveState_l9a400c*& out) {
        UnkMoveState_l9a400c* state = base::FindState(states, id);
        if (!state)
            return false;
        out = state;
        return true;
    }

    void SwitchTo(u32 id) {
        if (current && current->id == id)
            return;
        UnkMoveState_l9a400c* next = nullptr;
        bool found = Find(id, next);
        if (!found && id != 0)
            return;
        ChangeState(next, found, id);
    }

    void ChangeState(UnkMoveState_l9a400c* next, bool found, u32 id) {
        UnkState_l9a400c* state = next;
        if (current) {
            current->OnExit(id);
            OnExited(current, state);
        }
        previous = current;
        current = next;
        if (!found)
            return;
        next->OnEnter(previous ? previous->id : 15);
        OnEntered(previous, state);
    }

};

// Hands the matching state its params, if they are movement params, and requests that state.
static inline void RequestState(UnkMachine_l9a400c* machine, UnkEvent_l9a400c* params) {
        if (!fn_710009d50c(params->GetClass(), fn_71009b0304()))
            return;
        u32 id = params->GetStateId();
        if (id < 15) {
            UnkMoveState_l9a400c* state;
            if (machine->Find(id, state))
                state->SetParams(params);
        }
        machine->pending = id;
        if (machine->busy)
            return;
        if (machine->pending < 15) {
            machine->SwitchTo(machine->pending);
            machine->pending = 15;
        }
    }
static_assert(__builtin_offsetof(UnkMachine_l9a400c, busy) == 0xa8, "layout");

struct UnkMovement_l9a400c {
    u8 pad_0x0[0x58];
    f32 field_0x58;
    u8 pad_0x5c[0x7c - 0x5c];
    f32 field_0x7c;
};

struct UnkInteractState_l9a400c {
    void* vtable;
    UnkMachine_l9a400c* machine;  // 0x8
    u8 pad_0x10[0x28];
    UnkMovement_l9a400c* movement;  // 0x38
};

// The request that inserts the action `id` with the default time and start.
static inline ActionInsertRequest MoveRequest_l9a400c(s64 id) {
    return ActionInsertRequest(id, ActionInsertRequest::DefaultTime(), ActionInsertRequest::DefaultStart(), 0,
                               base::global::timeline::AllLayers().bits);
}

void fn_71009a400c(UnkInteractState_l9a400c* self) {
    f32 value = self->movement->field_0x7c;
    // Nothing to do while the value is within 0.001 of zero.
    if (value + 0.001f >= 0.0f && value - 0.001f <= 0.0f)
        return;
    UnkParams_l9a400c params(reinterpret_cast<char*>(g_unk_7101a22d18) + 0x10);
    if (self->movement->field_0x58 > 0.0f)
        params.request = MoveRequest_l9a400c(0xb983e7b418df08c0);
    else
        params.request = MoveRequest_l9a400c(0xac84166680d35ac4);
    RequestState(self->machine, reinterpret_cast<UnkEvent_l9a400c*>(&params));
}
