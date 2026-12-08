// Unit 24 (base::core::CAsset): the map of string ids to 0x80-byte records. fn_7100017948 grows
// both arrays to a larger capacity: the records are moved over and destroyed, the keys moved.
// Names and layouts are placeholders.

#include <new>

#include "base/UnkAssetKeyedMap.h"
#include "base/UnkDestructors.h"
#include "base/UnkStrIdPathPair.h"
#include "base/global/CRntSmallDictionary.h"
#include "base/global/CRntVector.h"
#include "base/core/CAsset.h"
#include "base/global/CFilePathStrId.h"
#include "base/global/UnkTwoStepStrId.h"
#include "types.h"

using UnkAssetPathId = base::UnkStrIdMemberOf<g_file_path_pool>;

struct UnkRecord80 {
    UnkAssetKeyedMap<UnkStrIdPathPair, UnkAssetPathId> field_0x0;
    UnkAssetKeyedMap<UnkStrIdPathPair, UnkAssetPathId> field_0x28;
    base::global::CRntVector<UnkAssetPathId> field_0x50;
    UnkAssetPathId field_0x78;

    UnkRecord80(UnkRecord80&& other) = default;
};
static_assert(sizeof(UnkRecord80) == 0x80, "UnkRecord80 layout");

using UnkIdRecordMap = base::global::CRntSmallDictionary<UnkStrIdTwoStep, UnkRecord80>;

// Grows both arrays to `capacity` entries, moving the records and keys over.
void fn_7100017948(UnkIdRecordMap* self, u32 capacity) {
    if (self->capacity < capacity) {
        UnkRecord80* values = static_cast<UnkRecord80*>(
            self->allocator->Allocate((u64)capacity * sizeof(UnkRecord80), 8, self->flags));
        UnkStrIdTwoStep* keys = static_cast<UnkStrIdTwoStep*>(
            self->allocator->Allocate((u64)capacity * sizeof(UnkStrIdTwoStep), 8, self->flags));
        if (UnkRecord80* old = self->values) {
            UnkRecord80* dst = values;
            for (u32 i = 0; i < self->count; ++i, ++dst, ++old) {
                new (dst) UnkRecord80(static_cast<UnkRecord80&&>(*old));
                fn_7100017ce8(old);
            }
            self->allocator->Free(self->values);
        }
        if (UnkStrIdTwoStep* old = self->keys) {
            UnkStrIdTwoStep* dst = keys;
            for (u32 i = 0; i < self->count; ++i, ++old, ++dst) {
                // Moved: the old id is left empty before its release.
                dst->data = old->data;
                old->data = &g_string_pool->empty;
                old->~UnkStrIdTwoStep();
            }
            self->allocator->Free(self->keys);
        }
        self->values = values;
        self->keys = keys;
        self->capacity = capacity;
    }
}
