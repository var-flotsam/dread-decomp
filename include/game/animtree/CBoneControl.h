#pragma once

// CBoneControl: functions of this translation unit that other files call (tools/tu_map.py unit 410,
// 0x71002e2540-0x71002e2b10). One declaration per symbol: include this instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

struct UnkLookAt_l3fd194;
struct UnkWaterEntry_b57;
struct UnkWaterLevel_b57;
UnkWaterLevel_b57 fn_71002e2958(UnkWaterEntry_b57* entry);
char* fn_71002e28d0(char* p0, char* p1);
void fn_71002e288c(UnkLookAt_l3fd194* control, u64 id);
