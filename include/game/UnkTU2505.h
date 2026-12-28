#pragma once

// UnkTU2505: functions of this translation unit that other files call (tools/tu_map.py unit 2505,
// 0x7100d45df0-0x7100d46804). One declaration per symbol: include this instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

struct UnkCollisionFileReader;
void fn_7100d45fc4(UnkCollisionFileReader* self, void* arg);
void fn_7100d45fd4(UnkCollisionFileReader* self);
