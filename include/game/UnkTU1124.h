#pragma once

// UnkTU1124: functions of this translation unit that other files call (tools/tu_map.py unit 1124,
// 0x710070368c-0x7100703cf4). One declaration per function: include this instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

struct UnkTU1123_b257c;
struct UnkUnit1124Object;
void fn_7100703814(UnkUnit1124Object* self, u32 id);
void fn_71007038f4(void* self, void* params, bool reset);  // Its first argument is the handler, its second the block.
void fn_71007038c0(UnkTU1123_b257c* self);
