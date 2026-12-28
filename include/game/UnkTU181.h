#pragma once

// UnkTU181: functions of this translation unit that other files call (tools/tu_map.py unit 181,
// 0x710015e4b0-0x710015f0f8). One declaration per symbol: include this instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

namespace base::math { struct Matrix44; }
struct UnkUniformTables;  // a program state's uniform tables, one per stage
void fn_710015e4b0(UnkUniformTables* state, u32 stage, u64 location, u32 count, u32 a, const base::math::Matrix44* values, u32 b);
// The attribute location of element slot `index`, or a negative value when it has none.
s32 fn_710015e950(u32 index);
