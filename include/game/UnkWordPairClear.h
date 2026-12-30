#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkWordPair.h"

// Zeroes both words of a pair.
static inline void ClearWordPair(UnkWordPair* pair) {
    pair->a = 0;
    pair->b = 0;
}
