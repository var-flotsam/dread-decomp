#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/Vector3.h"

struct UnkOptVec3_l5a5b98 {
    base::math::Vector3 value;
    bool has;

    void Clear() {
        value.x = 0.0f;
        value.y = 0.0f;
        value.z = 0.0f;
        has = false;
    }
};
