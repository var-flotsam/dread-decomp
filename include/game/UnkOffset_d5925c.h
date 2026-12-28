#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"
#include "base/math/CVector.h"

// The sweep offset as the pair test takes it: a copy of the caller's, passed by value (in memory: its
// copy is user-written).
struct UnkOffset_d5925c {
    f32 x, y;
    explicit UnkOffset_d5925c(const base::math::CVector2D& v) : x(v.x), y(v.y) {}
    UnkOffset_d5925c(const UnkOffset_d5925c& o) : x(o.x), y(o.y) {}
};
