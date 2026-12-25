#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

struct UnkValues2Memberwise {
    u32 a;
    u32 b;

    UnkValues2Memberwise& operator=(const UnkValues2Memberwise& other) {
        a = other.a;
        b = other.b;
        return *this;
    }
};
