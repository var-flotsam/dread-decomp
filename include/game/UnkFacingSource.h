#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/Vector3.h"

// The component at an actor's +0x218, asked for its facing through slot 0x370.
struct UnkFacingSource {
    void** vtable;

    base::math::Vector3 vf_0x370() {
        return reinterpret_cast<base::math::Vector3 (*)(UnkFacingSource*)>(vtable[0x370 / 8])(this);
    }
};
