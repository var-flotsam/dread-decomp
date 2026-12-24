#pragma once

// CWorldGraph: functions of this translation unit that other files call (tools/tu_map.py unit 1627,
// 0x7100acb4a8-0x7100acd704). One declaration per function: include this instead of declaring one.
// Inferred names, layouts and comments are unchecked unless marked.
#include "types.h"

struct UnkWorldGraphArray;
void* fn_7100acc418(UnkWorldGraphArray* array, u32 index);

struct UnkWorldGraphEntries_b47a3;
s32 CWorldGraph_FindNodeIndexById(UnkWorldGraphEntries_b47a3* self, const u64* key);
