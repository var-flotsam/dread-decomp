#pragma once

// The tree's pair of a string id at 0 and a file-path id at 8 (0x10 bytes), released by its destructor:
// fn_710001cbd8, fn_710001cfb4 and fn_710008d8e8 destroy one (src/game_s1/fn_710001cbd8.cpp).
//
// It is base::core::AssetID (base/core/AssetID.h): the pair a base::core::CAssetLink holds at its offset 0
// is the link's reflected property "assetID", typed AssetID. UnkStrIdPathPair is the placeholder spelling
// the tree's other users of the pair still have. Not all of them are known to be AssetIDs: reflection also
// has base::core::AssetName, of the same size, with an equality that compares both words (fn_710001ca94)
// and a destructor (refl_Destroy 0x710001cbd8) that is a byte copy of AssetID's; and the tree uses this
// spelling for some of AssetName's own code (fn_710001dc08 erases from a CRntVector<AssetName>, among that
// vector's functions). base/core/AssetName.h declares AssetName apart, with ids whose code differs; the
// uses spelled UnkStrIdPathPair that are AssetNames have not been told apart from the AssetIDs yet.

#include "base/UnkCountedResource.h"
#include "base/UnkDestructors.h"
#include "base/core/AssetID.h"
#include "types.h"

using UnkStrIdPathPair = base::core::AssetID;

void fn_710008d8e8(UnkStrIdPathPair* self);

// Every includer still sees the asset link that holds a pair (base::core::CAssetLink, formerly
// declared here).
#include "base/core/CAssetLink.h"
