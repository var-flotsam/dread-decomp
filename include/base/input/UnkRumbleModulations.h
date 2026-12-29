#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

struct UnkRumbleModulation {
    f32 amplitude_low;
    f32 frequency_low;
    f32 amplitude_high;
    f32 frequency_high;
};

struct UnkRumbleModulations {
    u8 pad_0x0[0xd0];
    UnkRumbleModulation modulation[2];  // 0xd0
};
