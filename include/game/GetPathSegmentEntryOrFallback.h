#pragma once

// GetPathSegmentEntryOrFallback: functions of this translation unit that other files call (tools/tu_map.py unit 442,
// 0x710035debc-0x710035fa0c). One declaration per symbol: include this instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

struct UnkAIPath;

bool fn_710035e53c(char* p0);
// The distance along an open path from (edge_from, t_from) to (edge_to, t_to).
f32 fn_710035e5f8(const UnkAIPath* self, u32 edge_from, u32 edge_to, f32 t_from, f32 t_to);
