#pragma once

// UnkTU1323: functions of this translation unit that other files call (tools/tu_map.py unit 1323,
// 0x710086df48-0x710086e56c). One declaration per function: include this instead of declaring one.
// Inferred names, layouts and comments are unchecked unless marked.
#include "types.h"

struct UnkHeatableShieldEntry;
struct UnkHeatableValue_0xd0;
void fn_710086e0ac(UnkHeatableValue_0xd0*);  // Destructor.
void fn_710086e410(UnkHeatableShieldEntry* entry);
