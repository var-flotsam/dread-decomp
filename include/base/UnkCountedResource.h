#pragma once

// The counted asset that asset links and the resource registry's references hold: base::core::CAsset
// (include/reflected/base/core/CAsset.h, generated), whose reference count is its member ref_count at +0x54.
// A holder increments the count when it takes a reference and calls fn_710001737c when its decrement
// reaches zero. Its descriptor at +8 is its type in the resource registry (g_unk_7101d4bbc0,
// src/game_s7/fn_7100d92158.cpp).
//
// The class is sourced: the object is 0x58 bytes, CAsset's reflected size; its count is at +0x54; and it is
// freed through fn_710001737c, which is in CAsset's own unit (tools/tu_map.py unit 24,
// 0x7100016890-0x7100018a44). The count was a one-member union here before; a plain s32 compiles every
// includer to the same object (tools/objsame.py, exact), so the union steered nothing.
//
// UnkCountedResource is the placeholder spelling the tree's holders still use for it; it names the same type.

#include "reflected/base/core/CAsset.h"
#include "types.h"

using UnkCountedResource = base::core::CAsset;

// Frees an asset whose last reference was dropped: fn_7100020468 looks the asset's descriptor up in the
// registry and hands the asset to the matching entry's factory (its vf_0x28). The definition is generated
// (src/lifted/).
void fn_710001737c(base::core::CAsset* resource);
