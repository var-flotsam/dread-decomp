#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/UnkScaleTolerance.h"
#include "types.h"

// Two floats compared within the tolerance g_unk_7101647774.
struct UnkApproxVec2 {
    f32 x, y;

    bool operator==(const UnkApproxVec2& o) const {
        return x - g_unk_7101647774 <= o.x && x + g_unk_7101647774 >= o.x && y - g_unk_7101647774 <= o.y &&
               y + g_unk_7101647774 >= o.y;
    }
};
