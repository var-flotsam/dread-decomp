#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/Vector3.h"

extern void* g_unk_7101a25b60[];

// A point target (CAIGotoPointNavigationState::SPointTarget's layout), built from the point.
// game/UnkRawPointTarget.h is the same object without a constructor.
struct UnkPointTarget {
    void** vtable;
    base::math::Vector3 point;

    explicit UnkPointTarget(const base::math::Vector3& p) : vtable(g_unk_7101a25b60 + 2), point(p) {}
};
static_assert(sizeof(UnkPointTarget) == 0x18, "UnkPointTarget layout");
