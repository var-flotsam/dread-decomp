// Inferred names, layouts and comments are unchecked unless marked.
#pragma once

#include "base/global/CFilePathStrId.h"
#include "types.h"

// CFilePathStrId's default constructor, inlined.
struct UnkEmptyPathId {
    base::global::StringPoolEntry* data;

    __attribute__((always_inline)) UnkEmptyPathId() {
        data = nullptr;
        if (!g_file_path_pool)
            base::global::EnsureFilePathPool();
        data = &g_file_path_pool->empty;
    }
};
