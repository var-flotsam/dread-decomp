#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "types.h"

// A copied string id whose destructor does not test for a null id.
struct UnkYamplotId_l6f1ed8 {
    base::global::StringPoolEntry* data;
    UnkYamplotId_l6f1ed8(const UnkYamplotId_l6f1ed8& other) : data(other.data) {
        if (&g_string_pool->empty != data)
            ++data->ref_count;
    }
    ~UnkYamplotId_l6f1ed8() {
        if (base::global::StringPool* pool = g_string_pool) {
            if (data != &pool->empty && --data->ref_count == 0)
                StringPool_Release(pool, data);
        }
    }
};
