#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

// A value that moves from its start toward its target over its duration.
struct UnkFade1D {
    f32 current;
    f32 start;
    f32 target;
    f32 duration;
    f32 elapsed;
};
