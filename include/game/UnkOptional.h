#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

// A value and whether there is one.
template <typename T>
struct UnkOptional {
    T value;
    bool has_value;

    T ValueOr(T fallback) const { return has_value ? value : fallback; }
};
