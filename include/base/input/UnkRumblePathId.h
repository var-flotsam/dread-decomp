#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CFilePathStrId.h"
#include "base/global/CStrId.h"

// The file-path id (pool g_file_path_pool) of a rumble description, whose count is a plain int.
struct UnkRumblePathId {
    base::global::StringPoolEntry* data;

    explicit UnkRumblePathId(const base::global::FilePathStrIdBase& other) : data(other.data) {
        if (&g_file_path_pool->empty != data)
            ++data->ref_count;
    }
    UnkRumblePathId& operator=(const UnkRumblePathId& other) {
        if (other.data != data) {
            base::global::StringPoolEntry* d = other.data;
            base::global::StringPool* pool = g_file_path_pool;
            if (d != &pool->empty)
                ++d->ref_count;
            if (data != &pool->empty) {
                if (--data->ref_count == 0)
                    StringPool_Release(pool, data);
            }
            data = d;
        }
        return *this;
    }
    ~UnkRumblePathId() {
        if (base::global::StringPool* pool = g_file_path_pool) {
            if (data && data != &pool->empty) {
                if (--data->ref_count == 0) {
                    StringPool_Release(pool, data);
                    pool = g_file_path_pool;
                }
            }
            data = &pool->empty;
        }
    }
};
