#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/StateMachine.h"
#include "types.h"

// Registers `state` unless one with its id is registered already.
inline void UnkAddState(base::StateMachine* machine, base::State* state) {
    base::State** begin = reinterpret_cast<base::State**>(machine->states);
    base::State** end = begin + machine->count;
    for (base::State** p = begin; p != end; ++p)
        if ((*p)->id == state->id)
            return;
    state->machine = machine;
    *end = state;
    ++machine->count;
}
