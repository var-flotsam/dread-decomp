#pragma once

// UnkTU311: functions of this translation unit that other files call (tools/tu_map.py unit 311,
// 0x7100217e50-0x710021800c). One declaration per function: include this instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"
bool AreAllMaskBitsSetInFlags(u32 flags, u32 mask);
f32 fn_7100217ee0(f32 f0, f32 f1);
