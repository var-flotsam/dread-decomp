// Unit 24 (base::core::CAsset): the copy constructor of an AssetPathTable (base/core/AssetPathTable.h)
// and of its records' dictionaries, and base::core::CAsset's move-assignment. The table's dictionary is
// reserved (fn_7100017948), its records copied one by one (fn_7100017ba0), then the keys and the base
// path copied, counting a use of each.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/core/AssetPathTable.h"
#include "base/core/AssetTypePaths.h"
#include "base/core/CAsset.h"
#include "base/global/CFilePathStrId.h"
#include "base/global/CRntSmallDictionary.h"
#include "base/global/CStrId.h"
#include "types.h"

using base::core::AssetID;
using base::core::AssetPathTable;
using base::core::CAsset;
using base::global::CFilePathStrId;
using base::global::CRntSmallDictionary;
using base::global::CStrId;
using base::global::StringPoolEntry;

void fn_7100016cfc(AssetPathTable* self, const AssetPathTable* other) {
    auto& types = self->types;
    types.keys = nullptr;
    types.count = 0;
    types.capacity = 0;
    types.values = nullptr;
    types.step = other->types.step;
    types.flags = other->types.flags;
    types.allocator = other->types.allocator;
    fn_7100017948(&types, other->types.count);
    types.count = other->types.count;
    for (u64 i = 0; i < types.count; ++i)
        fn_7100017ba0(&types.values[i], &other->types.values[i]);
    types.count = other->types.count;
    for (u64 i = 0; i < types.count; ++i)
        new (&types.keys[i]) CStrId(other->types.keys[i]);
    new (&self->base_path) CFilePathStrId(other->base_path);
}

void fn_710001810c(CRntSmallDictionary<CFilePathStrId, AssetID>* self,
                   const CRntSmallDictionary<CFilePathStrId, AssetID>* other) {
    self->keys = nullptr;
    self->count = 0;
    self->capacity = 0;
    self->values = nullptr;
    self->step = other->step;
    self->flags = other->flags;
    self->allocator = other->allocator;
    fn_7100018244(self, other->count);
    self->count = other->count;
    for (u64 i = 0; i < self->count; ++i) {
        AssetID* dst = &self->values[i];
        const AssetID* src = &other->values[i];
        // Each id copied bitwise, then its reference taken.
        StringPoolEntry* id = src->id.data;
        dst->id.data = id;
        if (&g_string_pool->empty != id)
            ++id->ref_count;
        StringPoolEntry* path = src->path.data;
        dst->path.data = path;
        if (&g_file_path_pool->empty != path)
            ++path->ref_count;
    }
    self->count = other->count;
    for (u64 i = 0; i < self->count; ++i)
        new (&self->keys[i]) CFilePathStrId(other->keys[i]);
}

// CAsset's move-assignment: the reference count, the reloading flag and the fallback table are taken (the
// other's cleared), the AssetID and the table copied.
CAsset* CAsset_MoveAssign(CAsset* self, CAsset* other) {
    self->ref_count = other->ref_count;
    self->reloading = other->reloading;
    other->ref_count = 0;
    other->reloading = false;
    self->asset_id.id = other->asset_id.id;
    self->asset_id.path = other->asset_id.path;
    fn_7100018558(&self->paths.types, &other->paths.types);
    self->paths.base_path = other->paths.base_path;
    self->fallback_paths = other->fallback_paths;
    other->fallback_paths = nullptr;
    return self;
}
