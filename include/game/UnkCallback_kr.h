#pragma once

// UnkCallback_kr: one definition for the 3 sources that each wrote it out.
// Inferred names, layouts and comments are unchecked unless marked.
#include "types.h"

struct UnkCallback_kr {
    void* object;
    void (*fn)();
};
