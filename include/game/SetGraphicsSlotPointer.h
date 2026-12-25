#pragma once

// SetGraphicsSlotPointer: functions and globals of this translation unit that other files use (tools/tu_map.py unit 182,
// 0x710015f100-0x7100162a48). One declaration per symbol: include this instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"
void fn_7100160cf0(u32 index, u32 value, u32 slot);
extern u32 g_unk_716e34ae0c;  // the next binding index
extern u64 g_unk_716e34ae10;  // the current vertex layout, kept as an integer handle; 0 for none
