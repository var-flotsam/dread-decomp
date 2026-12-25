#pragma once

// MakeResourceFromRegistryFactory: functions of this translation unit that other files call (tools/tu_map.py unit 27,
// 0x710001fa30-0x71000233dc). One declaration per symbol: include this instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "reflected/base/core/CAsset.h"
#include "types.h"

struct UnkRegistry_7100d92158;
void fn_7100020468(UnkRegistry_7100d92158* registry, base::core::CAsset* resource);
