#pragma once

// CDynamicSmartLinkRules: functions of this translation unit that other files call (tools/tu_map.py unit 353,
// 0x710026ca80-0x710026d6d0). One declaration per symbol: include this instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "reflected/base/core/CAsset.h"
#include "types.h"
u32 fn_710026d2e4(const char* text);
const base::global::CStrId* fn_710026ce70(base::core::CAsset* rules);
