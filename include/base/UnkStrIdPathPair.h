#pragma once

// A pair of a string id (default pool) at 0 and a file-path id at 8, released by its destructor.
// fn_710001cbd8, fn_710001cfb4 and fn_710008d8e8 destroy one (src/game_s1/fn_710001cbd8.cpp).
//
// The reflected base::core::AssetName and base::core::AssetID both have this layout: size 0x10 (their
// descriptors), equality that compares both words (fn_710001ca94, fn_710001ce70), and destructors
// that are byte copies of this pair's (refl_Destroy 0x710001cbd8 and 0x710001cfb4). The pair a
// base::core::CAssetLink holds is built from text by fn_710001f074, as AssetID's converter from a
// string builds an AssetID. The tree's other pairs (fn_710008d4c0's, destroyed by fn_710008d8e8) are not
// tied to either type, so the name stays a placeholder until they are told apart.

#include "base/UnkCountedResource.h"
#include "base/UnkDestructors.h"
#include "base/global/CFilePathStrId.h"
#include "types.h"

struct UnkStrIdPathPair {
    base::UnkStrIdMember id;
    base::UnkStrIdMemberOf<g_file_path_pool> path;
};

void fn_710008d8e8(UnkStrIdPathPair* self);

// Every includer still sees the asset link that holds a pair (base::core::CAssetLink, formerly
// declared here).
#include "base/core/CAssetLink.h"
