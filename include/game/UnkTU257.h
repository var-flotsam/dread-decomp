#pragma once

// UnkTU257: functions of this translation unit that other files call (tools/tu_map.py unit 257,
// 0x71001c3cdc-0x71001c471c). One declaration per function: include this instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

struct UnkLabelTextNode;
void fn_71001c4418(void* text, const s32* string);
void fn_71001c3ec0(UnkLabelTextNode* node, void* font_data);
