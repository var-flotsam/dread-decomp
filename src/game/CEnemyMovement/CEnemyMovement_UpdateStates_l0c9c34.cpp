// CEnemyMovement unit: updates the movement's state machine (+0x838; states 0 to 4, none 5). Applies a pending
// state change, then updates the current state and applies the changes it asks for, at most ten times.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkUpdatedStateMachine.h"
#include "types.h"

struct UnkMovementStateMachine_i;

typedef base::UnkUpdatedStateMachine<base::UnkUpdatedMovementState, 4, 5> UnkMovementStates_l0c9c34;

void fn_71010c9c34(UnkMovementStateMachine_i* self, f32 dt) {
    UnkMovementStates_l0c9c34* machine = reinterpret_cast<UnkMovementStates_l0c9c34*>(self);
    machine->busy = true;
    machine->ApplyPending();
    bool done = false;
    for (u32 repeats = 0; !done && machine->current;)
        done = !machine->UpdateCurrent(dt) || repeats++ > machine->kLastRepeat;
    machine->busy = false;
}
