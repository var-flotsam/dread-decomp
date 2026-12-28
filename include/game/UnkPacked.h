#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

template <class T>
struct __attribute__((packed)) UnkPacked {
    T v;
};
