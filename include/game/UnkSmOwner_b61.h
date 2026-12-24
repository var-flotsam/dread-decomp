#pragma once

// UnkSmOwner_b61: one definition for the 3 sources that each wrote it out.
// Inferred names, layouts and comments are unchecked unless marked.
#include "game/UnkSmMachine_b61.h"
#include "types.h"

template <u32 Offset>
struct UnkSmOwner_b61 {
    u8 pad_0x0[Offset];
    UnkSmMachine_b61 machine;
};
