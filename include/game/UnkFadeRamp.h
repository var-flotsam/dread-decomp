#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

// A ramp from one value to another over a duration, and the time spent on it so far.
struct UnkFadeRamp {
    f32 from;
    f32 to;
    f32 duration;
    f32 elapsed;

    UnkFadeRamp(f32 from, f32 to, f32 duration) : from(from), to(to), duration(duration), elapsed(0.0f) {}
};
