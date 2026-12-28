#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

struct UnkQuetzoaOwner_l646760;

struct UnkQuetzoaFollowInPath_l646760 {
    u8 pad_0x0[0x18];
    UnkQuetzoaOwner_l646760* owner;  // 0x18
    u8 pad_0x20[0xc];
    f32 distance;  // 0x2c
    f32 facing;    // 0x30
    bool arrived;  // 0x34
};
