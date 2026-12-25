// CEnemyMovement unit: updates a small state machine (states 0 to 6). Applies a pending state change, then
// updates the current state and applies the changes it asks for, at most ten times.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkUpdatedStateMachine.h"
#include "types.h"

typedef base::UnkUpdatedStateMachine<base::UnkUpdatedState, 6, 0x7fffffff> UnkMovementStates_l0ce104;

void fn_71010ce104(UnkMovementStates_l0ce104* self, f32 dt) {
    self->busy = true;
    self->ApplyPending();
    bool done = false;
    for (u32 repeats = 0; !done && self->current;)
        done = !self->UpdateCurrent(dt) || repeats++ > self->kLastRepeat;
    self->busy = false;
}
