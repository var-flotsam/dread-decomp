// CCentralUnitCannonAIComponent's unit: if the state machine is in one of states 2 to 5, requests state 6; returns
// whether it is on its way there or was in state 1 or 6 already.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/StateMachine.h"
#include "game/UnkStateMachine_71003fc1e4.h"
#include "types.h"

struct UnkCannonAI_l3fc1e4 {
    u8 pad_0x0[0x14978];
    UnkStateMachine_71003fc1e4 machine;
};
static_assert(__builtin_offsetof(UnkCannonAI_l3fc1e4, machine) == 0x14978, "layout");

// CLEANUP(steering): empty barrier: FindState's, the states' address added to the component, not the machine
bool fn_71003fc1e4(void* component) {
    UnkCannonAI_l3fc1e4* self = static_cast<UnkCannonAI_l3fc1e4*>(component);
    base::State* cur = self->machine.current;
    if (!cur)
        return false;
    switch (cur->id) {
    default:
        return false;
    case 1:
    case 6:
        return true;
    case 2:
    case 3:
    case 4:
    case 5:
        self->machine.RequestState(6);
        return true;
    }
}
