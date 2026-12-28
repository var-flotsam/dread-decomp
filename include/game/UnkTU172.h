#pragma once

// UnkTU172: functions of this translation unit that other files call (tools/tu_map.py unit 172,
// 0x7100153cb0-0x7100153eac). One declaration per function: include this instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"
void* fn_7100153d50();  // The command buffer.
void* fn_7100153cd0();  // The graphics device.
void* fn_7100153d30(u32 index);
u32 fn_7100153da0();  // The current frame's buffer index.
void* fn_7100153df0();  // The texture builder.
void* fn_7100153dd0();
