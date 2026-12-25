#pragma once

// UnkTU226: functions of this translation unit that other files call (tools/tu_map.py unit 226,
// 0x710019e76c-0x710019ea5c). One declaration per function: include this instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"
void fn_710019e76c(void* self);
void fn_710019e95c(void* self, void* owner);  // Gives a new object its owner.
void fn_710019e82c(void* self);
