#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

struct UnkCreditsRgb_ovb0070 {
    f32 r, g, b;
    // Copied component by component.
    void Set(const UnkCreditsRgb_ovb0070& o) {
        r = o.r;
        g = o.g;
        b = o.b;
    }
};
