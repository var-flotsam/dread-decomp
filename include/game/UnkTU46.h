#pragma once

// UnkTU46: functions and globals of this translation unit that other files use (tools/tu_map.py unit 46,
// 0x710006d2a0-0x710006f390). One declaration per symbol: include this instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

struct UnkSoundGroup;

extern void* g_unk_7101a1a2b0[];
void fn_710006d2a0(UnkSoundGroup* group, u32 id);
