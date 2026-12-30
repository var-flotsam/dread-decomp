#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkActor.h"
#include "types.h"

// CPoisonFlyDiveAttack (reflected/CPoisonFlyDiveAttack.h, whose own members are padding there), by the members
// CPoisonFlyDiveAttack_SetState and fn_710063302c use.
struct UnkPoisonFlyDiveAttack_710063302c {
    u8 pad_0x0[0x8];
    UnkActor* owner;
    u8 pad_0x10[0x48 - 0x10];
    u32 field_0x48;
    u32 field_0x4c;
    u32 field_0x50;
    u32 state;  // 0x54
};
