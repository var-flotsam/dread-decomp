// Unit 36 of tools/tu_map.py (see src/base/UnkUnit36.cpp): one step of a state machine whose state
// lives in g_unk_7101a19948. It counts the step, runs the current state's handler from the table
// g_unk_7101a19c50 with the argument, and when the handler moved to another state, notes the step
// it happened on; then it records the state it ran and clears the word at +0x21c.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkStateMachine_710002c1b0.h"
#include "game/UnkTU36.h"
#include "types.h"

struct UnkStateHandler_710002c1b0 {
    const char* name;
    void* (*run)(void* arg);
};

extern UnkStateHandler_710002c1b0 g_unk_7101a19c50[] __attribute__((visibility("hidden")));

void* fn_710002c1b0(void* arg) {
    UnkStateMachine_710002c1b0& machine = g_unk_7101a19948;
    machine.steps++;
    s32 state = machine.state;
    void* result = g_unk_7101a19c50[state].run(arg);
    if (state != machine.state)
        machine.entered_step = machine.steps;
    machine.last_state = state;
    machine.field_0x21c = 0;
    return result;
}
