#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "game/UnkBombValue_b49.h"

struct UnkBombVector_b49 {
    UnkBombValue_b49* data;
    u32 count;
    u32 capacity;
    u32 step;
    bool grows;
    u32 flags;
    base::IAllocator* allocator;
};
