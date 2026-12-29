#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

struct UnkPlainKeys {
    f32 values[1];

    f32 Value(s32 i) const { return values[i]; }
};
