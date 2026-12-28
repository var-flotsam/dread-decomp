#pragma once

// CChozoCommanderBeamBurstAttack: functions and globals of this translation unit that other files use (tools/tu_map.py unit 646,
// 0x71004284b8-0x710042a8c8). One declaration per symbol: include this instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"
extern void* g_unk_7101a35498[];

struct UnkBurstStart_ovb0135;
// The commander attack's turn towards its target angle (src/game/CChozoCommanderAttack/fn_7100426de4.cpp);
// `flag` is handed to the attack's angle query.
void fn_7100426de4(UnkBurstStart_ovb0135* self, f32 speed, f32 min_rate, f32 max_rate, bool flag);
