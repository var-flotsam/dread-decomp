// Inferred names, layouts and comments are unchecked unless marked.
#pragma once

#include "types.h"

// A colour (its copy constructor makes it passed through memory).
struct UnkTrailColor_ovb0137 {
    f32 r, g, b, a;
    UnkTrailColor_ovb0137(f32 r_, f32 g_, f32 b_, f32 a_) : r(r_), g(g_), b(b_), a(a_) {}
    UnkTrailColor_ovb0137(const UnkTrailColor_ovb0137& o) : r(o.r), g(o.g), b(o.b), a(o.a) {}
};
