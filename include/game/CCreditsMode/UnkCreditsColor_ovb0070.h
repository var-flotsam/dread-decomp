#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/CCreditsMode/UnkCreditsRgb_ovb0070.h"
#include "types.h"

struct UnkCreditsColor_ovb0070 {
    UnkCreditsRgb_ovb0070 rgb;
    f32 a;
    UnkCreditsColor_ovb0070(UnkCreditsRgb_ovb0070 rgb_, f32 a_) : rgb(rgb_), a(a_) {}
    UnkCreditsColor_ovb0070(f32 r, f32 g, f32 b, f32 a_) : rgb{r, g, b}, a(a_) {}
};
