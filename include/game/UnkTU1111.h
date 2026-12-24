#pragma once

// UnkTU1111: functions of this translation unit that other files call (tools/tu_map.py unit 1111,
// 0x71006f379c-0x71006f393c). One declaration per symbol: include this instead of declaring one.
// Inferred names, layouts and comments are unchecked unless marked.
#include "types.h"

struct UnkDirectionFilter;
struct UnkSegment2D;
bool fn_71006f379c(const UnkDirectionFilter* self, const UnkSegment2D* seg);
