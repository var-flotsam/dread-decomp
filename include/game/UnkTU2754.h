#pragma once

// UnkTU2754: functions of this translation unit that other files call (tools/tu_map.py unit 2754,
// 0x71011f5abc-0x71011f6044). One declaration per symbol: include this instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

struct UnkUnit2754Item;
struct UnkGuiRenderLayer;
void fn_71011f5eb4(UnkGuiRenderLayer* self);
void fn_71011f5f54(UnkUnit2754Item* self, bool enabled);
