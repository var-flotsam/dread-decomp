#pragma once

// CLayerNode: functions of this translation unit that other files call (tools/tu_map.py unit 414,
// 0x71002e43a0-0x71002e4a30). One declaration per function: include this instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

struct UnkLayerNode;
void fn_71002e465c(UnkLayerNode* self, f32 dt);
