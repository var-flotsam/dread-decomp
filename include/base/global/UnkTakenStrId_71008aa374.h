#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"

// A string id whose move releases the old string, then takes the other's and leaves it the empty string of the pool
// it last loaded; UnkTakenStrId (base/global/UnkTakenStrId.h) loads the pool again for that empty string.
struct UnkTakenStrId_71008aa374 : base::global::CStrId {
    void Take(UnkTakenStrId_71008aa374& other) {
        base::global::StringPool* pool = g_string_pool;
        if (pool) {
            if (data && data != &pool->empty) {
                --data->ref_count;
                if (data->ref_count == 0) {
                    StringPool_Release(pool, data);
                    pool = g_string_pool;
                }
            }
            data = &pool->empty;
        }
        data = other.data;
        other.data = &pool->empty;
    }
};
