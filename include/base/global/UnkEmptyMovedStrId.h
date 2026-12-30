#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"

// A string id built empty: null, then the pool's empty string (the pool created first when missing); a move leaves the
// empty string behind. It has no destructor. UnkEmptyStrId and UnkMovedStrId (base/global/UnkTwoStepStrId.h) each have
// one of the two constructors.
struct UnkEmptyMovedStrId {
    base::global::StringPoolEntry* data;

    UnkEmptyMovedStrId() {
        data = nullptr;
        if (!g_string_pool)
            base::global::EnsureStringPool();
        data = &g_string_pool->empty;
    }
    UnkEmptyMovedStrId(UnkEmptyMovedStrId&& other) : data(other.data) { other.data = &g_string_pool->empty; }
};
