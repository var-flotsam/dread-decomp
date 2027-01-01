#pragma once

// CAbilityComponent: functions and globals of this translation unit that other files use (tools/tu_map.py unit 428,
// 0x71002facc0-0x71002fd4b0). One declaration per symbol: include this instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

struct UnkEnergyWaveTunables_ovb22 {
    u8 pad_0x0[0x34];
    f32 field_0x34;
    u8 pad_0x38[0x8];
    bool field_0x40;
    u8 pad_0x41[0x7];
    f32 field_0x48;
    f32 field_0x4c;
    f32 field_0x50;
    bool field_0x54;
};
extern UnkEnergyWaveTunables_ovb22 g_tunable_ability_component;
