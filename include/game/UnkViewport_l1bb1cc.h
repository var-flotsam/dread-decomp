#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/Vector3.h"
#include "types.h"

struct UnkViewport_l1bb1cc {
    s32 x;
    s32 y;
    u32 width;
    u32 height;

    // The pixel of a point in clip space (y grows upwards there, downwards here).
    void ToPixel(const base::math::Vector3& clip, s32* out_x, s32* out_y) const {
        *out_x = x + (s32)((clip.x + 1.0f) * width * 0.5f);
        *out_y = y + (s32)((1.0f - clip.y) * height * 0.5f);
    }
};
