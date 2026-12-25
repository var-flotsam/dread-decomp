#pragma once

// The target of a turn as the unit 1454 sources see it (src/game/UnkTU1454): the turn limit at +0x0, the matrix
// the turn is applied to at +0x78 and the transform its direction is read from at +0xb8.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.

#include "base/math/Matrix44.h"
#include "types.h"

struct UnkTurnTarget_l983970 {
    f32 field_0x0;
    u8 pad_0x4[0x78 - 0x4];
    base::math::Matrix44 matrix;     // 0x78
    base::math::Matrix44 transform;  // 0xb8
};

// The rotation that turns the target's matrix towards the direction of its transform's matrix, `sign` flipping
// the direction, limited by the grapple tunable when `clamp` is set. Defined in
// src/game/UnkTU1454/UnkTU1454_YawMatrix_l983970.cpp.
base::math::Matrix44 fn_7100983970(UnkTurnTarget_l983970* target, f32 sign, bool clamp);
