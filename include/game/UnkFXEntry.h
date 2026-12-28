#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

struct UnkFXObject;

struct UnkFXEntry {
    u8 pad_0x0[0x158];
    UnkFXObject* object;  // 0x158
};
