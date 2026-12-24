#pragma once

// IsPositionOnScreen: functions of this translation unit that other files call (tools/tu_map.py unit 315,
// 0x71002182c0-0x710021aca4). One declaration per symbol: include this instead of declaring one.
// Inferred names, layouts and comments are unchecked unless marked.
#include "types.h"

struct UnkRenderManager;
struct UnkSceneNode;
bool fn_7100219a34(UnkRenderManager* self, UnkSceneNode* entry);
void fn_710021a088(UnkRenderManager* self, f32 v);
