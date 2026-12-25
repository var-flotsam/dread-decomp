// Unit 24 (base::core::CAsset): reserves room for `capacity` entries in one of an AssetTypePaths record's
// dictionaries of file paths to AssetIDs (base/core/AssetTypePaths.h; the dictionary fn_710001810c copies):
// new storage for the values and the keys, each one moved over and the old one released, then the old
// storage freed.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/core/AssetTypePaths.h"
#include "base/global/CFilePathStrId.h"
#include "base/global/CRntSmallDictionary.h"
#include "base/global/CStrId.h"
#include "types.h"

using base::core::AssetID;
using base::global::CFilePathStrId;
using base::global::CRntSmallDictionary;
using base::global::CStrId;

void fn_7100018244(CRntSmallDictionary<CFilePathStrId, AssetID>* self, u32 capacity) {
    if (self->capacity < capacity) {
        AssetID* values =
            static_cast<AssetID*>(self->allocator->Allocate((u64)capacity * sizeof(AssetID), 8, self->flags));
        CFilePathStrId* keys = static_cast<CFilePathStrId*>(
            self->allocator->Allocate((u64)capacity * sizeof(CFilePathStrId), 8, self->flags));
        if (self->values) {
            AssetID* old = self->values;
            AssetID* dst = values;
            for (u32 i = 0; i < self->count; ++i, ++old, ++dst) {
                CStrId::MoveConstruct(&dst->id, old->id);
                CFilePathStrId::MoveConstruct(&dst->path, old->path);
                old->~AssetID();
            }
            self->allocator->Free(self->values);
        }
        if (self->keys) {
            CFilePathStrId* old = self->keys;
            for (u32 i = 0, j = 0; j < self->count; ++i, ++j, ++old) {
                CFilePathStrId::MoveConstruct(&keys[i], *old);
                old->~CFilePathStrId();
            }
            self->allocator->Free(self->keys);
        }
        self->values = values;
        self->keys = keys;
        self->capacity = capacity;
    }
}
