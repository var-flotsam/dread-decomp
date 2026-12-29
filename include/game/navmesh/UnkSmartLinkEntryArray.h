#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

struct UnkSmartLinkEntry;

struct UnkSmartLinkEntryArray {
    UnkSmartLinkEntry* data;
    u32 count;
    u32 capacity;
    u32 step;
};
