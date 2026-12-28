#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

// The sum of the two angles at 0xc8 of the argument's object, in degrees.
struct UnkAngleSource {
    u8 unk_0x0[0xc8];
    f32 field_0xc8;
    f32 field_0xcc;
};
