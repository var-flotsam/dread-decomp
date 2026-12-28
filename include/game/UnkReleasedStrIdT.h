#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>
#include "base/global/CStrId.h"
#include "types.h"

// A string id whose destructor decrements and tests in two steps (the original reloads the id
// after the decrement).
template <base::global::StringPool** Pool>
struct UnkReleasedStrIdT {
    base::global::StringPoolEntry* data;

    // The pointer is stored bytewise (char alias info), so the destructor of the moved-from id
    // reloads the pool.
    UnkReleasedStrIdT(UnkReleasedStrIdT&& other) {
        base::global::StringPoolEntry* d = other.data;
        data = d;
        other.data = &(*Pool)->empty;
    }
    ~UnkReleasedStrIdT() {
        if (base::global::StringPool* pool = *Pool) {
            if (data && data != &pool->empty) {
                --data->ref_count;
                if (data->ref_count == 0) {
                    StringPool_Release(pool, data);
                    pool = *Pool;
                }
            }
            data = &pool->empty;
        }
    }
};
