#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "types.h"

// Every string id added, with its name (two parallel arrays), destroyed at exit (fn_7100e7241c).
struct UnkIdRegistry_b0234 {
    base::global::CStrId** pointers;
    base::global::CStrId* ids;
    u32 count;
    u32 capacity;
    u32 step;
    u32 flags;
    base::IAllocator* allocator;

    UnkIdRegistry_b0234()
        : pointers(nullptr), ids(nullptr), count(0), capacity(0), step(10), flags(0xe),
          allocator(GetDefaultAllocator()) {}
    ~UnkIdRegistry_b0234() asm("fn_7100e7241c");
};

inline UnkIdRegistry_b0234& IdRegistry_b0234() {
    static UnkIdRegistry_b0234 s_registry;
    return s_registry;
}
