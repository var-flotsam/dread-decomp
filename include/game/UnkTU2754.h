#pragma once

// UnkTU2754: functions of this translation unit that other files call (tools/tu_map.py unit 2754,
// 0x71011f5abc-0x71011f6044). One declaration per symbol: include this instead of declaring one.
// Inferred names, layouts and comments are unchecked unless marked.
#include "types.h"

struct UnkUnit2754Item;
struct UnkGuiRenderLayer;
void fn_71011f5eb4(UnkGuiRenderLayer* self);
void fn_71011f5f54(UnkUnit2754Item* self, bool enabled);
