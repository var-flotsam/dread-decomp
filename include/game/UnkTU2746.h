#pragma once

// UnkTU2746: functions of this translation unit that other files call (tools/tu_map.py unit 2746,
// 0x71011c1728-0x71011c198c). One declaration per function: include this instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

struct UnkFadeColor_b0242;
UnkFadeColor_b0242 fn_71011c1764(const UnkFadeColor_b0242* from, const UnkFadeColor_b0242* to, f32 t);
void fn_71011c1728(void* color);
