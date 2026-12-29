#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/CVector.h"

// A point target (CAIGotoPointNavigationState::SPointTarget's layout); its user stores the vtable,
// g_unk_7101a25b60 + 2. game/UnkPointTarget.h is the same object with a constructor.
struct UnkRawPointTarget {
    void** vtable;
    base::math::CVector3D point;
};
static_assert(sizeof(UnkRawPointTarget) == 0x18, "UnkRawPointTarget layout");
