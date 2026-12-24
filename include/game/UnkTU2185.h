#pragma once

// UnkTU2185: functions of this translation unit that other files call (tools/tu_map.py unit 2185,
// 0x7100c7b4ec-0x7100c7b8bc). One declaration per function: include this instead of declaring one.
// Inferred names, layouts and comments are unchecked unless marked.
#include "types.h"

// Which of the ten material constant colors a name hash selects (0x7fffffff for none).
u32 fn_7100c7b648(u64 hash);
