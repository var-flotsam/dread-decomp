// Unit 2594 (tools/tu_map.py): updates a small state machine (states 0 to 8, none 9). Applies a pending state
// change, then updates the current state and applies the changes it asks for, at most ten times.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkUpdatedStateMachine.h"
#include "types.h"

typedef base::UnkUpdatedStateMachine<base::UnkUpdatedState, 8, 9> UnkStates_lf12c90;

void fn_7100f12c90(UnkStates_lf12c90* self, f32 dt) {
    self->busy = true;
    self->ApplyPending();
    bool done = false;
    for (u32 repeats = 0; !done && self->current;)
        done = !self->UpdateCurrent(dt) || repeats++ > self->kLastRepeat;
    self->busy = false;
}
