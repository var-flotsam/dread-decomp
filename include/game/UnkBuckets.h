#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkShared54Ref.h"

struct UnkBuckets {
    UnkResourceNode** data;
    u32 count;
    u32 capacity;
};
