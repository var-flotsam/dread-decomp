#pragma once

// How a usable component asks its user's movement for the interact state: the parameters built on the stack
// (CSamusInteractMovementState::CParams), the movement's state machine and the request itself.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "../../src/game_s2/UnkSpitSend.h"
#include "base/UnkUpdatedStateMachine.h"
#include "base/reflection/UnkReflCast.h"
#include "game/ActionInsertRequest.h"
#include "game/CAbilityGhostAura.h"
#include "game/CSamusInteractMovementState/CParams.h"
#include "reflected/CSamusInteractMovementState/CParams.h"
#include "types.h"

typedef u64 UnkU64Align4_InteractRequest __attribute__((aligned(4)));

struct UnkInteractParams {
    void** vtable;
    ActionInsertRequest request;  // 0x8
    u32 field_0x38;
    UnkU64Align4_InteractRequest field_0x3c;
    u32 field_0x44;

    // No action, the default time and start, no insert flags and the mask of all timeline layers.
    static ActionInsertRequest DefaultRequest() {
        return ActionInsertRequest(ActionInsertRequest::DefaultTime(), ActionInsertRequest::DefaultStart(),
                                   base::global::timeline::AllLayers().bits);
    }

    UnkInteractParams()
        : vtable(reinterpret_cast<void**>(reinterpret_cast<char*>(g_unk_7101a22cb8) + 0x10)),
          request(DefaultRequest()) {
        field_0x38 = 3;
        field_0x3c = 0;
        field_0x44 = 0;
        vtable = reinterpret_cast<void**>(reinterpret_cast<char*>(g_unk_7101a874c0) + 0x10);
    }

    u32 StateId() { return reinterpret_cast<u32 (*)(UnkInteractParams*)>(vtable[3])(this); }
};
static_assert(sizeof(UnkInteractParams) == 0x48, "layout");

struct UnkInteractMoveState : base::UnkUpdatedState {
    virtual void vf_0x28();
    virtual void Configure(const UnkInteractParams* params);  // 0x30
};

struct UnkInteractMovement {
    u8 pad_0x0[0x2cf8];
    base::UnkUpdatedStateMachine<UnkInteractMoveState, 14, 15> machine;  // 0x2cf8
};
static_assert(__builtin_offsetof(UnkInteractMovement, machine) == 0x2cf8, "layout");

// Gives the state the parameters name its parameters, then asks the movement for it.
static inline void RequestInteract(UnkInteractMovement* movement, UnkInteractParams* params) {
    if (!fn_710009d50c(CSamusInteractMovementState::CParams::refl_GetClass(),
                       CSamusMovementState::CParams::refl_GetClass()))
        return;
    u32 id = params->StateId();
    if (id <= 14) {
        UnkInteractMoveState* state;
        if (movement->machine.Find(id, state))
            state->Configure(params);
    }
    movement->machine.pending = id;
    if (!movement->machine.busy)
        movement->machine.ApplyPending();
}

// The usable component's own machine: eight states, 8 for none.
struct UnkUsableStateMachine : base::UnkUpdatedStateMachine<base::UnkUpdatedState, 7, 8> {
    void Request(u32 id) {
        pending = id;
        if (!busy)
            ApplyPending();
    }
};
