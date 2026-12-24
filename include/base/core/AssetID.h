#pragma once

// base::core::AssetID: the string id of an asset's type (the id the resource registry registers the type
// under) at 0 and the asset's file-path id at 8 (0x10 bytes).
//
// The name is sourced. base::core::CAssetLink's field registration (fn_71000262b8, which the link's static
// initialiser gives its class, src/game_s1/fn_71000275b0.cpp) registers one property, "assetID", typed by
// AssetID's type object (g_unk_7101d4dad8), with a getter (fn_7100027244) that returns the link itself: the
// AssetID is at the link's offset 0. The link's converter from text builds it with fn_710001f074, as
// AssetID's own converter from a string does. Reflection gives AssetID size 0x10, an equality that compares
// both words (fn_710001ce70) and a destructor (refl_Destroy, 0x710001cfb4) that releases the two ids.
//
// The member names are inferred: AssetID registers no fields.
//
// Names, layouts and comments in this file: (checked #1411)

#include "base/global/CFilePathStrId.h"
#include "base/global/CStrId.h"
#include "types.h"

namespace base::core {

class AssetID {
public:
    base::global::CStrId id;
    base::global::CFilePathStrId path;

    // A new id is a copy of the two global empty ids.
    AssetID() : id(base::global::CStrId::Empty()), path(base::global::CFilePathStrId::Empty()) {}
    AssetID(const base::global::CStrId& id, const base::global::CFilePathStrId& path) : id(id), path(path) {}
};
static_assert(sizeof(AssetID) == 0x10, "base::core::AssetID layout");

}  // namespace base::core
