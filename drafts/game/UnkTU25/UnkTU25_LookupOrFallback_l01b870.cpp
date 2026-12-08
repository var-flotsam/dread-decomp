// Unit 25: looks an id pair up in the two-level table; when both ids come back empty, takes the
// pair the fallback lookup returns instead. Names and layouts are placeholders.

#include "base/global/CFilePathStrId.h"
#include "base/global/CStrId.h"
#include "types.h"

using base::global::CFilePathStrId;
using base::global::CStrId;
using base::global::StringPool;
using base::global::StringPoolEntry;

template <class Value>
struct UnkKeyedTable;
struct UnkInnerEntry;
struct UnkIdKey;

struct UnkResult {
    CStrId name;
    CFilePathStrId path;
    UnkResult() : name(base::global::CStrId::Empty()), path(g_empty_file_path_id) {}
};

UnkResult fn_710001af30(UnkKeyedTable<UnkInnerEntry>* table, const UnkIdKey* key);
UnkResult fn_710001b12c(UnkKeyedTable<UnkInnerEntry>* table, const UnkIdKey* key, u64 arg);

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

UnkResult fn_710001b870(UnkKeyedTable<UnkInnerEntry>* table, const UnkIdKey* key, u64 arg) {
    UnkResult result = fn_710001af30(table, key);
    StringPoolEntry* name = result.name.data;
    if (name != &g_string_pool->empty)
        return result;
    StringPoolEntry* path = result.path.data;
    if (path != &g_file_path_pool->empty)
        return result;
    UnkResult fallback = fn_710001b12c(table, key, arg);
    TakeName(result.name, name, fallback.name);
    TakePath(result.path, path, fallback.path);
    return result;
}
