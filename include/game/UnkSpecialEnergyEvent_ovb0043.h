#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

// What the energy listeners receive: the energy, its maximum and a flag.
struct UnkSpecialEnergyEvent_ovb0043 {
    f32 energy;
    f32 max;
    bool field_0x8;
};
