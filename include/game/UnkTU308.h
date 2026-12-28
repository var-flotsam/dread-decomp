#pragma once

// UnkTU308: functions of this translation unit that other files call (tools/tu_map.py unit 308,
// 0x710021685c-0x7100216dfc). One declaration per function: include this instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

struct UnkScaledRecord;

void fn_710021685c(void*);  // UnkSphere's constructor.
void fn_710021688c(f32, UnkScaledRecord*, const u32*);
