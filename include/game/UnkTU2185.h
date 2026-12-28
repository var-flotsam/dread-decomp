#pragma once

// UnkTU2185: functions of this translation unit that other files call (tools/tu_map.py unit 2185,
// 0x7100c7b4ec-0x7100c7b8bc). One declaration per function: include this instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

// Which of the ten material constant colors a name hash selects (0x7fffffff for none).
u32 fn_7100c7b648(u64 hash);
