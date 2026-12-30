#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CFilePathStrId.h"
#include "game/UnkSpawnDefRef_b52.h"
#include "types.h"

// Another view of base::global::CFilePathStrId (base/global/CFilePathStrId.h): its copy and move assignments, without
// its constructors and destructor.
struct UnkFilePathId_710000e1b8 {
    base::global::StringPoolEntry* data;

    UnkFilePathId_710000e1b8& operator=(const UnkFilePathId_710000e1b8& other) {
        if (data != other.data) {
            base::global::StringPoolEntry* d = other.data;
            base::global::StringPool* pool = g_file_path_pool;
            if (d != &pool->empty)
                ++d->ref_count;
            if (data != &pool->empty) {
                --data->ref_count;
                if (data->ref_count == 0)
                    StringPool_Release(pool, data);
            }
            data = d;
        }
        return *this;
    }

    // Moved in: the old id is released (leaving the pool's empty string), then the other's taken.
    UnkFilePathId_710000e1b8& operator=(UnkFilePathId_710000e1b8&& other) {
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
        data = other.data;
        other.data = &g_file_path_pool->empty;
        return *this;
    }
};

// A view of the reflected base::animation::CBlendSpaceResource::SBlendTarget
// (src/reflection/base_animation_CBlendSpaceResource.cpp).
struct UnkBlendTarget_710000e1b8 {
    u64 field_0x0;
    UnkFilePathId_710000e1b8 field_0x8;
    UnkSpawnDefRef_b52 field_0x10;
};
