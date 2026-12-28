#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

struct UnkCreateScene_l15439c;

struct UnkCreateOwner_l15439c {
    u8 pad_0x0[0x1b5];
    bool blocked;  // 0x1b5
    u8 pad_0x1b6[0x72];
    UnkCreateScene_l15439c* scene_holder;  // 0x228
};
