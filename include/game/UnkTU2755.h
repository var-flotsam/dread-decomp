#pragma once

// UnkTU2755: functions of this translation unit that other files call (tools/tu_map.py unit 2755,
// 0x71011f6044-0x71011f688c). One declaration per function: include this instead of declaring one.
// Inferred names, layouts and comments are unchecked unless marked.
#include "game/UnkGuiPos.h"
#include "types.h"

struct UnkGuiItemState;
UnkGuiPos fn_71011f6240(const UnkGuiItemState* state, u32 h, u32 v);
