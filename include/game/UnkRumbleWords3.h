#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

struct UnkRumbleWords3 {
    u32 x, y, z;
    UnkRumbleWords3& operator=(const UnkRumbleWords3& o) {
        x = o.x;
        y = o.y;
        z = o.z;
        return *this;
    }
};
