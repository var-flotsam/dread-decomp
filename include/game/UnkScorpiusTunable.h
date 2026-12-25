#pragma once

// The Scorpius poisonous gas attack's tunable (g_tunable_char_class_scorpius_poisonous_gas_attack), as its unit's functions read it.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

struct UnkScorpiusTunable_ovb0127 {
    u8 pad_0x0[0x2c];
    f32 attack_time;    // 0x2c
    f32 radius;         // 0x30, the shock wave's length
    f32 growing_time;   // 0x34, the shock wave's +0x130
    f32 time_at_max;    // 0x38, the shock wave's +0x134
    f32 charging_time;  // 0x3c
};
extern UnkScorpiusTunable_ovb0127 g_tunable_char_class_scorpius_poisonous_gas_attack;
