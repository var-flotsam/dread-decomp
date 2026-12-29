#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

// A typed value sent with an animation action: a 4-byte payload and its kind (1: float).
struct UnkSentFloat {
    f32 value;
    u32 kind;
};
