#pragma once

// UnkTU399: functions of this translation unit that other files call (tools/tu_map.py unit 399,
// 0x71002d4920-0x71002d5cec). One declaration per function: include this instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

struct UnkAnimTreeNode_ovb0097;
struct UnkEntry;
struct UnkEntry_7100403a18;
UnkEntry_7100403a18* fn_71002d57ac(void* registry, const void* key);
void fn_71002d589c(UnkAnimTreeNode_ovb0097* self, void* entity);
