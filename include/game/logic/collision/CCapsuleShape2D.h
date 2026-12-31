#pragma once

// CCapsuleShape2D: functions of this translation unit that other files call (tools/tu_map.py unit 2512,
// 0x7100d5f00c-0x7100d60c6c). One declaration per function: include this instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"
void fn_7100d5ff7c(void* shape);  // The CAPSULE2D shape's constructor.
void fn_7100d5ffb4(void* shape, const void* dims);
void fn_7100d6006c(void* self);
void fn_7100d60184(void* shape, f32 scale);
f32 fn_7100d60230(void* shape);
f32 fn_7100d60238(void* shape);
