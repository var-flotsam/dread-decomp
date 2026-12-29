#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

// A vector copied component by component.
struct UnkProbeVec_l9488d8 {
    f32 x, y, z;

    UnkProbeVec_l9488d8(f32 x_, f32 y_, f32 z_) : x(x_), y(y_), z(z_) {}
    UnkProbeVec_l9488d8(const UnkProbeVec_l9488d8& o) : x(o.x), y(o.y), z(o.z) {}
};
