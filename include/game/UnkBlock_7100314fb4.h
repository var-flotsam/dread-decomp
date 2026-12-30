#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/CVector.h"
#include "types.h"

// What fn_7100314fb4 and fn_7100315190 take first: a point, then a pointer to a vector or null.
struct UnkBlock_7100314fb4 {
    f32 x;
    f32 y;
    f32 z;
    u8 pad_0xc[4];
    const base::math::CVector3D* field_0x10;
};
