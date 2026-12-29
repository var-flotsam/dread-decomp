#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

struct UnkStandMovement_ovb0103;
struct UnkStandOwner_ovb0103;

struct UnkStandState_ovb0103 {
    u8 pad_0x0[0x30];
    UnkStandOwner_ovb0103* owner;  // 0x30
    UnkStandMovement_ovb0103* movement;  // 0x38
    u8 pad_0x40[0x194 - 0x40];
    f32 field_0x194;
    u8 pad_0x198[0x1a0 - 0x198];
    f32 field_0x1a0;
};
