// Inferred names, layouts and comments are unchecked unless marked.
#pragma once

#include "base/global/CStrId.h"
#include "types.h"

// A string id member; its release decrements and tests the count in two steps.
struct UnkStrIdField {
    base::global::StringPoolEntry* data;

    void Release() {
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
