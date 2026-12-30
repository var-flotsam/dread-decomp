#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

// A word with a user-written copy.
struct UnkWord_b49 {
    u32 value;
    UnkWord_b49(const UnkWord_b49& other) : value(other.value) {}
};
