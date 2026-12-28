#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

struct UnkEntry;

struct UnkEntryList_fs {
    UnkEntry** data;
    u32 count;
};
