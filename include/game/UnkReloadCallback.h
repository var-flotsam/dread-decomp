#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

// A load's callback: a context and a function.
struct UnkReloadCallback {
    void* context;
    void* fn;
};
