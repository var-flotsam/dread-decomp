#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"

// A string id whose destructor releases the string as CStrId's does, but decrements and tests the count in one
// step (base/UnkReleasedStrId.h: in two).
struct UnkOneStepStrId : base::global::StrIdBase {
    using StrIdBase::StrIdBase;
    ~UnkOneStepStrId() {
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
