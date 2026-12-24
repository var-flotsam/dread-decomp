#pragma once

// CDamageSourceFactor: functions and globals of this translation unit that other files use (tools/tu_map.py unit 1371,
// 0x71008c1b48-0x71008c31c0). One declaration per function: include this instead of declaring one.
// Inferred names, layouts and comments are unchecked unless marked.
#include "types.h"

struct UnkRobotSoldierTable_A2_b69;
void fn_71008c2da8(void* member);
void fn_71008c2de0(void* member);
f32 CDamageSourceFactor_GetFactorForDamageFlags(UnkRobotSoldierTable_A2_b69* table, u32 flags);
extern void* g_unk_7101a7e198[];
