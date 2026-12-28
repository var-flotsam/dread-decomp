#pragma once

// UnkTU273: functions of this translation unit that other files call (tools/tu_map.py unit 273,
// 0x71001f357c-0x71001f402c). One declaration per function: include this instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

struct UnkCubeMapArg;
void fn_71001f3964(void* target, const UnkCubeMapArg* value);
void fn_71001f3e88(void* target, bool value);
