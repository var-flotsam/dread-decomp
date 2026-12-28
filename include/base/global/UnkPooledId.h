#pragma once

// A string id over a given pool (the file-path pool g_file_path_pool, the string pool g_string_pool) as the
// music manager's records hold it: its destructor decrements and then re-tests the count.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "types.h"

template <base::global::StringPool** Pool>
struct UnkPooledId {
    base::global::StringPoolEntry* data;

    UnkPooledId(const UnkPooledId& other) : data(other.data) {
        if (&(*Pool)->empty != data)
            ++data->ref_count;
    }
    ~UnkPooledId() {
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
