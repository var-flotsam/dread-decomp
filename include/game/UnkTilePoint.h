#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

// An outline: its points (fn_7100118b94 appends one), a z, flags, its bounds and a word; the
// outline set copies it (0x48 bytes).
struct UnkTilePoint {
    f32 x, y, z;
};
