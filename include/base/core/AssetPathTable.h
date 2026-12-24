#pragma once

// base::core::AssetPathTable: the rules for finding asset files, by asset type, with the path the search starts
// from (0x30 bytes). The name and the member names are inferred: no reflection entry, RTTI or string names the
// type or its members.
//
// fn_7100016b80 builds one empty (growth step 10, flags 0xe, the empty path), fn_7100016cfc copies one and
// fn_7100018558 assigns its dictionary. base::core::CAsset holds one (its `paths`), and so does the resource
// registry (src/base/UnkResRegistry.cpp, at its +0x118). Both of these take an AssetID's path as it is when
// that file exists. Otherwise fn_71000173e0 resolves an asset's dependency through its asset's table, then
// through the table its `fallback_paths` points to; the registry's resolution (fn_71000ea448), for a path
// with no '/' only, tries the asset's table when it is given one, then its list of tables, then its own.
//
// Names, layouts and comments in this file: (checked #1411)

#include "base/core/AssetTypePaths.h"
#include "base/global/CFilePathStrId.h"
#include "base/global/CRntSmallDictionary.h"
#include "base/global/CStrId.h"
#include "types.h"

namespace base::core {

struct AssetPathTable {
    // The rules of each asset type, under the string id of its AssetIDs (the id the resource registry registers
    // the type under, fn_71000ea29c).
    base::global::CRntSmallDictionary<base::global::CStrId, AssetTypePaths> types;
    // The search starts from this path's folder (fn_710001b12c). An asset's is its own file path
    // (fn_71000171a0), so its dependencies are looked for beside it.
    base::global::CFilePathStrId base_path;  // 0x28
};
static_assert(sizeof(AssetPathTable) == 0x30, "base::core::AssetPathTable layout");

}  // namespace base::core

// Builds an empty table in place (the dictionary empty, the base path the empty path).
void fn_7100016b80(base::core::AssetPathTable* self);
// Copies a table in place (src/base/core/CAsset/UnkIdRecordMapCopy_b45.cpp).
void fn_7100016cfc(base::core::AssetPathTable* self, const base::core::AssetPathTable* other);

// The table's dictionary of records: its reserve (src/base/core/CAsset/fn_7100017948.cpp), its shrink to
// the count (src/base/core/CAsset/CAsset_RecordMapShrink_b49.cpp) and its copy-assignment
// (src/base/core/CAsset/fn_7100018558.cpp).
void fn_7100017948(base::global::CRntSmallDictionary<base::global::CStrId, base::core::AssetTypePaths>* self,
                   u32 capacity);
void fn_710001871c(base::global::CRntSmallDictionary<base::global::CStrId, base::core::AssetTypePaths>* self);
base::global::CRntSmallDictionary<base::global::CStrId, base::core::AssetTypePaths>* fn_7100018558(
    base::global::CRntSmallDictionary<base::global::CStrId, base::core::AssetTypePaths>* self,
    const base::global::CRntSmallDictionary<base::global::CStrId, base::core::AssetTypePaths>* other);
