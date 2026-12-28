#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "game/CLightsDef.h"
#include "types.h"

// base::global::CRntVector's layout; cleared out of line before its storage is freed.
struct UnkClearedArray {
    void* data;
    u32 count;
    u32 capacity;
    u32 step;
    bool field_0x14;
    u32 flags;
    base::IAllocator* allocator;

    __attribute__((always_inline)) ~UnkClearedArray() {
        if (data) {
            fn_7100da0870(this, 0);
            allocator->Free(data);
            capacity = 0;
        }
    }
};
