// Unit 25: resolves an AssetID through an asset path table (base/core/AssetTypePaths.h): the one the
// table names for it without a search or, when that is empty, the one a search finds, which starts from
// `base_path`'s folder too.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.

#include <new>

#include "base/core/AssetID.h"
#include "base/core/AssetPathTable.h"
#include "base/global/CFilePathStrId.h"
#include "base/global/CStrId.h"
#include "types.h"

using base::core::AssetID;
using base::core::AssetPathTable;
using base::global::CFilePathStrId;
using base::global::StringPool;
using base::global::StringPoolEntry;

// The two ids a search finds, as an AssetID holds them; whoever takes them releases them.
struct UnkFoundAsset_l01b870 {
    StringPoolEntry* id;
    StringPoolEntry* path;
};

struct UnkPathTable_l0173e0;
struct UnkResKey;
AssetID fn_710001af30(AssetPathTable* table, const AssetID* key);
AssetID fn_710001b12c(AssetPathTable* table, const AssetID* key, const CFilePathStrId* base_path);

// Releases `held`, the string `slot` has, and leaves `slot` empty. Returns the pool as it is afterwards.
inline StringPool* Release_l01b870(StringPoolEntry*& slot, StringPoolEntry* const& held, StringPool*& global_pool) {
    StringPool* pool = global_pool;
    if (pool) {
        if (held && held != &pool->empty) {
            if (--held->ref_count == 0) {
                StringPool_Release(pool, held);
                pool = global_pool;
            }
        }
        slot = &pool->empty;
    }
    return pool;
}

// Releases `held`, the string `to` has, and moves `from`'s there. Returns the empty string `from` is left with.
inline StringPoolEntry* Take_l01b870(StringPoolEntry*& to, StringPoolEntry* const& held, StringPoolEntry*& from,
                                     StringPool*& global_pool) {
    StringPool* pool = Release_l01b870(to, held, global_pool);
    to = from;
    return from = &pool->empty;
}

AssetID fn_710001b870(UnkPathTable_l0173e0* paths, const UnkResKey* key, const CFilePathStrId* base_path) {
    const AssetID* asset = reinterpret_cast<const AssetID*>(key);
    AssetPathTable* table = reinterpret_cast<AssetPathTable*>(paths);
    AssetID result = fn_710001af30(table, asset);
    StringPoolEntry* id = result.id.data;
    if (id != &g_string_pool->empty)
        return result;
    StringPoolEntry* path = result.path.data;
    if (path != &g_file_path_pool->empty)
        return result;

    UnkFoundAsset_l01b870 found;
    new (&found) AssetID(fn_710001b12c(table, asset, base_path));
    StringPoolEntry* no_id = Take_l01b870(result.id.data, id, found.id, g_string_pool);
    StringPoolEntry* no_path = Take_l01b870(result.path.data, path, found.path, g_file_path_pool);
    Release_l01b870(found.path, no_path, g_file_path_pool);
    Release_l01b870(found.id, no_id, g_string_pool);
    return result;
}
