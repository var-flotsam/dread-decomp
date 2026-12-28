#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkDestructors.h"
#include "types.h"

// A string id whose move-assignment releases the old string first (decrementing and testing the
// count in two steps), then takes the other's and leaves it the empty string of the pool it
// last loaded.
struct UnkId : base::global::CStrId {
    UnkId(const UnkId& other) = default;
    __attribute__((always_inline)) ~UnkId() {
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
    UnkId& operator=(UnkId&& other) {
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
        return *this;
    }
};
