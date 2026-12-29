#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/Matrix44.h"
#include "types.h"

struct UnkBoneArray;

struct UnkBoneArrayHolder {
    u8 pad_0x0[0x80];
    UnkBoneArray* bones;
    base::math::Matrix44 matrix;
};
