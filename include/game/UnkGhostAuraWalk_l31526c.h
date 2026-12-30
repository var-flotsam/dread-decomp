#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "base/math/UnkSegment2D.h"
#include "types.h"

// The walk so far: its length, the points reached and a normal for each.
// UnkSideWalk_l315658 (game/UnkSideWalk_l315658.h) has the same layout.
struct UnkGhostAuraWalk_l31526c {
    f32 length;
    base::global::CRntVector<UnkVec2Result> points;
    base::global::CRntVector<UnkVec2Result> normals;
};
static_assert(__builtin_offsetof(UnkGhostAuraWalk_l31526c, normals) == 0x30, "UnkGhostAuraWalk_l31526c layout");
