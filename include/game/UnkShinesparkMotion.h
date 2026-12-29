#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/Vector3.h"
#include "types.h"

struct UnkShinesparkMotion {
    u8 pad_0x0[0x14];
    base::math::Vector3 velocity;
    u8 pad_0x20[0x30];
    f32 field_0x50;
};
