#pragma once

// CAsset: functions of this translation unit that other files call (tools/tu_map.py unit 24,
// 0x7100016890-0x7100018a44). One declaration per function: include this instead of declaring one.
// Names and layouts are placeholders.
//
// This is also the header to include for base::core::CAsset itself (its layout is the generated
// reflected/base/core/CAsset.h, included here): the counted asset that asset links and the resource
// registry's references hold. Its reference count is the member ref_count at +0x54. A holder increments the
// count when it takes a reference and calls fn_710001737c when its decrement reaches zero. The string id at
// +8 (asset_id.id) is the id its type is registered under in the resource registry (g_unk_7101d4bbc0,
// src/game_s7/fn_7100d92158.cpp).
//
// The class is sourced: the object is 0x58 bytes, CAsset's reflected size; its count is at +0x54; and it is
// freed through fn_710001737c, which is in CAsset's own unit.
//
// Names, layouts and comments in this file: (checked #1411)
#include "base/UnkCache.h"
#include "base/core/AssetID.h"
#include "reflected/base/core/CAsset.h"
#include "types.h"

struct UnkRefCounted_2f7324;
struct UnkAssetResRef;
void fn_7100016f88(void* self);
void fn_7100016ad8(void* self);

// Frees an asset whose last reference was dropped: fn_7100020468 looks the asset's string id (asset_id.id) up
// in the registry and hands the asset to the matching entry's cache (its vf_0x28), which frees it. The
// definition is generated (src/lifted/).
void fn_710001737c(base::core::CAsset* resource);

// The resource the ids name (fn_710002038c in the resource registry) when both are set; an empty
// reference otherwise. `self` is not read.
UnkAssetResRef fn_7100017878(void* self, const base::core::AssetID* ids);
// Unloads the asset and loads it again in place with `request`, `reloading` set meanwhile. Returns the
// load's result.
bool fn_7100017390(UnkRefCounted_2f7324* asset, base::UnkLoadRequest* request);
