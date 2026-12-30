#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"

// A string id released in one step (decrement and test together), without a constructor. UnkOneStepStrId
// (base/global/UnkOneStepStrId.h) is the same with the string id's constructors, UnkOneStepBuiltStrId
// (base/global/UnkOneStepBuiltStrId.h) with one from a string.
struct UnkOneStepStrIdMember {
    base::global::StringPoolEntry* data;

    ~UnkOneStepStrIdMember() {
        if (base::global::StringPool* pool = g_string_pool) {
            if (data && data != &pool->empty) {
                if (--data->ref_count == 0) {
                    StringPool_Release(pool, data);
                    pool = g_string_pool;
                }
            }
            data = &pool->empty;
        }
    }
};
