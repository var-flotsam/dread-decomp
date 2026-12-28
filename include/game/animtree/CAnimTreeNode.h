#pragma once

// CAnimTreeNode: functions of this translation unit that other files call (tools/tu_map.py unit 404,
// 0x71002df4e8-0x71002dfd50). One declaration per function: include this instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

struct UnkAnimTreeNode_ovb0097;
struct UnkLayerNode;
// Sets the weight of the child at `index` and, when `refresh` is set, recomputes its global weight.
void fn_71002dfaf0(UnkLayerNode* node, u32 index, f32 weight, bool refresh);
void fn_71002df844(UnkAnimTreeNode_ovb0097* self);
