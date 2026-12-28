#pragma once

// StartColorFadeFromToOverTime: functions of this translation unit that other files call (tools/tu_map.py unit 1159,
// 0x7100744c80-0x71007457cc). One declaration per symbol: include this instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

struct UnkTarget;
struct UnkUnit2560Element;
void fn_710074566c(UnkUnit2560Element* element, const f32* pos);
void fn_71007456fc(UnkUnit2560Element* element, u8 value);
u8 fn_71007452a4(UnkTarget* target);
