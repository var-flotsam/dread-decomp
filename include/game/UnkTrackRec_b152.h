#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

// What a CCharClass*Track record holds past its header: two floats.
struct UnkTrackRec_b152 {
    u8 pad_0x0[0x18];
    f32 field_0x18;
    f32 field_0x1c;
};
