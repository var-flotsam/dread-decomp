#pragma once

// UnkTU361: functions of this translation unit that other files call (tools/tu_map.py unit 361,
// 0x71002874bc-0x7100287598). One declaration per symbol: include this instead of declaring one.
// Inferred names, layouts and comments are unchecked unless marked.
#include "types.h"
u32 PackIdAndKindIntoHashKey(u16 a, u8 b);
void fn_71002874bc(void* self);
