#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

// A callback and the object it is for (src/engine/HostArguments.cpp).
// A callback and the object it is for (none here).
struct UnkStartupCallback {
    void* object;
    void (*function)();
};
