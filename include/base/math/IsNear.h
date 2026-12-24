// Inferred names, layouts and comments are unchecked unless marked.
#pragma once

#include "types.h"

// Whether `a` lies within 0.001 of `b` (inlined in fn_7100125c64 and fn_710080d4a0). The name is inferred.
inline bool IsNear(f32 a, f32 b) {
    return a - 0.001f <= b && a + 0.001f >= b;
}
