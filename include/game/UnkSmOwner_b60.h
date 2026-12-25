#pragma once

// UnkSmOwner_b60: one definition for the 2 sources that each wrote it out.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkSmMachine_b60.h"
#include "types.h"

template <u32 Offset>
struct UnkSmOwner_b60 {
    u8 pad_0x0[Offset];
    UnkSmMachine_b60 machine;
};
