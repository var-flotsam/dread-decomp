#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkActor.h"
#include "types.h"

struct UnkZeroLaserTunable_b47;

struct UnkZeroLaserAttack_b47 {
    u8 pad_0x0[0x8];
    UnkActor* owner;                    // 0x8
    u8 pad_0x10[0x40];
    UnkZeroLaserTunable_b47* tunable;   // 0x50
    f32 field_0x58;                     // 0x58
    u8 pad_0x5c[0x34];
    u32 field_0x90;                     // 0x90
};
