#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

// A plain word, and two words and a value, copied piece by piece.
struct UnkWord {
    u64 value;

    UnkWord(const UnkWord& other) { value = other.value; }
};
