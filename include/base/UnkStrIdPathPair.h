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
// The uses that are AssetIDs by what they are passed to (the resource registry's fn_710002038c family and the
// asset link's assignment fn_71000267f8) are spelled base::core::AssetID; the uses left on this alias are the
// ones that could not be told: the CRntVector<AssetName> functions around 0x710001904c-0x710001ead8 and pairs
// only built, copied or destroyed without a registry reach. Some are neither: fn_710008d2ec and fn_710008d4c0
// build, and fn_710008d8e8 destroys, a device's string id and the path on that device (fn_710008d99c splits a
// "device:path" text), which the file registry takes; that pair's real type is not known.
//
// Names, layouts and comments in this file: (checked #1411)

#include "base/UnkDestructors.h"
#include "base/core/AssetID.h"
#include "base/core/CAsset.h"
#include "types.h"

using UnkStrIdPathPair = base::core::AssetID;

void fn_710008d8e8(UnkStrIdPathPair* self);

// Every includer still sees the asset link that holds a pair (base::core::CAssetLink, formerly
// declared here).
#include "base/core/CAssetLink.h"
