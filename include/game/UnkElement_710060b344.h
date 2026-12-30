#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "base/math/CVector.h"
#include "types.h"

// An element of the array at +0x14870 of CNailongAIComponent: its id, its position relative to the owner and its
// direction on the plane.
struct UnkElement_710060b344 {
    base::global::CStrId id;
    base::math::CVector2D offset;  // 0x8
    base::math::CVector2D dir;     // 0x10
};
