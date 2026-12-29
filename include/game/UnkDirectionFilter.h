#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/Vector3.h"
#include "types.h"

// A direction filter for the sides of the navigation mesh (fn_71006f379c).
struct UnkDirectionFilter {
    s32 mode;       // 2: compare with `direction`; otherwise with the up axis
    f32 threshold;  // -1 or below accepts every segment
    base::math::Vector3 direction;
    u32 field_0x14;

    UnkDirectionFilter(s32 mode_, f32 threshold_, const base::math::Vector3& direction_)
        : mode(mode_), threshold(threshold_), direction(direction_) {}
    UnkDirectionFilter* Get() { return this; }
};
