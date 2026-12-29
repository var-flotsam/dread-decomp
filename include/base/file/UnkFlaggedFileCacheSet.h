#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/file/UnkFileCacheSet.h"
#include "types.h"

struct UnkFlaggedFileCacheSet {
    bool field_0x0;
    UnkFileCacheSet set;  // 0x8
};
static_assert(__builtin_offsetof(UnkFlaggedFileCacheSet, set) == 0x8, "UnkFlaggedFileCacheSet layout");
