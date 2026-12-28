#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

struct UnkAimInput_c9a818 {
    u8 pad_0x0[0x12a];
    bool fire;        // 0x12a
    f32 fire_amount;  // 0x12c

    bool IsFiring() const { return fire || fire_amount > 0.0f; }
};
