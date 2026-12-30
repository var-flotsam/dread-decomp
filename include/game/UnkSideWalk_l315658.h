#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "base/math/UnkSegment2D.h"
#include "types.h"

// The walk so far: its length, the points reached and a normal for each.
// UnkGhostAuraWalk_l31526c (game/UnkGhostAuraWalk_l31526c.h) has the same layout.
struct UnkSideWalk_l315658 {
    f32 length;
    u8 pad_0x4[0x4];
    base::global::CRntVector<UnkVec2Result> points;   // 0x8
    base::global::CRntVector<UnkVec2Result> normals;  // 0x30
};
