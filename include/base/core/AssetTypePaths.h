#pragma once

// base::core::AssetTypePaths: how the files of one asset type are found, the value of an AssetPathTable
// (base/core/AssetPathTable.h) under the type's string id (0x80 bytes). The name and the member names are
// inferred: no reflection entry, RTTI or string names the type or its members.
//
// fn_710001ab7c appends an empty one (both dictionaries with growth step 10 and flags 0xe, the list with flags
// 9); the record's copy constructor is fn_7100017ba0 (its dictionaries copied by fn_710001810c) and its
// destructor fn_7100017ce8.
//
// The resource registry fills its own table's records from each asset type it registers (fn_71000ea29c, through
// fn_710001acf8 for search_paths and fn_710001ae44 for directory). The resolution of an AssetID's file
// (fn_710001b870) asks path_overrides first (fn_710001af30) and, when that gives nothing, searches
// (fn_710001b12c): it joins the folder of the table's base_path, then of the caller's path, with directory and
// the file name, then each of search_paths with the file name, and takes the first file that exists.

#include "base/core/AssetID.h"
#include "base/global/CFilePathStrId.h"
#include "base/global/CRntSmallDictionary.h"
#include "base/global/CRntVector.h"
#include "types.h"

namespace base::core {

struct AssetTypePaths {
    // The AssetID a file name resolves to without a search: fn_710001af30 returns the value under the file
    // path, and fn_710001b870 keeps it when it is set.
    base::global::CRntSmallDictionary<base::global::CFilePathStrId, AssetID> path_overrides;
    // Documented unknown: a second dictionary of file paths to AssetIDs, built empty, and otherwise only
    // copied, moved (fn_7100017948, fn_710001871c), assigned and destroyed with the record; nothing in the
    // binary adds to it or reads it (data/documented_unknowns.csv).
    base::global::CRntSmallDictionary<base::global::CFilePathStrId, AssetID> field_0x28;
    // The folders searched in order for a file name (fn_710001b12c), appended to by fn_710001acf8.
    base::global::CRntVector<base::global::CFilePathStrId> search_paths;  // 0x50
    // The folder joined to the base folders before the search list is tried (fn_710001b12c), set by
    // fn_710001ae44.
    base::global::CFilePathStrId directory;  // 0x78
};
static_assert(sizeof(AssetTypePaths) == 0x80, "base::core::AssetTypePaths layout");

}  // namespace base::core
