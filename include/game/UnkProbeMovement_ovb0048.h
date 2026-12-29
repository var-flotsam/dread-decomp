#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

struct UnkProbeOwner_ovb0048;

struct UnkProbeMovement_ovb0048 {
    u8 pad_0x0[0x30];
    UnkProbeOwner_ovb0048* owner;  // 0x30
};
