// Unit 25: appends a type id with a new empty record to an asset path table, growing its dictionary by
// its step when full, and returns the record.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/core/AssetPathTable.h"
#include "types.h"

using base::core::AssetID;
using base::core::AssetPathTable;
using base::core::AssetTypePaths;
using base::global::CFilePathStrId;
using base::global::CStrId;

// Constructs the key and an empty record in the next free slot and returns the record.
static inline AssetTypePaths* AddRecord(base::global::CRntSmallDictionary<CStrId, AssetTypePaths>* map,
                                        const CStrId& key) {
    using Dictionary = base::global::CRntSmallDictionary<CFilePathStrId, AssetID>;
    using List = base::global::CRntVector<CFilePathStrId>;
    new (&map->keys[map->count]) CStrId(key);
    new (&map->values[map->count]) AssetTypePaths{Dictionary(0xe), Dictionary(0xe), List(9)};
    u32 n = ++map->count;
    AssetTypePaths* values = map->values;
    return n ? values + n - 1 : values;
}

AssetTypePaths* fn_710001ab7c(AssetPathTable* self, const CStrId* key) {
    if (self->types.count == self->types.capacity)
        fn_7100017948(&self->types, self->types.count + self->types.step);
    return AddRecord(&self->types, *key);
}
