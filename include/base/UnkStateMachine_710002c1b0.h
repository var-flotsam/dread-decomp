#pragma once

// UnkStateMachine_710002c1b0: one definition for the 2 sources that each wrote it out.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

struct UnkStateMachine_710002c1b0 {
    s32 state;
    s32 last_state;
    u8 unk_0x8[4];
    u32 steps;
    u32 entered_step;
    u8 unk_0x14[0x208];
    u32 field_0x21c;
};
