#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"

// A string id, copied in place (taking a reference); it has no destructor. UnkPoolCopiedId
// (base/global/UnkPoolCopiedId.h), from a pool the caller names, and UnkStrId_71005077f8 (game/UnkStrId_71005077f8.h),
// from a StrIdBase, copy the same way.
struct UnkCopiedStrId_7100968a84 {
    base::global::StringPoolEntry* data;

    UnkCopiedStrId_7100968a84(const UnkCopiedStrId_7100968a84& other) : data(other.data) {
        if (&g_string_pool->empty != data)
            ++data->ref_count;
    }
};
