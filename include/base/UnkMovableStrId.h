#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"

// A string id copied with a reference, moved by taking the string and leaving the pool's empty one, and released
// in two steps (the decrement, then the test). UnkReleasedStrId (base/UnkReleasedStrId.h) has no copy.
struct UnkMovableStrId {
    base::global::StringPoolEntry* data;

    UnkMovableStrId(const UnkMovableStrId& other) : data(other.data) {
        if (&g_string_pool->empty != data)
            ++data->ref_count;
    }
    UnkMovableStrId(UnkMovableStrId&& other) : data(other.data) { other.data = &g_string_pool->empty; }
    ~UnkMovableStrId() {
        if (base::global::StringPool* pool = g_string_pool) {
            if (data && data != &pool->empty) {
                --data->ref_count;
                if (data->ref_count == 0) {
                    StringPool_Release(pool, data);
                    pool = g_string_pool;
                }
            }
            data = &pool->empty;
        }
    }
};
