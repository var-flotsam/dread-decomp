#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/CVector.h"
#include "types.h"

// A block given to fn_710099c920 and fn_710099c364: UnkGrappleParams_b65a6 (game/UnkGrappleParams_b65a6.h) with its
// words as floats.
struct UnkGrappleParams_710099c920 {
    base::math::CVector2D field_0x0;
    f32 field_0x8;
    f32 field_0xc;
    f32 field_0x10;
};
static_assert(sizeof(UnkGrappleParams_710099c920) == 0x14, "UnkGrappleParams_710099c920 layout");
