// Inferred names, layouts and comments are unchecked unless marked.
#pragma once

#include "types.h"

// A fade colour (the same definition as src/game/UnkScreenFade.cpp's).
struct UnkFadeColor {
    f32 r;
    f32 g;
    f32 b;
    f32 a;

    UnkFadeColor(f32 r_, f32 g_, f32 b_, f32 a_) : r(r_), g(g_), b(b_), a(a_) {}
};
