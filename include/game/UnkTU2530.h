#pragma once

// UnkTU2530: functions of this translation unit that other files call (tools/tu_map.py unit 2530). One
// declaration per function: include this instead of declaring one.
// Inferred names, layouts and comments are unchecked unless marked.
#include "types.h"

struct UnkRefPtrArray;
// Reserves an array of counted references (src/game/GUI/CCustomMarkersDialog/fn_7100afe1d0.cpp).
void fn_7100da2900(UnkRefPtrArray* self, u32 capacity);
void fn_7100da201c(void* self);
