#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "types.h"

// A string id assigned like CStrId; the old one is released in two steps (the original reloads
// `data` and the count after the decrement).
struct UnkDropItemName_ovb0136 {
    base::global::StringPoolEntry* data;
    UnkDropItemName_ovb0136& operator=(const UnkDropItemName_ovb0136& other) {
        if (data != other.data) {
            base::global::StringPoolEntry* d = other.data;
            base::global::StringPool* pool = g_string_pool;
            if (d != &pool->empty)
                ++d->ref_count;
            if (data != &pool->empty) {
                --data->ref_count;
                if (data->ref_count == 0)
                    StringPool_Release(pool, data);
            }
            data = d;
        }
        return *this;
    }
};
