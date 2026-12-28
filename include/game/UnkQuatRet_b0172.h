#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

struct UnkQuatRet_b0172 {
    f32 x, y, z, w;
    UnkQuatRet_b0172() : x(0.0f), y(0.0f), z(0.0f), w(0.0f) {}
    UnkQuatRet_b0172(const UnkQuatRet_b0172& o) : x(o.x), y(o.y), z(o.z), w(o.w) {}
};
