#pragma once

// A matrix handed over by value (fn_71001c6960, fn_71001c6fa0 and fn_71001c75e0, which bound a light's shape, take
// the view and projection so): its copy is made word by word.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/Matrix44.h"
#include "game/UnkMat4f.h"

struct UnkMatrixArg_l1d54e0 {
    base::math::Matrix44 matrix;

    UnkMatrixArg_l1d54e0(const base::math::Matrix44& m) { base::math::CopyMatrix(&matrix, m); }
    UnkMatrixArg_l1d54e0(const UnkMatrixArg_l1d54e0& o) { base::math::CopyMatrix(&matrix, o.matrix); }
    const UnkMat4f* Get() const { return reinterpret_cast<const UnkMat4f*>(&matrix); }
};
