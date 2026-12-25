#pragma once

// CFileCacheDevice: functions of this translation unit that other files call (tools/tu_map.py unit 62,
// 0x7100085334-0x71000872f4). One declaration per function: include this instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"
void fn_71000853b8(void* member);
void fn_7100085d68(void* member);
void fn_7100085d8c(void* member);
char** fn_7100086810(char* set, u32 bucket);  // The address of a bucket.
