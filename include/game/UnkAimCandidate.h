#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/CVector.h"
#include "base/math/Matrix44.h"
#include "types.h"

struct UnkAimBlendSpace_b8fb48;
struct UnkAimPose_b8fb48;

struct UnkAimCandidate {
    UnkAimBlendSpace_b8fb48* blend;
    UnkAimPose_b8fb48* pose;
    const u64* boneId;
    const base::math::Matrix44* frame;
    const base::math::CVector2D* target;
};
