#pragma once

// UnkTU373: functions of this translation unit that other files call (tools/tu_map.py unit 373,
// 0x71002b4934-0x71002b525c). One declaration per symbol: include this instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

struct UnkNavCellData_a1644;
struct UnkNavMeshReach_0x5038;
void fn_71002b4934(UnkNavMeshReach_0x5038* self);
bool fn_71002b497c(UnkNavMeshReach_0x5038* tester, UnkNavCellData_a1644* from, UnkNavCellData_a1644* to, u32 flags, u32 extra);
