#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkUltimateGrabOwner_ovb0130.h"
#include "types.h"

struct UnkUltimateGrab_ovb0130 {
    u8 pad_0x0[0x8];
    UnkUltimateGrabOwner_ovb0130* owner;
    u8 pad_0x10[0x6d0 - 0x10];
    f32 field_0x6d0;
};
