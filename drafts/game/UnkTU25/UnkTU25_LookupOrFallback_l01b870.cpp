// Unit 25: resolves an AssetID through an asset path table (base/core/AssetPathTable.h): the
// AssetID the type's record gives the path without a search; when both ids come back empty, the one
// the search returns instead, searching from `base_path`'s folder too.

#include "base/core/AssetID.h"
#include "base/core/AssetPathTable.h"
#include "base/global/CFilePathStrId.h"
#include "base/global/CStrId.h"
#include "types.h"

using base::core::AssetID;
using base::core::AssetPathTable;
using base::global::CFilePathStrId;
using base::global::CStrId;
using base::global::StringPool;
using base::global::StringPoolEntry;

AssetID fn_710001af30(AssetPathTable* table, const AssetID* key);
AssetID fn_710001b12c(AssetPathTable* table, const AssetID* key, const CFilePathStrId* base_path);

// Releases `old`, the id `dst` holds (left empty), then takes `src`'s; `src` is left empty.
inline void TakeName(CStrId& dst, StringPoolEntry* old, CStrId& src) {
    StringPool* pool = g_string_pool;
    if (pool) {
        if (old && &pool->empty != old && --old->ref_count == 0) {
            StringPool_Release(pool, old);
            pool = g_string_pool;
        }
        dst.data = &pool->empty;
    }
    dst.data = src.data;
    src.data = &pool->empty;
}

// The same for a file path, on its pool.
inline void TakePath(CFilePathStrId& dst, StringPoolEntry* old, CFilePathStrId& src) {
    StringPool* pool = g_file_path_pool;
    if (pool) {
        if (old && &pool->empty != old && --old->ref_count == 0) {
            StringPool_Release(pool, old);
            pool = g_file_path_pool;
        }
    }
    dst.data = src.data;
    src.data = &pool->empty;
}

AssetID fn_710001b870(AssetPathTable* table, const AssetID* key, const CFilePathStrId* base_path) {
    AssetID result = fn_710001af30(table, key);
    StringPoolEntry* name = result.id.data;
    if (name != &g_string_pool->empty)
        return result;
    StringPoolEntry* path = result.path.data;
    if (path != &g_file_path_pool->empty)
        return result;
    AssetID fallback = fn_710001b12c(table, key, base_path);
    TakeName(result.id, name, fallback.id);
    TakePath(result.path, path, fallback.path);
    return result;
}
