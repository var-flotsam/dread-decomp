// CSamusInteractMovementState::CParams unit (tools/tu_map.py, unit 1465): once the movement's sideways speed (+0x7c)
// is away from zero, asks the state machine for the ground state with the action for the side the movement faces
// (+0x58).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkUpdatedStateMachine.h"
#include "base/global/timeline/TLayers.h"
#include "base/math/Vector3.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/ActionInsertRequest.h"
#include "game/CAbilityGhostAura.h"
#include "types.h"

using base::math::Vector3;
using base::reflection::CClass;

// The request that inserts the action `id` with the default time and start.
static inline ActionInsertRequest MoveRequest_l9a400c(s64 id) {
    return ActionInsertRequest(id, ActionInsertRequest::DefaultTime(), ActionInsertRequest::DefaultStart(), 0,
                               base::global::timeline::AllLayers().bits);
}

// CSamusMovementState::CParams (vtable g_unk_7101a22cb8), then the vtable of the class built on it.
struct UnkParams_l9a400c {
    void* vtable;
    ActionInsertRequest request;  // 0x8
    u32 field_0x38;
    Vector3 field_0x3c;

    explicit UnkParams_l9a400c(void* derived_vtable)
        : vtable(&g_unk_7101a22cb8[2]),
          request(ActionInsertRequest::DefaultTime(), ActionInsertRequest::DefaultStart(),
                  base::global::timeline::AllLayers().bits),
          field_0x38(3),
          field_0x3c(0.0f, 0.0f, 0.0f) {
        vtable = derived_vtable;
    }
};
static_assert(sizeof(UnkParams_l9a400c) == 0x48, "layout");

// The params seen through their vtable.
struct UnkParamsBase_l9a400c {
    virtual const CClass* GetClass();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual u32 GetStateId();
};

struct UnkState_l9a400c {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10(s32 previous);  // entered
    virtual void vf_0x18(s32 next);      // left
    virtual void vf_0x20();
    virtual void vf_0x28();
    virtual void SetParams(UnkParamsBase_l9a400c* params);

    void* machine;
    u32 id;  // 0x10
};

typedef base::UnkUpdatedStateMachine<UnkState_l9a400c, 14, 15> UnkMachine_l9a400c;

// Hands the matching state its params, when they are movement params, and changes to that state unless busy.
static inline void RequestState(UnkMachine_l9a400c* machine, UnkParamsBase_l9a400c* params) {
    if (!fn_710009d50c(params->GetClass(), fn_71009b0304()))
        return;
    u32 id = params->GetStateId();
    if (id <= 14) {
        if (UnkState_l9a400c* state = base::FindState(machine->states, id))
            state->SetParams(params);
    }
    machine->pending = id;
    if (!machine->busy && machine->pending <= 14) {
        machine->SwitchState(machine->pending);
        machine->pending = 15;
    }
}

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

void fn_71009a400c(UnkInteractState_l9a400c* self) {
    f32 speed = self->movement->field_0x7c;
    // Nothing to do while the speed is within 0.001 of zero.
    if (speed + 0.001f >= 0.0f && speed - 0.001f <= 0.0f)
        return;
    UnkParams_l9a400c params(&g_unk_7101a22d18[2]);
    if (self->movement->field_0x58 > 0.0f)
        params.request = MoveRequest_l9a400c(0xb983e7b418df08c0);
    else
        params.request = MoveRequest_l9a400c(0xac84166680d35ac4);
    RequestState(self->machine, reinterpret_cast<UnkParamsBase_l9a400c*>(&params));
}
