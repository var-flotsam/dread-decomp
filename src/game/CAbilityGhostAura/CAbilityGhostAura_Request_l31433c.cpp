// CAbilityGhostAura's unit: given a movement state's parameters, hands them to the state they name and asks the
// movement state machine (+0x2cf8) to switch to it.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkCountedArray.h"
#include "base/UnkUpdatedStateMachine.h"
#include "base/reflection/CClass.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CAbilityGhostAura.h"
#include "types.h"

// A movement state's parameters (a CSamusMovementState::CParams).
struct UnkMovementParams_l31433c {
    virtual const base::reflection::CClass* vf_0x0() const;
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual u32 vf_0x18() const;  // the id of the state they are for
};

struct UnkMovementState_l31433c {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10(s32 previous);  // entered
    virtual void vf_0x18(s32 next);      // left
    virtual void vf_0x20();
    virtual void vf_0x28();
    virtual void vf_0x30(UnkMovementParams_l31433c* params);  // takes its parameters
    u64 field_0x8;
    u32 id;
};

const u32 kLastMovementState_l31433c = 14;
const u32 kNoMovementState_l31433c = 15;

typedef base::UnkUpdatedStateMachine<UnkMovementState_l31433c, kLastMovementState_l31433c, kNoMovementState_l31433c>
    UnkMovementMachine_l31433c;

// Hands the parameters to the state they are for and changes to that state unless the machine is busy.
static inline void RequestState(UnkMovementMachine_l31433c* machine, u32 id, UnkMovementParams_l31433c* params) {
    if (id <= kLastMovementState_l31433c) {
        if (UnkMovementState_l31433c* state = base::FindState(machine->states, id))
            state->vf_0x30(params);
    }
    machine->pending = id;
    if (!machine->busy && machine->pending <= kLastMovementState_l31433c) {
        machine->SwitchState(machine->pending);
        machine->pending = kNoMovementState_l31433c;
    }
}

struct UnkMovementOwner_l31433c {
    u8 pad_0x0[0x2cf8];
    UnkMovementMachine_l31433c movement;
};
static_assert(__builtin_offsetof(UnkMovementOwner_l31433c, movement.pending) == 0x2d9c, "layout");

void fn_710031433c(UnkAccessTarget_la70e48* target, void* params) {
    auto* request = static_cast<UnkMovementParams_l31433c*>(params);
    if (!fn_710009d50c(request->vf_0x0(), fn_71009b0304()))
        return;
    u32 id = request->vf_0x18();
    auto* owner = reinterpret_cast<UnkMovementOwner_l31433c*>(target);
    RequestState(&owner->movement, id, request);
}
