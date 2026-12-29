#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CFilePathStrId.h"
#include "base/global/CStrId.h"

// An id copied from another, its count incremented unless it is the empty string of `pool`: the string pool or the
// file-path pool, which the caller names.
struct UnkPoolCopiedId {
    base::global::StringPoolEntry* data;

    UnkPoolCopiedId(const base::global::StrIdBase& other, base::global::StringPool* const& pool) : data(other.data) {
        if (&pool->empty != data)
            ++data->ref_count;
    }
    UnkPoolCopiedId(const base::global::FilePathStrIdBase& other, base::global::StringPool* const& pool)
        : data(other.data) {
        if (&pool->empty != data)
            ++data->ref_count;
    }
};
