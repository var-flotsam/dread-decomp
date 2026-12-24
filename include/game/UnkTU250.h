#pragma once

// UnkTU250: functions of this translation unit that other files call (tools/tu_map.py unit 250,
// 0x71001bcbec-0x71001bd6ec). One declaration per symbol: include this instead of declaring one.
// Inferred names, layouts and comments are unchecked unless marked.
#include "types.h"

struct UnkFrameSource;
void fn_71001bd548(UnkFrameSource* self, u32 frame, f32* out);
u32 fn_71001bd620(UnkFrameSource* self, u32 c);
