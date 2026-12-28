#pragma once

// UnkTU2548: functions of this translation unit that other files call (tools/tu_map.py unit 2548,
// 0x7100ddbcec-0x7100dddf4c). One declaration per symbol: include this instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

struct UnkCutsceneHolder;
// The holder at `index` of the array `alloc` (src/game/UnkTU2548/fn_7100dddc28.cpp).
UnkCutsceneHolder* fn_7100dddc28(void* alloc, u32 index);
