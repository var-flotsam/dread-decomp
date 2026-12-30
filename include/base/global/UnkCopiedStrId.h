#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"

// A copied string id whose destructor does not test for a null id. UnkYamplotId_l6f1ed8 (game/UnkYamplotId_l6f1ed8.h)
// and UnkFxId_b0233 (game/UnkFxId_b0233.h) do the same.
struct UnkCopiedStrId {
    base::global::StringPoolEntry* data;

    explicit UnkCopiedStrId(const base::global::CStrId& other) : data(other.data) {
        if (&g_string_pool->empty != data)
            ++data->ref_count;
    }
    ~UnkCopiedStrId() {
        if (base::global::StringPool* pool = g_string_pool) {
            if (data != &pool->empty && --data->ref_count == 0)
                StringPool_Release(pool, data);
        }
    }
};
