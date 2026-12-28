#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

struct UnkActivationOwner_ovb0044;

struct UnkActivationAction_ovb0044 {
    u8 pad_0x0[0x18];
    UnkActivationOwner_ovb0044* owner;  // 0x18
};
