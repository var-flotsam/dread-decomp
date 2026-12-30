#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkFadeRamp.h"
#include "types.h"

// An element of the dictionary at +0x98 of CAudioComponent, which fn_710071e27c walks.
struct UnkElement_710071e27c {
    f32 field_0x0;
    f32 field_0x4;
    UnkFadeRamp ramp;

    UnkElement_710071e27c() : field_0x0(0.0f), field_0x4(1.0f), ramp(1.0f, 1.0f, 0.0f) {}
};
