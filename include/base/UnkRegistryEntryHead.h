#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

struct UnkRegistryDesc;

// The descriptor and its factory, set together (and copied as one block).
struct UnkRegistryEntryHead {
    UnkRegistryDesc* desc;
    void* factory;
};
