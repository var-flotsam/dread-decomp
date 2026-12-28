#pragma once

// The side search's result as the functions of behaviortree::CSabotoruIsFarFromCornerCondition's unit hold it.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/CVector.h"
#include "types.h"

struct UnkSabotoruSearchOut_l675d54 {
    base::math::CVector2D a;
    base::math::CVector2D b;
    f32 distance;

    UnkSabotoruSearchOut_l675d54() : a{0.0f, 0.0f}, b{0.0f, 0.0f}, distance(-1.0f) {}
};
static_assert(sizeof(UnkSabotoruSearchOut_l675d54) == 0x14, "UnkSabotoruSearchOut_l675d54 layout");
