#pragma once

// base::core::CAssetLink: a link to an asset by its ids, with the asset the ids resolve to.
//
// The class name is sourced. tools/tu_map.py unit 32 (0x71000255c4-0x7100027774) is its unit: the unit's
// static initialiser (InitCAssetLinkStatics, src/game_s1/fn_71000275b0.cpp) registers the type object
// g_unk_7101d4ec50 under the name "base::core::CAssetLink", and the reflected fields typed by that object
// (CActor's oActorDefLink, CMinimapDef's three ...MatLink fields 0x18 apart, CPlaythrough's oPlayDefLink)
// are links of this layout. Its descriptor (src/reflection/class_descriptors_00.cpp) gives size 0x18; its
// refl_Destroy (0x7100026f0c) only tail-calls fn_7100026f70, the destructor (it calls the release below,
// fn_7100027044, then destroys the members), and its refl_Construct (0x7100026d44) builds the empty ids and
// no asset, as the constructor here does. CAssetLink is not a template: the mangled names of its collection
// types (data/inline_statics.csv) spell one plain class.
//
// Its members: `ids` is the AssetID the link is made from, at offset 0. The class's field registration
// (fn_71000262b8) registers it as the property "assetID", typed AssetID, whose getter (fn_7100027244) returns
// the link itself; the link's converter from text builds it with fn_710001f074, as AssetID's converter does
// (base/core/AssetID.h). `resource` is the counted asset (base::core::CAsset) the ids resolve to through the
// resource registry (fn_71000267f8), or null; reflection registers nothing for it. Both member names are
// inferred (the property's name is "assetID").
//
// Names, layouts and comments in this file: (checked #1411)

#include "base/core/AssetID.h"
#include "base/core/CAsset.h"
#include "types.h"

namespace base::core {

class CAssetLink {
public:
    AssetID ids;
    CAsset* resource;

    CAssetLink() : resource(nullptr) {}
};
static_assert(sizeof(CAssetLink) == 0x18, "base::core::CAssetLink layout");

}  // namespace base::core

// Assigns both ids from `other` (a string id and a file-path id: only the pair's two words are
// read) and, when both are set, resolves the asset again (fn_710002038c; src/base/core/CAssetLink.cpp).
void fn_71000267f8(base::core::CAssetLink* self, const base::core::AssetID& other);

// Releases the ids and drops the asset (src/base/UnkUnit32/UnkUnit32_Release.cpp).
void fn_7100027044(base::core::CAssetLink* self);
