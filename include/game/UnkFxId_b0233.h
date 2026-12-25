#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "types.h"

// A string id that is never null: the copy and release test only against the pool's empty id.
struct UnkFxId_b0233 {
    base::global::StringPoolEntry* data;

    UnkFxId_b0233(const UnkFxId_b0233& other) : data(other.data) {
        if (&g_string_pool->empty != data)
            ++data->ref_count;
    }
    ~UnkFxId_b0233() {
        if (base::global::StringPool* pool = g_string_pool) {
            if (data != &pool->empty) {
                if (--data->ref_count == 0)
                    StringPool_Release(pool, data);
            }
        }
    }
};
