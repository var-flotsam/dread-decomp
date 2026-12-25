#pragma once

// CDropterDiveAttack: functions and globals of this translation unit that other files use (tools/tu_map.py unit 778,
// 0x71004e8bd0-0x71004eafa0). One declaration per symbol: include this instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

struct UnkDropterDive_ovb0132;
extern void* g_unk_7101a42548[];
// Changes the dive's state: the start passes 0 and true, the update 2 and false.
void fn_71004e9b20(UnkDropterDive_ovb0132* self, s32 state, bool flag);
