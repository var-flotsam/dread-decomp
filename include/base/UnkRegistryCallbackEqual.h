#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkRegistryCallback.h"

// Whether both words are equal, the function compared first.
static inline bool IsSameCallback(const UnkRegistryCallback* a, const UnkRegistryCallback& b) {
    return a->function == b.function && a->context == b.context;
}
