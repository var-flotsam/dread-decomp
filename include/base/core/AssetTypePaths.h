#pragma once

// base::core::AssetTypePaths: how the files of one asset type are found, the value of an AssetPathTable
// (base/core/AssetPathTable.h) under the type's string id (0x80 bytes). The name and the member names are
// inferred: no reflection entry, RTTI or string names the type or its members.
//
// fn_710001ab7c appends an empty one (both dictionaries with growth step 10 and flags 0xe, the list with flags
// 9); the record's copy constructor is fn_7100017ba0 (its dictionaries copied by fn_710001810c) and its
// destructor fn_7100017ce8.
//
// The resource registry fills its own table's records from each asset type it registers (fn_71000ea29c,
// through fn_710001acf8 for search_paths and fn_710001ae44 for directory). The resolution of an AssetID's
// file (fn_710001b870) asks path_overrides first (fn_710001af30) and, when that gives nothing, searches
// (fn_710001b870) asks path_overrides first (fn_710001af30) and, when that gives nothing, searches
// (fn_710001b12c). When directory is set, it joins the folder of the table's base_path and then that of the
// caller's path with directory and the file name; if both files exist the caller's is taken. When neither
// does, it joins each of search_paths with the file name and takes the first file that exists.

#include <new>

#include "base/core/AssetID.h"
#include "base/global/CFilePathStrId.h"
#include "base/global/CRntSmallDictionary.h"
#include "base/global/CRntVector.h"
#include "types.h"

namespace base::core {

struct AssetTypePaths {
    // The AssetID a file name resolves to without a search: fn_710001af30 returns the value under the file
    // path, and fn_710001b870 keeps it when it is set. The name rests only on its being asked before the
    // search: no code was found that adds an entry (its reserve fn_7100018244 is reached only from the copy
    // constructor).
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

    // The record's move into a slot that holds no record yet, inlined where the table's dictionary
    // relocates its records (fn_710001871c): each member is taken from `other`, which is left empty.
    static void MoveConstruct(AssetTypePaths* slot, AssetTypePaths& other) {
        using Dictionary = base::global::CRntSmallDictionary<base::global::CFilePathStrId, AssetID>;
        using List = base::global::CRntVector<base::global::CFilePathStrId>;
        new (&slot->path_overrides) Dictionary(static_cast<Dictionary&&>(other.path_overrides));
        new (&slot->field_0x28) Dictionary(static_cast<Dictionary&&>(other.field_0x28));
        new (&slot->search_paths) List(static_cast<List&&>(other.search_paths));
        base::global::CFilePathStrId::MoveConstruct(&slot->directory, other.directory);
    }
};
static_assert(sizeof(AssetTypePaths) == 0x80, "base::core::AssetTypePaths layout");

}  // namespace base::core

// The record's copy constructor and its destructor, out of line (src/base/core/CAsset/CAsset_Records_ovb0129.cpp,
// src/base/UnkAssetRecordMap.cpp).
void fn_7100017ba0(base::core::AssetTypePaths* self, const base::core::AssetTypePaths* other);
void fn_7100017ce8(base::core::AssetTypePaths* self);
// The copy constructor of the record's dictionaries, and their reserve
// (src/base/core/CAsset/UnkIdRecordMapCopy_b45.cpp, src/base/core/CAsset/fn_7100018244.cpp).
void fn_710001810c(base::global::CRntSmallDictionary<base::global::CFilePathStrId, base::core::AssetID>* self,
                   const base::global::CRntSmallDictionary<base::global::CFilePathStrId, base::core::AssetID>* other);
void fn_7100018244(base::global::CRntSmallDictionary<base::global::CFilePathStrId, base::core::AssetID>* self,
                   u32 capacity);
