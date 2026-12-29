#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CFilePathStrId.h"

// A file-path id (on CFilePathStrId's pool) that moves, and whose release reloads the id and its count after the
// decrement.
struct UnkLinkPath : base::global::FilePathStrIdBase {
    UnkLinkPath() {
        data = nullptr;
        if (!g_file_path_pool)
            base::global::EnsureFilePathPool();
        data = &g_file_path_pool->empty;
    }
    UnkLinkPath(const UnkLinkPath& other) : base::global::FilePathStrIdBase(other) {
        if (&g_file_path_pool->empty != data)
            ++data->ref_count;
    }
    UnkLinkPath(UnkLinkPath&& other) : base::global::FilePathStrIdBase(other) {
        other.data = &g_file_path_pool->empty;
    }
    ~UnkLinkPath() {
        if (base::global::StringPool* pool = g_file_path_pool) {
            if (data && data != &pool->empty) {
                --data->ref_count;
                if (data->ref_count == 0) {
                    StringPool_Release(pool, data);
                    pool = g_file_path_pool;
                }
            }
            data = &pool->empty;
        }
    }
};
