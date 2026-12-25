// CCharClassMushroomPlatformComponent's unit: updates the platform's small state machine (states 0 to 4). Applies
// a pending state change, then updates the current state and applies the changes it asks for, at most ten times.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkUpdatedStateMachine.h"
#include "types.h"

struct UnkSmMachine_ov110 {
    u8 data[0xb0];
};

typedef base::UnkUpdatedStateMachine<base::UnkUpdatedState, 4, 0x7fffffff> UnkPlatformStates_l88af9c;
static_assert(sizeof(UnkPlatformStates_l88af9c) == sizeof(UnkSmMachine_ov110), "layout");

void fn_710088af9c(UnkSmMachine_ov110* self, f32 dt) {
    UnkPlatformStates_l88af9c* machine = reinterpret_cast<UnkPlatformStates_l88af9c*>(self);
    machine->busy = true;
    machine->ApplyPending();
    bool done = false;
    for (u32 repeats = 0; !done && machine->current;)
        done = !machine->UpdateCurrent(dt) || repeats++ > machine->kLastRepeat;
    machine->busy = false;
}
