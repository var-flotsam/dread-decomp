#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

struct UnkRinkaEntry_ruc {
    u8 pad_0x0[0x30];
    u64 field_0x30;  // an effect name's hash
};
