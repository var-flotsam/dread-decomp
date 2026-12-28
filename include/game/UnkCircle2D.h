#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

// A circle at the origin with the radius of the shape at +0xa8.
// A circle: its centre and radius.
// A circle (type 2).
struct UnkCircle2D {
    f32 x, y;
    f32 radius;
};
