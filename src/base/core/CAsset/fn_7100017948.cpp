// Unit 24 (base::core::CAsset): the reserve of an AssetPathTable's dictionary (base/core/AssetPathTable.h),
// string ids to base::core::AssetTypePaths records. Both arrays grow to `capacity` entries: the records are
// moved over and destroyed (fn_7100017ce8), the keys taken and released, and the old arrays freed.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.

#include <new>

#include "base/core/AssetPathTable.h"
#include "base/core/AssetTypePaths.h"
#include "base/global/CRntSmallDictionary.h"
#include "base/global/CStrId.h"
#include "types.h"

using base::core::AssetTypePaths;
using base::global::CRntSmallDictionary;
using base::global::CStrId;

void fn_7100017948(CRntSmallDictionary<CStrId, AssetTypePaths>* self, u32 capacity) {
    if (self->capacity < capacity) {
        AssetTypePaths* values = static_cast<AssetTypePaths*>(
            self->allocator->Allocate((u64)capacity * sizeof(AssetTypePaths), 8, self->flags));
        CStrId* keys =
            static_cast<CStrId*>(self->allocator->Allocate((u64)capacity * sizeof(CStrId), 8, self->flags));
        if (self->values) {
            AssetTypePaths* src = self->values;
            AssetTypePaths* dst = values;
            for (u32 i = 0; i < self->count; ++i, ++dst, ++src) {
                AssetTypePaths::MoveConstruct(dst, *src);
                fn_7100017ce8(src);
            }
            self->allocator->Free(self->values);
        }
        if (self->keys) {
            CStrId* src = self->keys;
            CStrId* dst = keys;
            for (u32 i = 0; i < self->count; ++i, ++dst, ++src) {
                CStrId::MoveConstruct(dst, *src);
                src->~CStrId();
            }
            self->allocator->Free(self->keys);
        }
        self->values = values;
        self->keys = keys;
        self->capacity = capacity;
    }
}
