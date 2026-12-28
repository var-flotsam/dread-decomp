#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"
#include "game/UnkActor.h"

struct UnkVec3_ovb0102 {
    f32 x, y, z;
};

struct UnkEnergyWaveAttack_ovb0102 {
    void** vtable;
    UnkActor* owner;  // +0x8
    u8 pad_0x10[0x20];
    UnkVec3_ovb0102 dir;  // +0x30
};
