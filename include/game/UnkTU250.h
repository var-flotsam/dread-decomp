#pragma once

// UnkTU250: functions of this translation unit that other files call (tools/tu_map.py unit 250,
// 0x71001bcbec-0x71001bd6ec). One declaration per symbol: include this instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

struct UnkFrameSource;
void fn_71001bd548(UnkFrameSource* self, u32 frame, f32* out);
u32 fn_71001bd620(UnkFrameSource* self, u32 c);
