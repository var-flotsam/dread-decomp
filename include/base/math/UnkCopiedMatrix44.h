#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/Matrix44.h"

// A matrix that is copied one word at a time. UnkMatrixArg_l1d54e0 (game/UnkMatrixArg_l1d54e0.h) copies its Matrix44
// member the same way.
struct UnkCopiedMatrix44 : base::math::Matrix44 {
    UnkCopiedMatrix44(const base::math::Matrix44& other) { base::math::CopyMatrix(this, other); }
    UnkCopiedMatrix44(const UnkCopiedMatrix44& other) { base::math::CopyMatrix(this, other); }
};
