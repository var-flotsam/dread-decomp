#pragma once

// CAnimTreeDef: functions of this translation unit that other files call (tools/tu_map.py unit 401,
// 0x71002d6460-0x71002db7a4). One declaration per function: include this instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

struct UnkAnimTreeIdPairs_b49a1;
void fn_71002da674(UnkAnimTreeIdPairs_b49a1* self, u32 capacity);  // Reserve.
