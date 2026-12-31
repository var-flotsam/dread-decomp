// CSamusAirMovementState's unit (tools/tu_map.py unit 1455): hands a movement state's parameters to the state they are
// for and changes to that state unless the machine is busy.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkUpdatedStateMachine.h"
#include "base/reflection/CClass.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/UnkTU1455.h"
#include "types.h"

// A movement state's parameters (a CSamusMovementState::CParams).
struct UnkMovementParams_l98ae04 {
    virtual const base::reflection::CClass* vf_0x0() const;
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual u32 vf_0x18() const;  // the id of the state they are for
};

struct UnkMovementState_l98ae04 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10(s32 previous);  // entered
    virtual void vf_0x18(s32 next);      // left
    virtual void vf_0x20();
    virtual void vf_0x28();
    virtual void vf_0x30(UnkMovementParams_l98ae04* params);  // takes its parameters
    u64 field_0x8;
    u32 id;
};

const u32 kLastMovementState_l98ae04 = 14;
const u32 kNoMovementState_l98ae04 = 15;

typedef base::UnkUpdatedStateMachine<UnkMovementState_l98ae04, kLastMovementState_l98ae04, kNoMovementState_l98ae04>
    UnkMovementMachine_l98ae04;

void fn_710098ae04(UnkAirTarget_B71a6* target, UnkAirRequest_B71a6* request) {
    auto* machine = reinterpret_cast<UnkMovementMachine_l98ae04*>(target);
    auto* params = reinterpret_cast<UnkMovementParams_l98ae04*>(request);
    if (!fn_710009d50c(params->vf_0x0(), fn_71009b0304()))
        return;
    u32 id = params->vf_0x18();
    if (id <= kLastMovementState_l98ae04) {
        if (UnkMovementState_l98ae04* state = base::FindState(machine->states, id))
            state->vf_0x30(params);
    }
    machine->pending = id;
    if (!machine->busy && machine->pending <= kLastMovementState_l98ae04) {
        machine->SwitchState(machine->pending);
        machine->pending = kNoMovementState_l98ae04;
    }
}
