// CSamusImpactMovementState (unit 1464): after the base update, unless the movement holds the state,
// hands the air state (id 1) its params and switches the state machine to it.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CAbilityGhostAura.h"
#include "game/CSamusMovementState/Update.h"
#include "game/UnkStateMachine_710091ec2c.h"
#include "game/UnkStateParams.h"
#include "game/UnkTU1730.h"
#include "reflected/CSamusAirMovementState/CParams.h"
#include "types.h"

struct UnkMovement_l9a378c;
struct UnkMovementVtable_l9a378c {
    void* pad_0x0[0x3b0 / 8];
    bool (*vf_0x3b0)(UnkMovement_l9a378c* self);
};

struct UnkMovement_l9a378c {
    UnkMovementVtable_l9a378c* vtable;
};

struct UnkImpactState_l9a378c {
    void* vtable;
    UnkStateMachine_710091ec2c* machine;  // 0x8
    u8 pad_0x10[0x28];
    UnkMovement_l9a378c* movement;  // 0x38
};

// Hands the air state (id 1) its params and requests it, if the air params are movement params.
static inline void RequestAir(UnkStateMachine_710091ec2c* machine, UnkStateParams* params) {
    if (!fn_710009d50c(CSamusAirMovementState::CParams::refl_GetClass(), fn_71009b0304()))
        return;
    if (base::State* state = base::FindState(machine->states, 1))
        state->SetArgument(params);
    machine->Request(1, 15);
}

void fn_71009a378c(void* object, void* arg) {
    UnkImpactState_l9a378c* self = static_cast<UnkImpactState_l9a378c*>(object);
    fn_71009b0d24(object, arg);
    if (self->movement->vtable->vf_0x3b0(self->movement))
        return;
    UnkStateParams params(g_unk_7101a22ce8 + 0x10);
    RequestAir(self->machine, &params);
}
