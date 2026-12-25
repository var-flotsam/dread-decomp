// Unit 24 (base::core::CAsset): the dictionary of an AssetPathTable (base/core/AssetPathTable.h), string
// ids to base::core::AssetTypePaths records. fn_710001871c reallocates both arrays to the current count: the
// records are moved over and destroyed (fn_7100017ce8), the keys copied (counting a use) and released.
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

void fn_710001871c(CRntSmallDictionary<CStrId, AssetTypePaths>* self) {
    if (self->count != self->capacity) {
        AssetTypePaths* values = static_cast<AssetTypePaths*>(
            self->allocator->Allocate((u64)self->count * sizeof(AssetTypePaths), 8, self->flags));
        CStrId* keys = static_cast<CStrId*>(
            self->allocator->Allocate((u64)self->count * sizeof(CStrId), 8, self->flags));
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
            // A 64-bit index for the new array beside the 32-bit counter: the end test compares
            // 32 bits (as fn_710000542c).
            CStrId* src = self->keys;
            u64 j = 0;
            for (u32 i = 0; i < self->count; ++i, ++j, ++src) {
                asm("" : "+r"(src));  // the old keys are walked by pointer
                new (&keys[j]) CStrId(*src);
                src->~CStrId();
            }
            self->allocator->Free(self->keys);
        }
        self->values = values;
        self->keys = keys;
        self->capacity = self->count;
    }
}
