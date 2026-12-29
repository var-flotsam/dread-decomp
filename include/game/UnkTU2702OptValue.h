#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

// A value with a flag saying whether it is set.
struct UnkTU2702OptValue {
    u32 value;
    bool has = false;

    void Set(u32 v) {
        value = v;
        has = true;
    }
};
