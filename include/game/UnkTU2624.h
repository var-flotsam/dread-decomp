#pragma once

// UnkTU2624: functions and globals of this translation unit that other files use (tools/tu_map.py unit 2624,
// 0x7100fc8024-0x7100fc87ec). One declaration per symbol: include this instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

// Unit 2624's factory singleton; fn_7100fc8024 (src/game/UnkActorDefFactory.cpp) registers it.
extern void* g_unk_71729f0148;
