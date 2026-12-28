#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

struct UnkPlasmaRayOwner_ovb0126;
struct UnkPlasmaRayTarget_ovb0126;

struct UnkPlasmaRayAttack_ovb0126 {
    u8 pad_0x0[0x8];
    UnkPlasmaRayOwner_ovb0126* owner;
    u8 pad_0x10[0x18];
    UnkPlasmaRayTarget_ovb0126* target;  // 0x28
    u32 state;  // 0x30
    u8 pad_0x34[0xa8 - 0x34];
    u32 field_0xa8;
};
