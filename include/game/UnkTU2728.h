#pragma once

// UnkTU2728: functions of this translation unit that other files call (tools/tu_map.py unit 2728,
// 0x7101192628-0x7101192c5c). One declaration per function: include this instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

struct UnkPackLoader_b0163;

void fn_7101192628(void* self);
void fn_7101192a4c(void* self);
void fn_7101192ae8(UnkPackLoader_b0163* self);
