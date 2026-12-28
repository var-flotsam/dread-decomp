#pragma once

// CDefinition: functions of this translation unit that other files call (tools/tu_map.py unit 31,
// 0x7100025060-0x71000255c4). One declaration per function: include this instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"
void fn_710002545c(void* self);  // Derived classes call it as their base's destructor.
