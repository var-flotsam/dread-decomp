#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/Matrix44.h"
#include "types.h"

struct UnkBone_0x98 {
    UnkBone_0x98* parent;
    u8 pad_0x8[0x8];
    const base::math::Matrix44* matrix_0x10;
    base::math::Matrix44 matrix;
    u8 pad_0x58[0x40];
};
