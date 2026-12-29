#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/CVector.h"
#include "types.h"

// The record a target's words hold, as far as the AddTarget functions read it.
struct UnkTargetPlace {
    u32 field_0x0;
    base::math::CVector3D position;  // 0x4
};
