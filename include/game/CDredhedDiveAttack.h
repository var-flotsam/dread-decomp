#pragma once

// CDredhedDiveAttack: functions and globals of this translation unit that other files use (tools/tu_map.py unit 772,
// 0x71004e41c0-0x71004e64a0). One declaration per symbol: include this instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"
extern void* g_unk_7101a418d0[];

struct UnkDredhedDiveAttack;
// Whether the attack has room (src/game/CDredhedDiveAttack/CDredhedDiveAttack_HasRoom_l4e468c.cpp).
bool fn_71004e468c(UnkDredhedDiveAttack* self);
