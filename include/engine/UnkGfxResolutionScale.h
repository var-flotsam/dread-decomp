#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

// The resolution scale (1 docked, 0.8 handheld) for both axes, and the docked state it was set for.
struct UnkGfxResolutionScale {
    f32 x;
    f32 y;
};
