#pragma once

// UnkTU1110: functions and globals of this translation unit that other files use (tools/tu_map.py unit 1110,
// 0x71006f3390-0x71006f379c). One declaration per symbol: include this instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"
// Resets the object (+0x248 to -1, then fn_7100d633ec on +0x8 and +0x128); returns true.
bool fn_71006f345c(void* self);
extern void* g_unk_7101a6b5e0[];
