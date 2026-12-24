#pragma once

// UnkTU311: functions of this translation unit that other files call (tools/tu_map.py unit 311,
// 0x7100217e50-0x710021800c). One declaration per function: include this instead of declaring one.
// Inferred names, layouts and comments are unchecked unless marked.
#include "types.h"
bool AreAllMaskBitsSetInFlags(u32 flags, u32 mask);
f32 fn_7100217ee0(f32 f0, f32 f1);
