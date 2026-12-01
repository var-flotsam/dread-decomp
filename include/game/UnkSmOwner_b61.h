#pragma once

// UnkSmOwner_b61: one definition for the 3 sources that each wrote it out. Name and layout are placeholders.
#include "game/UnkSmMachine_b61.h"
#include "types.h"

template <u32 Offset>
struct UnkSmOwner_b61 {
    u8 pad_0x0[Offset];
    UnkSmMachine_b61 machine;
};
