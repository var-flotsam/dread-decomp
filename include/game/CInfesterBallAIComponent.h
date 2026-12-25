#pragma once

// CInfesterBallAIComponent: functions of this translation unit that other files call (tools/tu_map.py unit 898,
// 0x71005ceda0-0x71005d2790). One declaration per symbol: include this instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

struct UnkInfesterBallAI_ovb0128;
struct UnkInfesterBallAI_l5cfa94;
// Sets off the ball's burst.
void fn_71005cfa94(UnkInfesterBallAI_l5cfa94* self, bool flag);
void fn_71005d1be4(UnkInfesterBallAI_ovb0128* self, u64 hash);  // Sends the event with the given hash.
