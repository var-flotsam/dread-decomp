#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

struct UnkRumbleWord {
    u64 value;
    UnkRumbleWord& operator=(const UnkRumbleWord& o) {
        value = o.value;
        return *this;
    }
};
