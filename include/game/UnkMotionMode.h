#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

struct UnkMotionMode {
    u32 bits;

    explicit UnkMotionMode(u32 b) : bits(b) {}
    UnkMotionMode(const UnkMotionMode& other) : bits(other.bits) {}
};
