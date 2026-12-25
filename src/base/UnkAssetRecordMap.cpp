// The records of base::core::CAsset's unit (tools/tu_map.py unit 24): base::core::AssetTypePaths
// (base/core/AssetTypePaths.h), the values of an AssetPathTable. This file holds the record's destructor
// (fn_7100017ce8); the table dictionary's reserve (fn_7100017948) is a draft
// (drafts/base/core/CAsset/fn_7100017948.cpp).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.

#include "base/core/AssetTypePaths.h"
#include "base/global/CFilePathStrId.h"
#include "types.h"

using base::core::AssetID;
using base::global::CFilePathStrId;

// The record's destructor: its members, last to first. Each dictionary is destroyed in full here (its keys,
// its values, then both arrays freed), as the original has both inline.
void fn_7100017ce8(base::core::AssetTypePaths* self) {
    self->directory.~CFilePathStrId();
    self->search_paths.Free();

    auto& unknown = self->field_0x28;
    if (unknown.keys)
        for (u64 i = 0; i < unknown.count; ++i)
            unknown.keys[i].~CFilePathStrId();
    if (unknown.values)
        for (u32 i = 0; i < unknown.count; ++i)
            unknown.values[i].~AssetID();
    unknown.count = 0;
    if (unknown.keys)
        unknown.allocator->Free(unknown.keys);
    if (unknown.values)
        unknown.allocator->Free(unknown.values);

    auto& overrides = self->path_overrides;
    if (overrides.keys)
        for (u64 i = 0; i < overrides.count; ++i)
            overrides.keys[i].~CFilePathStrId();
    if (overrides.values)
        for (u32 i = 0; i < overrides.count; ++i)
            overrides.values[i].~AssetID();
    overrides.count = 0;
    if (overrides.keys)
        overrides.allocator->Free(overrides.keys);
    if (overrides.values)
        overrides.allocator->Free(overrides.values);
}
